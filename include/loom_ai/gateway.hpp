#pragma once
#include "ports.hpp"
#include <plugin_runtime/instance.hpp>
#include <QByteArray>
#include <QStringList>
#include <QVector>
#include <functional>
#include <memory>
#include <optional>

namespace loom_ai::ports {
inline constexpr char modelSettingsKey[] = "loom.ai.model-settings";
inline const plugin_runtime::ServiceKey gatewayKey{"loom.ai.gateway", 2};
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
struct GatewayMaterial { QString name, text, approvedEndpoint; };
struct GatewayImage { QByteArray bytes; QString mime, approvedModel, approvedEndpoint; };
enum class GatewayOutput { Text, Plan, GoalRound, GoalControl, ReminderProposal, ConversationTitle, WorkflowStage };
struct GatewayRequest {
    ModelRoute route;
    QVector<ChatMessage> messages;
    plugin_runtime::CancellationToken cancel;
    bool summary = false;
    QVector<GatewayMaterial> materials;
    std::optional<GatewayImage> image;
    QVector<ToolDescription> tools;
    QJsonArray continuation; // Session-verified exchanges from this run only.
    QStringList materialIds; // Agent tools receive references, never the direct-chat attachment bytes.
    GatewayOutput output = GatewayOutput::Text;
};
struct GatewayReply {
    QString text;
    qint64 inputTokens = 0, outputTokens = 0;
    bool cancelled = false;
    QJsonArray toolCalls;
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
