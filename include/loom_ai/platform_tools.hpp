/** @file platform_tools.hpp
 * @brief 可选平台动作协议。只传递工具值和回执，不传递平台授权或宿主上下文。
 */
#pragma once
#include "ports.hpp"

namespace loom_ai::ports {
inline constexpr char platformToolsKey[] = "loom.ai.platform-tools";
inline constexpr char runToolsKey[] = "loom.ai.run-tools";
inline constexpr char platformPreset[] = "platform";

/** @brief 准入的一代能力。工具描述可给模型，其余字段只供本机路由和核验。 */
struct PlatformOffer {
    ToolDescription tool;
    QString capability, version;
    quint64 revision = 0;
    bool tracked = false;
};

/** @brief 同名工具的业务版本、描述和绑定代次均须一致。 */
inline bool samePlatformOffer(const PlatformOffer& a, const PlatformOffer& b)
{
    return a.tool.name == b.tool.name && a.tool.generation == b.tool.generation &&
           a.tool.function == b.tool.function && a.capability == b.capability &&
           a.version == b.version && a.revision == b.revision && a.tracked == b.tracked;
}

/** @brief Session 从已结算的模型答复登记的原始调用，参数不能经浮点 JSON 往返。 */
struct PlatformCall {
    QString runId, wireCallId, name;
    QByteArray arguments;
};

/** @brief Wuwe 负责分配动作编号，Harness 复核工具代次、原始参数与登记结果。 */
struct PlatformAction {
    PlatformCall call;
    QString actionId, generation;
};

/** @brief 派发后只有业务完成信号可以确认效果，未核实动作永不自动重放。 */
enum class PlatformState { Absent, Awaiting, Dispatching, Denied, Cancelled, Completed, Withheld, Failed, Reconcile };

/** @brief 结果分享与业务效果分开。Withheld 表示业务已完成但没有获准发送的内容。 */
struct PlatformResult {
    PlatformState state = PlatformState::Failed;
    quint64 operation = 0;
    QString projection;
};

/** @brief 只读回执。不保存原参数、结果明文、授权票据和私有路径。 */
struct PlatformReceipt {
    PlatformState state = PlatformState::Absent;
    QString runId, actionId, wireCallId, name, generation, capability, version;
    quint64 revision = 0, operation = 0;
    QByteArray inputSha256, resultSha256;
};

/** @brief 回调在所属线程执行，派发前写盘失败时必须拒绝这次调用。 */
struct PlatformHooks {
    std::function<bool()> cancelled;
    std::function<bool(const QByteArray&)> beforeDispatch;
    std::function<void(quint64, unsigned)> progress;
};

/** @brief 由独立能力桥提供。批准权限、输出筛选与受管任务查询留在桥内。 */
class PlatformToolsPort {
public:
    virtual ~PlatformToolsPort() = default;
    /** @brief 按当前目录和工作区准入规则投影，不授予执行权。 */
    virtual QVector<PlatformOffer> offers() const = 0;
    /** @brief 校验原始参数并返回规范化有类型输入的摘要，失败时返回空。 */
    virtual QByteArray fingerprint(const PlatformOffer&, const QByteArray& arguments) const = 0;
    /** @brief 通过异步服务租约持有调用至业务实际完成，取消后仍交付真实效果。 */
    virtual Task invoke(PlatformOffer, PlatformAction, PlatformHooks, std::shared_ptr<PlatformResult>) = 0;
};

/** @brief 由 Harness 的可选实例提供。单轮只允许已登记的一次平台动作。 */
class RunToolsPort {
public:
    virtual ~RunToolsPort() = default;
    /** @brief 仅当有可见工具时提供平台预设。 */
    virtual bool available() const = 0;
    /** @brief Session 建立新运行并冻结工具。空结果表示未打开。 */
    virtual QVector<ToolDescription> open(const QString& runId, plugin_runtime::CancellationToken) = 0;
    /** @brief Agent 只读当前运行仍有效的冻结集合。 */
    virtual QVector<ToolDescription> tools(const QString& runId) const = 0;
    /** @brief 仅由 Session 在模型回复通过校验后登记原始调用。 */
    virtual bool admit(PlatformCall) = 0;
    /** @brief Agent 派发一次，只有回执成功落盘且准许分享才交付结果。 */
    virtual Task execute(PlatformAction, Update, std::shared_ptr<PlatformResult>) = 0;
    /** @brief 依据运行编号和已登记的模型调用编号核对续写。 */
    virtual PlatformReceipt receipt(const QString& runId, const QString& wireCallId) const = 0;
    /** @brief 关闭运行并拒绝迟到的审批，已开始的业务等待真实完成。 */
    virtual void close(const QString& runId) = 0;
};
} // namespace loom_ai::ports
