#pragma once
#include "gateway.hpp"
#include "agent_presets.hpp"
#include "user_question.hpp"
#include "workspace_search_artifact.hpp"
#include <optional>

namespace loom_ai::ports {
inline const plugin_runtime::ServiceKey sessionKey{"loom.ai.session", 3};
struct SessionRow {
    QString id, title, workspaceId;
    bool pinned = false, archived = false;
    QString sourceConversationId;
};
struct SessionEvent { QString id, kind, text; bool checked = false; };
struct SessionTurn {
    QString runId, prompt, answer, error;
    bool running = false, cancelled = false;
    bool agent = false;
    QVector<SessionEvent> events;
    // Rebuilt from the live owner's authorization only, never from an old event.
    QString pendingActionId, pendingActionSummary;
    QString model, endpoint, materialName;
    QStringList references;
    qint64 inputTokens = 0, outputTokens = 0;
    QString searchMetadata;
    bool hasSearchArtifact = false;
    QString presetId;
    std::optional<UserQuestionBatch> question; // Pending batch, only while waiting for input.
};
struct SessionWorkspace { QString id, name, rootPath, rootIdentity; };
struct SessionSnapshot {
    quint64 revision = 0;
    QVector<SessionRow> sessions;
    QString selectedId; // Empty denotes an unsaved conversation.
    QVector<SessionTurn> turns;
    QString error;
    bool busy = false;
    QVector<SessionWorkspace> workspaces;
    QString selectedWorkspaceId;
    bool agentAvailable = false;
    bool searchAvailable = false;
    QVector<AgentPreset> presets;
    bool questionAvailable = false;
    QByteArray historyApproval; // Non-empty when prior text requires explicit user approval.
};
// Single-use approvals. A file grant is bound to a Files-verified workspace
// and content digest. Session resolves the root and reads bytes through Files.
struct SessionFile {
    QString workspaceId, rootIdentity, relativeFile;
    QByteArray digest;
    QString approvedEndpoint, approvedModel;
};
struct SessionImage {
    QString name;
    QByteArray bytes;
    QString mime, approvedModel, approvedEndpoint;
};
struct SessionSearch {
    QString workspaceId, rootIdentity, relativeDirectory;
};
// One explicit attachment grant, from a local text picker or selected excerpt.
struct SessionDocument {
    QString name;
    QByteArray utf8;
    QString approvedModel, approvedEndpoint;
};
struct SubmitIntent {
    QString sessionId, submissionId, text;
    ModelRoute route;
    QString workspaceId; // Optional first-turn selection.
    std::optional<SessionFile> file;
    std::optional<SessionImage> image;
    bool agent = false; // Enhanced mode requires active Agent and Harness services.
    std::optional<SessionSearch> search; // Current question only, no attachments.
    std::optional<SessionDocument> document;
    QString presetId;
    bool currentOnly = false;
    QByteArray historyApproval; // Only echo the reviewed snapshot for this submission.
};
enum class SessionAction { Select, Rename, Pin, Unpin, Archive, Restore, Search, OpenHistory,
                           Branch, CreateWorkspace, RenameWorkspace, RemoveWorkspace, Move, SetWorkspaceRoot };
struct SessionCommand {
    SessionAction action;
    QString sessionId, value;
};
class SessionSubscription {
public:
    virtual ~SessionSubscription() = default; // Destroy on the application thread to unsubscribe.
};
// Observe current snapshot immediately, then full snapshots with increasing revisions.
// Reopening a view does not create a new conversation or start inference.
class SessionPort {
public:
    virtual ~SessionPort() = default;
    virtual std::unique_ptr<SessionSubscription> subscribe(std::function<void(const SessionSnapshot&)>) = 0;
    virtual plugin_runtime::Task<void> command(SessionCommand) = 0;
    virtual plugin_runtime::Task<void> submit(SubmitIntent) = 0; // Settles on admission, not generation.
    virtual plugin_runtime::Task<void> cancel(QString runId) = 0;
    virtual plugin_runtime::Task<void> answer(QString runId, QString actionId, bool allow) = 0;
    virtual plugin_runtime::Task<void> openSearchArtifact(QString sessionId, QString runId,
                                                          std::shared_ptr<WorkspaceSearchArtifact>) = 0;
    virtual plugin_runtime::Task<void> checkStep(QString runId, QString eventId, bool checked) = 0;
    virtual plugin_runtime::Task<void> respond(UserQuestionBatch, UserQuestionSubmission, ModelRoute) = 0;
};
}
