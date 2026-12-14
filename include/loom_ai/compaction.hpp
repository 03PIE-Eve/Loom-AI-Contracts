#pragma once
#include "session.hpp"
#include <QJsonDocument>
#include <QJsonObject>

namespace loom_ai::ports {
inline constexpr char compactionKey[] = "loom.ai.compaction";
inline constexpr char sessionSummaryKey[] = "loom.ai.session-summary";

// Only public question/answer pairs authorized for this exact route.
struct CompactionTurn { QString runId, prompt, answer; };
struct CompactionInput {
    ModelRoute route;
    QVector<CompactionTurn> turns;
    QString question, activeText;
    int covered = 0;
    bool automatic = false;
    plugin_runtime::CancellationToken cancel;
};
struct CompactionResult {
    // Empty text means the original prompt fits the budget unchanged.
    QString text;
    int covered = 0;
    qint64 inputTokens = 0, outputTokens = 0, calls = 0, reportedCalls = 0;
};
// The strategy must measure precisely the same history as Session sends.
// Both callers validate the prefix against their own immutable input.
inline QVector<ChatMessage> summaryMessages(const QVector<CompactionTurn>& turns, int covered, const QString& text)
{
    QVector<ChatMessage> messages;
    if (covered > 0) {
        const QJsonDocument summary(QJsonObject{{"conversation_summary", text}});
        messages.append({QStringLiteral("user"), QStringLiteral("以下是先前问答的摘要，供本轮参考。\n")
                       + QString::fromUtf8(summary.toJson(QJsonDocument::Compact))});
    }
    for (int i = covered; i < turns.size(); ++i) {
        messages.append({QStringLiteral("user"), turns[i].prompt});
        messages.append({QStringLiteral("assistant"), turns[i].answer});
    }
    return messages;
}
class CompactionPort {
public:
    virtual ~CompactionPort() = default;
    virtual plugin_runtime::Task<void> prepare(CompactionInput, std::shared_ptr<CompactionResult>) = 0;
};

struct SummarySnapshot {
    QString sessionId, activeText, previewId, previewText, error;
    bool available = false, busy = false;
};
// Published alongside SessionPort even when the strategy plugin is absent.
// All calls are on the application thread. The UI may only apply a live preview ID.
class SessionSummaryPort {
public:
    virtual ~SessionSummaryPort() = default;
    virtual std::unique_ptr<SessionSubscription> watch(std::function<void(const SummarySnapshot&)>) = 0;
    virtual plugin_runtime::Task<void> preview(QString sessionId, QString endRunId, ModelRoute) = 0;
    virtual plugin_runtime::Task<void> apply(QString sessionId, QString previewId) = 0;
    virtual plugin_runtime::Task<void> restore(QString sessionId) = 0;
    virtual plugin_runtime::Task<void> cancelPreview(QString sessionId) = 0;
};
}
