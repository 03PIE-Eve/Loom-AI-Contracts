#pragma once
#include "session.hpp"
#include <QHash>

namespace loom_ai::ports {
inline constexpr char readArtifactSessionKey[] = "loom.ai.session.read-artifacts";

struct ReadArtifactSnapshot {
    QString sessionId, workspaceId;
    bool available = false;
    QHash<QString, QString> pendingReads; // runId -> actionId, eligible for separate retention consent.
    QStringList artifacts; // Run IDs with a persisted reference, scoped to the selected session.
};

struct ReadArtifactPreview {
    QString sessionId, workspaceId, runId, name, text; // Local display only, LF-normalized UTF-16 text.
    QByteArray fileSha256, permit;
    bool archived = false;
    ModelRoute route;
};

struct ReadArtifactExcerpt {
    QString runId;
    QByteArray permit, selectionSha256; // SHA-256 hex of the selected display text encoded as UTF-8.
    int start = 0, length = 0; // UTF-16 offsets into ReadArtifactPreview.text. At most 4 KiB in UTF-8.
};

class ReadArtifactSessionPort {
public:
    virtual ~ReadArtifactSessionPort() = default;
    virtual ReadArtifactSnapshot readArtifacts() const = 0;
    virtual Task approveAndRetain(QString runId, QString actionId) = 0;
    virtual Task openReadArtifact(QString sessionId, QString runId, std::shared_ptr<ReadArtifactPreview>) = 0;
    // A fresh preview permit and a user-confirmed, text-only, currentOnly direct request are required.
    // The owner reopens the artifact, verifies the selection, and sends only the selected text with the new question.
    virtual Task submitReadExcerpt(SubmitIntent, ReadArtifactExcerpt) = 0;
};
}
