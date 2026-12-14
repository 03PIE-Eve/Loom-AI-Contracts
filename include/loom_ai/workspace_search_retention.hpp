#pragma once
#include "workspace_search_artifact.hpp"

namespace loom_ai::ports {
inline constexpr char workspaceSearchRetentionKey[] = "loom.ai.session.workspace-search-retention";

// Only ordinary literal searches may keep additional matches. Ask the
// live owner after checkout and receipt settlement, before writing any
// extended result. A missing owner or stale key means no persistence.
class WorkspaceSearchRetentionPort {
public:
    virtual ~WorkspaceSearchRetentionPort() = default;
    virtual bool allowExtendedMatches(const WorkspaceSearchArtifactKey&) const = 0;
};
}
