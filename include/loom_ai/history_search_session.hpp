#pragma once
#include "ports.hpp"
#include <optional>

namespace loom_ai::ports {
inline constexpr char historySearchSessionKey[] = "loom.ai.session.history-search";

struct HistoryQuery {
    QString historyId, text;
    std::optional<QString> workspaceId; // Absent searches all workspaces, empty searches ungrouped.
    bool archived = false, indexed = false;
};
struct HistoryHit {
    QString sessionId, runId, title, snippet;
    bool answer = false;
};
struct HistoryResults {
    QString resultId;
    bool ranked = false; // Literal fallback when ranking is unavailable.
    QVector<HistoryHit> hits;
};

class HistorySearchSessionPort {
public:
    virtual ~HistorySearchSessionPort() = default;
    virtual Task search(HistoryQuery, plugin_runtime::CancellationToken, std::shared_ptr<HistoryResults>) = 0;
    // Only the latest result in the same history is eligible for selection.
    virtual Task openHit(QString historyId, QString resultId, int index) = 0;
    virtual Task releaseIndex() = 0;
};
}
