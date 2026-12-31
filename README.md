# Loom AI Contracts

八个独立 AI 插件与可选能力桥共享的 C++ 接口包。版本 3.2.0 仅用于构建，不注册插件或加载 DLL。[安装包配置](CMakeLists.txt)精确依赖 PluginRuntime 1.0.0，本轮从固定提交构建，使用 Workbench SDK 2.2.12、工作台契约 9。各仓只消费安装后的接口包，按同批 SDK 重建。[迁移决策](docs/workbench9.md) · [可选平台工具端口](docs/platform-tools.md)

首批预览发布后，包含工具输出约束、计划与询问的新消息结构改变了 C++ 对象布局。GatewayPort 和 SessionPort 分别使用工作台服务主版本 2 和 3，旧包混装时保持等待，避免不同版本的插件将值对象按错误的布局读取。后续扩展优先增加可选端口，改变已发布方法或参数布局时提升对应端口主版本。

## 按次审批的平台工具

[平台端口](docs/platform-tools.md)分别由可选桥和 Harness 提供。基础问答无需安装它们。运行时按当前服务与工具代次判断能否使用平台模式。

### 只读询问历史

可选服务 `loom.ai.session.question-history` 只发布当前会话已核验的批次、用户已提交的选项和文本、取消或中断等状态。未提交的新问题仍由 `SessionPort` 提供。历史投影不包含原始模型消息、工具调用正文或授权，不改变既有服务的对象布局。

### 本轮文件变更和检索留存

2.9 将两种授权分别放在两个可选服务中。既有 Session、Files 和 Harness 主端口的布局保持不变。

- `WorkspaceReviewSessionPort` 只接受当前工作区、根目录身份与 Files 服务代次匹配的一次提交。前后快照仅用于本地比较。历史可以保留相对路径和变更计数，差异正文只在本机缓存有效期内可见。
- `WorkspaceSearchRetentionPort` 由 Session 按正在执行的普通字面检索逐次核对回执和工件键。Harness 写入扩展命中前需取得许可。服务缺失、回执过期、技能检索和目标检索均不保留额外片段。已批准的模型输入仍受原有上限约束。

### 目录文字与材料快照

2.8 新增两个可选接口。`DirectoryReferenceSessionPort` 区分显式选定的目录和输入框中的普通文字。Files 在本地校验相对路径，Session 复核工作区后只提交原消息。目录引用不授权检索或读文件。附件仍需单独批准。

`MaterialPreviewSessionPort` 返回所选会话的资料名称、标识与摘要值。按需取回快照时再次核对历史库、会话、运行、材料与摘要。无需重读磁盘上的源文件，也不把资料正文放进会话快照或交给模型。

### 工作区检索技能

普通目录检索使用的提交结构没有工具代次。2.7 新增独立的 `WorkspaceSearchSkillSessionPort`，将用户选择的技能版本、目录、模型与检索工具代次绑定。Session 复核后才交给 Agent 激活。每轮只允许一次经确认的字面检索，不传历史和附件。缺少该端口时，普通检索仍可独立使用。

### 自动压缩授权与计量

原策略只能测量文本，无法计算当前图片或文本附件占用的预算。2.6 把授权和计量分开。Session 通过 `AutoCompactionSessionPort` 管理历史库、端点和模型对应的许可。UI 在用户确认后启用。关闭自动压缩不影响手动摘要。

Compaction 的可选 `MeasuredCompactionPort` 使用本次调用内有效的计量回调。Session 按已批准的快照构造发往网关的消息，策略只接收问答文字和计量结果。当前附件参与预算但不会传给压缩策略。旧图片和附件原文不得由此重新发送。既有手动摘要接口保持不变。

### 原任务重试

普通提交会创建新任务，无法保留原任务与历次运行的关系。2.5 通过可选 `RetrySessionPort` 由 Session 生成当前可重试的运行清单。UI 只展示本次范围并回传令牌、请求编号和模型路由。Session 在准入前重新验证原运行、授权、模型和资料快照。用户确认后沿用原任务，创建新运行。重试不携带当前会话历史和未发出的编辑内容。

### 本地历史搜索与模型发现

会话快筛只返回会话目录，无法定位运行和消息角色。2.4 新增可选的 `HistorySearchSessionPort`，由 Session 管理检索范围、命中身份和内存索引。UI 使用本次结果编号和行号请求打开，Session 再次核对归属。用户关闭索引时可显式释放。

原有模型设置接口无法区分本次临时输入的密钥和匿名刷新。新增可选的 `ModelCatalogPort`，由 LLM 校验本机端点与配置版本，仅在原端点允许读取已保存的凭据。临时输入只用于本次发现，刷新不改变持久配置。两项能力独立注册，既有服务布局保持不变。

### 计划审核

2.3 新增可选的 `PlanReviewSessionPort`。会话按历史、会话、工作区、运行和草案摘要校验决定，确认中断后只有已记录的选择可以恢复。批准后展示可勾选的计划，批准本身不触发模型请求或工具执行。已有普通计划仍可以独立使用。

### 工件留存与再次引用

2.2 增加可选的 `ReadArtifactSessionPort`。初次读取只授权有界结果，留存原文必须单独选择。以后打开本地副本时重新核验来源和内容。引用选区需要一次性许可，按 UTF-8 计算最多 4096 字节，只向本轮确认的模型发送选区与问题。该接口独立注册，未更改 2.1 已发布的会话和网关端口。

### 本轮输入与历史授权

节录不能隐式授权整条回答。UI 选择节录时强制只发本轮。Session 在有历史附件或图片时提供当前历史范围的摘要值，只有用户明确批准后 UI 才回传。摘要值用于避免批准后历史变化，不能取代用户确认。Session 按实际历史重新核对，不发送旧附件原件。增加这一范围改变了提交与快照结构，因此会话服务升级到主版本 3，传递提交对象的两个可选工作流端口同时更新。

在配置了 MSVC、Qt 5.15.2 和 Loom SDK 的开发终端中运行

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$env:PLUGIN_RUNTIME_WORKBENCH_SDK;$env:PLUGIN_RUNTIME_QT5152_ROOT"
cmake --install build --prefix "$env:LOOM_AI_CONTRACTS"
cmake -S tests/consumer -B build/consumer -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$env:LOOM_AI_CONTRACTS;$env:PLUGIN_RUNTIME_WORKBENCH_SDK;$env:PLUGIN_RUNTIME_QT5152_ROOT"
cmake --build build/consumer
ctest --test-dir build/consumer --no-tests=error --output-on-failure
```

八个插件和能力桥使用同一安装前缀，分别以 `find_package(LoomAiContracts 3.2.0 EXACT CONFIG REQUIRED)` 引入 `LoomAi::Contracts`。

服务绑定按工作区和激活代隔离。接口不返回已保存的凭据，不公开 SQLite 句柄或业务仓私有类。跨 DLL 传递的类型需要匹配工具链、运行库、Qt 和接口版本。变更已有结构布局时必须同步重建所有消费者并调整契约版本。
