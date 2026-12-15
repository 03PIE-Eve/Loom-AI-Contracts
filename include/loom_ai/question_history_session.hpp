#pragma once
#include "session.hpp"

namespace loom_ai::ports {
inline constexpr char questionHistorySessionKey[] = "loom.ai.session.question-history";

enum class QuestionHistoryStatus { Answered, Cancelled, Interrupted, Failed, Expired };

struct QuestionHistoryItem {
    UserQuestionBatch batch;
    std::optional<UserQuestionSubmission> submission;
    QuestionHistoryStatus status;
};

// Newest first. Unanswered live batches are carried by SessionTurn::question.
// A saved submission can also match the live batch after an interrupted handoff.
// Reading the data never authorizes sending a message or replaying a tool.
struct QuestionHistorySnapshot {
    QString historyId, sessionId, workspaceId;
    bool archived = false;
    QVector<QuestionHistoryItem> items;
};

class QuestionHistorySessionPort {
public:
    virtual ~QuestionHistorySessionPort() = default;
    virtual std::unique_ptr<SessionSubscription> watch(std::function<void(const QuestionHistorySnapshot&)>) = 0;
};
} // namespace loom_ai::ports
