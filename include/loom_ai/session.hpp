#pragma once
#include "gateway.hpp"
#include <optional>

namespace loom_ai::ports {
inline constexpr char sessionKey[] = "loom.ai.session";
struct SessionRow {
    QString id, title, workspaceId;
    bool pinned = false, archived = false;
};
struct SessionTurn {
    QString runId, prompt, answer, error;
    bool running = false, cancelled = false;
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
struct SubmitIntent {
    QString sessionId, submissionId, text;
    ModelRoute route;
    QString workspaceId; // Optional first-turn selection.
    std::optional<SessionFile> file;
    std::optional<SessionImage> image;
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
};
}
