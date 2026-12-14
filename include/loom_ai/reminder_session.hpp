#pragma once
#include "session.hpp"
#include "reminder_proposal.hpp"

namespace loom_ai::ports {
inline constexpr char reminderSessionKey[] = "loom.ai.session.reminders";
struct ReminderMessage { QString id, title, prompt; qint64 dueAtUtcMs = 0; };
struct ReminderSnapshot {
    QString historyId, sessionId;
    bool available = false, proposalAvailable = false;
    QVector<ReminderCalendarEntry> rows;
    QVector<ReminderMessage> inbox;
    QString error;
};
enum class ReminderAction { Create, Edit, Cancel };
struct ReminderCommand {
    ReminderAction action = ReminderAction::Create;
    QString historyId, sessionId, id;
    ReminderEdit edit; // For Create, timing is mandatory.
    std::optional<ReminderCalendarEntry> expected; // Required for edits and cancellations.
};
struct ReminderSuggestion {
    ReminderProposal proposal;
    std::optional<ReminderCalendarEntry> expected; // Session resolves R1, R2 against the approved snapshot.
};
class ReminderSessionPort {
public:
    virtual ~ReminderSessionPort() = default;
    virtual ReminderSnapshot reminders() const = 0;
    virtual Task changeReminder(ReminderCommand) = 0;
    // Caller displays the content and destination before requesting a suggestion.
    // No scheduling effect. A confirmed suggestion requires a separate changeReminder.
    virtual Task suggestReminder(ReminderSnapshot, QString input, std::optional<qint64> explicitAt,
                                 ModelRoute, plugin_runtime::CancellationToken, std::shared_ptr<ReminderSuggestion>) = 0;
};
}
