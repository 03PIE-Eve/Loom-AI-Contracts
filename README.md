# Loom AI Contracts

八个独立 AI 插件共享的 C++ 接口包。版本 2.0.0 对应 Loom SDK 0.4.0 和工作台契约 7。仅用于构建，不注册插件或加载 DLL。首批预览发布后，包含工具输出约束、计划与询问的新消息结构改变了 C++ 对象布局。GatewayPort 和 SessionPort 使用工作台服务主版本 2，旧包混装时保持等待，避免不同版本的插件将值对象按错误的布局读取。后续扩展优先增加可选端口，改变已发布方法或参数布局时提升对应端口主版本。

在配置了 MSVC、Qt 5.15.2 和 Loom SDK 的开发终端中运行

```powershell
cmake -S . -B build -G Ninja "-DCMAKE_PREFIX_PATH=$env:PLUGIN_RUNTIME_WORKBENCH_SDK;$env:PLUGIN_RUNTIME_QT5152_ROOT"
cmake --install build --prefix "$env:LOOM_AI_CONTRACTS"
```

各仓独立使用 `find_package(LoomAiContracts 2 CONFIG REQUIRED)` 和 `LoomAi::Contracts`。服务绑定按工作区和激活代隔离。接口中不暴露 SQLite 句柄、凭据原文或业务仓私有类。跨 DLL 传递的类型需要匹配工具链、运行库、Qt 和接口版本。变更已有结构布局时必须同步重建所有消费者并调整契约版本。
