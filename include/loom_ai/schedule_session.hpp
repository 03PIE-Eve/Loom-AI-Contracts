#pragma once
#include "session.hpp"
#include "reminder_calendar.hpp"
#include "workflow_template.hpp"

namespace loom_ai::ports {
inline constexpr char scheduleSessionKey[] = "loom.ai.session.schedules.v2";

struct ScheduledWorkflowRow {
    QString id, materialName, model, status;
    qint64 dueAtUtcMs = 0;
    bool canCancel = false;
    std::optional<ReminderCalendarRule> rule;
    int approvedRuns = 1, admittedRuns = 0;
    QString templateId; // Empty for a material summary. Otherwise materialName is the template label.
};

struct ScheduleSnapshot {
    QString sessionId, historyId, workspaceId;
    bool available = false, recurring = false;
    QVector<ScheduledWorkflowRow> rows;
    QString error;
    bool templateOnce = false, templateRecurring = false;
};

class ScheduleSessionPort {
public:
    virtual ~ScheduleSessionPort() = default;
    virtual ScheduleSnapshot schedules() const = 0;
    // Both modes require a selected active session and a confirmed route. Use
    // intent.document and intent.text for an approved one-document summary.
    // For a template provide only its ordered, approved text fields.
    virtual Task schedule(SubmitIntent, QString historyId, qint64 dueAtUtcMs, qint64 expiresAtUtcMs,
                          std::optional<ReminderCalendarRule>, int maxRuns,
                          QString templateId = {}, QVector<WorkflowTextField> fields = {}) = 0;
    virtual Task cancel(QString historyId, QString sessionId, QString id) = 0;
};
}
