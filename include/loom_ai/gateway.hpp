#pragma once
#include <plugin_runtime/instance.hpp>
#include <QByteArray>
#include <QStringList>
#include <QVector>
#include <functional>
#include <memory>

namespace loom_ai::ports {
inline constexpr char modelSettingsKey[] = "loom.ai.model-settings";
inline constexpr char gatewayKey[] = "loom.ai.gateway";
struct ModelRoute {
    QString model, endpoint;
    bool imageInputEnabled = false;
    bool hasCredential = false;
    quint64 revision = 0;
};
struct ModelSettingsChange {
    ModelRoute route;
    QByteArray newCredential; // Empty keeps the saved credential unless clearCredential is true.
    bool clearCredential = false;
};
class ModelSettingsPort {
public:
    virtual ~ModelSettingsPort() = default;
    virtual ModelRoute current() const = 0;
    virtual plugin_runtime::Task<void> save(ModelSettingsChange) = 0;
    virtual plugin_runtime::Task<QStringList> discover(QString endpoint, plugin_runtime::CancellationToken) = 0;
};
struct ChatMessage { QString role, text; };
struct GatewayRequest {
    ModelRoute route;
    QVector<ChatMessage> messages;
    plugin_runtime::CancellationToken cancel;
    bool summary = false;
};
struct GatewayReply {
    QString text;
    qint64 inputTokens = 0, outputTokens = 0;
    bool cancelled = false;
};
struct TokenBudget { int promptTokens = 0, contextLimit = 0; };
// All calls and deltas on the application thread. No callback after task settlement.
class GatewayPort {
public:
    virtual ~GatewayPort() = default;
    virtual ModelRoute current() const = 0;
    virtual plugin_runtime::Task<GatewayReply> generate(GatewayRequest, std::function<void(QString)> delta) = 0;
    virtual plugin_runtime::Task<TokenBudget> measure(GatewayRequest) = 0;
};
}
