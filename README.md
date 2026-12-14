# Loom AI Contracts

八个独立 AI 插件共享的 C++ 接口包。版本 2.3.0 对应 Loom SDK 0.4.0 和工作台契约 7。仅用于构建，不注册插件或加载 DLL。首批预览发布后，包含工具输出约束、计划与询问的新消息结构改变了 C++ 对象布局。GatewayPort 和 SessionPort 分别使用工作台服务主版本 2 和 3，旧包混装时保持等待，避免不同版本的插件将值对象按错误的布局读取。后续扩展优先增加可选端口，改变已发布方法或参数布局时提升对应端口主版本。

### 计划审核

2.3 新增可选的 `PlanReviewSessionPort`。会话按历史、会话、工作区、运行和草案摘要校验决定，确认中断后只有已记录的选择可以恢复。批准后展示可勾选的计划，批准本身不触发模型请求或工具执行。已有普通计划仍可以独立使用。

### 工件留存与再次引用

2.2 增加可选的 `ReadArtifactSessionPort`。初次读取只授权有界结果，留存原文必须单独选择。以后打开本地副本时重新核验来源和内容。引用选区需要一次性许可，按 UTF-8 计算最多 4096 字节，只向本轮确认的模型发送选区与问题。该接口独立注册，未更改 2.1 已发布的会话和网关端口。

### 本轮输入与历史授权

节录不能隐式授权整条回答。UI 选择节录时强制只发本轮。Session 在有历史附件或图片时提供当前历史范围的摘要值，只有用户明确批准后 UI 才回传。摘要值用于避免批准后历史变化，不能取代用户确认。Session 按实际历史重新核对，不发送旧附件原件。增加这一范围改变了提交与快照结构，因此会话服务升级到主版本 3，传递提交对象的两个可选工作流端口同时更新。工作台契约仍为 7。

在配置了 MSVC、Qt 5.15.2 和 Loom SDK 的开发终端中运行

```powershell
cmake -S . -B build -G Ninja "-DCMAKE_PREFIX_PATH=$env:PLUGIN_RUNTIME_WORKBENCH_SDK;$env:PLUGIN_RUNTIME_QT5152_ROOT"
cmake --install build --prefix "$env:LOOM_AI_CONTRACTS"
```

各仓独立使用 `find_package(LoomAiContracts 2.3 CONFIG REQUIRED)` 和 `LoomAi::Contracts`。服务绑定按工作区和激活代隔离。接口中不暴露 SQLite 句柄、凭据原文或业务仓私有类。跨 DLL 传递的类型需要匹配工具链、运行库、Qt 和接口版本。变更已有结构布局时必须同步重建所有消费者并调整契约版本。
