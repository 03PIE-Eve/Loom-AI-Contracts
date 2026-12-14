#pragma once
#include "session.hpp"

namespace loom_ai::ports {
inline constexpr char directoryReferenceSessionKey[] = "loom.ai.session.directory-reference";

struct DirectoryReference {
    QString workspaceId, rootIdentity, relativeDirectory;
};

// An explicit directory mention contributes only its text to the question.
// Verify the live workspace and directory before admission. No search or read.
class DirectoryReferenceSessionPort {
public:
    virtual ~DirectoryReferenceSessionPort() = default;
    virtual Task submitWithDirectories(SubmitIntent, QVector<DirectoryReference>, plugin_runtime::CancellationToken) = 0;
};
}
