#pragma once
#include "directory_reference_session.hpp"
#include "workspace_review.hpp"

namespace loom_ai::ports {
inline constexpr char workspaceReviewSessionKey[] = "loom.ai.session.workspace-review";
struct WorkspaceReviewGrant {
    QString workspaceId, rootIdentity, generation;
};
struct WorkspaceReviewInfo {
    QString historyId, sessionId, runId, metadata;
    bool previewAvailable = false;
};

// One opt-in turn. Never forward either snapshot to the model. Only the
// sanitized metadata survives the lifetime of the local preview cache.
class WorkspaceReviewSessionPort {
public:
    virtual ~WorkspaceReviewSessionPort() = default;
    virtual QString reviewGeneration() const = 0;
    virtual Task submitWithReview(SubmitIntent, WorkspaceReviewGrant, QVector<DirectoryReference>,
                                  plugin_runtime::CancellationToken) = 0;
    virtual QVector<WorkspaceReviewInfo> reviews(QString sessionId) const = 0;
    virtual Task previewReview(WorkspaceReviewInfo, std::shared_ptr<WorkspaceReviewReport>) = 0;
};
}
