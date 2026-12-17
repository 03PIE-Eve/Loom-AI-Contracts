/** @file optional_ports.cpp
 * @brief 在独立安装前缀中验证可选桥的撤回会使原运行端口引用失效。
 */
#include <loom_ai/platform_tools.hpp>
#include <plugin_runtime/kernel.hpp>
#include <plugin_runtime/qt/scheduler.hpp>
#include <QCoreApplication>
#include <QElapsedTimer>
#include <stdexcept>

namespace {
namespace pr = plugin_runtime;
using namespace loom_ai::ports;

/** @brief 让 Qt 调度器处理到指定的发布或撤回状态。 */
template<class Predicate>
void waitFor(Predicate done)
{
    QElapsedTimer clock;
    clock.start();
    while (!done()) {
        if (clock.elapsed() > 3000) throw std::runtime_error("service transition timed out");
        QCoreApplication::processEvents();
    }
}

/** @brief 仅提供可发现性，不执行真实业务。 */
struct Provider final : PlatformToolsPort {
    QVector<PlatformOffer> offers() const override { return {PlatformOffer{}}; }
    QByteArray fingerprint(const PlatformOffer&, const QByteArray&) const override { return {}; }
    Task invoke(PlatformOffer, PlatformAction, PlatformHooks, std::shared_ptr<PlatformResult>) override
    {
        return pr::failedTask(pr::makeError(pr::ErrorCode::InvalidArgument, "discovery only"));
    }
};

/** @brief 只在桥存在时发布的试验运行端口。 */
struct Adapter final : RunToolsPort {
    explicit Adapter(pr::ServiceRef<PlatformToolsPort> value) : provider(value) {}
    bool available() const override
    {
        bool result = false;
        return provider.withService([&](PlatformToolsPort& port) { result = !port.offers().isEmpty(); }).hasValue() && result;
    }
    QVector<ToolDescription> open(const QString&, pr::CancellationToken) override { return {}; }
    QVector<ToolDescription> tools(const QString&) const override { return {}; }
    bool admit(PlatformCall) override { return false; }
    Task execute(PlatformAction, Update, std::shared_ptr<PlatformResult>) override
    {
        return pr::failedTask(pr::makeError(pr::ErrorCode::InvalidArgument, "discovery only"));
    }
    PlatformReceipt receipt(const QString&, const QString&) const override { return {}; }
    void close(const QString&) override {}
    pr::ServiceRef<PlatformToolsPort> provider;
};
}

/** @brief 验证依赖先缺失、后装入、撤下再装入的完整顺序。 */
int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    auto scheduler = std::make_shared<pr::qt::QtScheduler>();
    pr::Kernel kernel(scheduler);
    const auto consumer = kernel.registerPlugin("test.adapter", [](pr::Context context) {
        context.provide<RunToolsPort>({runToolsKey},
            std::make_shared<Adapter>(context.consume<PlatformToolsPort>({platformToolsKey}).value())).value();
        return pr::completedTask();
    }, {pr::ServiceRequirement::of<PlatformToolsPort>({platformToolsKey})},
       {pr::ServiceOutput::of<RunToolsPort>({runToolsKey})}).value();
    const auto source = kernel.registerPlugin("test.source", [](pr::Context context) {
        context.provide<PlatformToolsPort>({platformToolsKey}, std::make_shared<Provider>()).value();
        return pr::completedTask();
    }, {}, {pr::ServiceOutput::of<PlatformToolsPort>({platformToolsKey})}).value();
    const auto lookup = [&] { return kernel.services().find<RunToolsPort>({runToolsKey}); };
    kernel.mount(consumer).value();
    if (lookup().hasValue()) return 1;
    auto bridge = kernel.mount(source).value();
    waitFor([&] { return lookup().hasValue(); });
    auto first = lookup().value();
    bool available = false;
    first.withService([&](RunToolsPort& port) { available = port.available(); }).value();
    if (!available) return 2;
    auto stopped = bridge.stop();
    waitFor([&] { return stopped.isReady() && !lookup().hasValue(); });
    if (!stopped.tryResult()->value().quiescent) return 3;
    bridge = kernel.mount(source).value();
    waitFor([&] { return lookup().hasValue(); });
    if (first.withService([](RunToolsPort&) {}).hasValue()) return 4;
    auto closed = kernel.close();
    waitFor([&] { return closed.isReady(); });
    return closed.tryResult()->value().quiescent ? 0 : 5;
}
