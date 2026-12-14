#pragma once
#include "compaction.hpp"

namespace loom_ai::ports {
inline constexpr char autoCompactionSessionKey[] = "loom.ai.session.auto-compaction";
inline constexpr char measuredCompactionKey[] = "loom.ai.compaction.measured";

struct AutoCompactionState {
    QString historyId;
    // An existing grant remains visible and revocable even when the
    // strategy is unavailable. Both flags must be true to use it.
    bool supported = false, enabled = false;
};

class AutoCompactionSessionPort {
public:
    virtual ~AutoCompactionSessionPort() = default;
    virtual AutoCompactionState autoCompaction(ModelRoute route) const = 0;
    virtual Task setAutoCompaction(QString historyId, ModelRoute route, bool enabled) = 0;
};

// Available only during prepareMeasured, on the owner thread. A normal
// measurement uses the given summary and the suffix after covered turns.
// The minimum probe uses (0, {}, true) and the last complete turn, if any.
// Session adds the current question and the exact approved attachment.
using MeasureQuestion = std::function<Task(int covered, QString summary, bool minimum,
    plugin_runtime::CancellationToken, std::shared_ptr<TokenBudget>)>;

class MeasuredCompactionPort {
public:
    virtual ~MeasuredCompactionPort() = default;
    // Automatic requests only. Settle all measurements before returning.
    virtual Task prepareMeasured(CompactionInput, MeasureQuestion, std::shared_ptr<CompactionResult>) = 0;
};
}
