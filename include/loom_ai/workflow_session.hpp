#pragma once
#include "session.hpp"
#include "workflow_template.hpp"
#include <QHash>

namespace loom_ai::ports {
inline constexpr char sessionDetailsKey[] = "loom.ai.session.details";
inline constexpr char workflowSessionKey[] = "loom.ai.session.workflows.v2";

struct SessionDiagnostic {
    QJsonDocument document;
    QVector<QString> codes;
};

struct SessionReport {
    QString runId, childId, role, prompt, report, model, status, error;
};

struct SessionDetailsSnapshot {
    QString sessionId, historyId;
    QVector<SessionRow> catalog; // Entire local catalog, before UI/search filters.
    QHash<QString, QString> imageNames; // Run ID to display name. No image bytes.
    QVector<SessionReport> reports;
    qint64 tasks = 0, runs = 0, completedRuns = 0;
    qint64 inputTokens = 0, outputTokens = 0, completedCalls = 0, reportedCalls = 0;
};

class SessionDetailsPort {
public:
    virtual ~SessionDetailsPort() = default;
    virtual std::unique_ptr<SessionSubscription> watch(std::function<void(const SessionDetailsSnapshot&)>) = 0;
    virtual Task diagnostics(QString sessionId, std::shared_ptr<SessionDiagnostic>) = 0;
    // Historical preview carries no grant to send the image to a model.
    virtual Task historyImage(QString sessionId, QString runId, std::shared_ptr<SessionImage>) = 0;
};

struct WorkflowSessionSnapshot {
    QString sessionId;
    QVector<WorkflowTemplateDefinition> templates;
    QVector<WorkflowRunSnapshot> workflows;
};

class WorkflowSessionPort {
public:
    virtual ~WorkflowSessionPort() = default;
    virtual std::unique_ptr<SessionSubscription> watch(std::function<void(const WorkflowSessionSnapshot&)>) = 0;
    // Intent pins the destination, workspace, request key and route. The
    // template fields alone are the authorized model inputs.
    virtual Task start(SubmitIntent, QString templateId, QVector<WorkflowTextField>) = 0;
    virtual Task resume(WorkflowRunIdentity, ModelRoute) = 0;
    virtual Task cancel(WorkflowRunIdentity) = 0;
};
}
