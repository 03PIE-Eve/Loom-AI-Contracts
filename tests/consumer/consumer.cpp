/** @file consumer.cpp
 * @brief 只通过安装包导出的目标编译第三方消费者，不引入任何业务插件实现。
 */
#include <loom_ai/ports.hpp>
#include <loom_ai/platform_tools.hpp>
#include <loom_ai/session.hpp>
#include <loom_ai/compaction.hpp>
#include <loom_ai/workspace_browser.hpp>
#include <type_traits>

/** @brief 公开契约应同时提供模型、会话、摘要和文件浏览接口。 */
int main()
{
    using namespace loom_ai::ports;
    static_assert(std::is_abstract_v<GatewayPort> && std::is_abstract_v<SessionPort>);
    static_assert(std::is_abstract_v<CompactionPort> && std::is_abstract_v<WorkspaceBrowserPort>);
    static_assert(std::is_abstract_v<PlatformToolsPort> && std::is_abstract_v<RunToolsPort>);
    return 0;
}
