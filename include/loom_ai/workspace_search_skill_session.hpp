#pragma once
#include "session.hpp"
#include "workspace_search_skill.hpp"

namespace loom_ai::ports {
inline constexpr char workspaceSearchSkillSessionKey[] = "loom.ai.session.workspace-search-skill";

// Only for an explicitly selected revision of the literal search skill.
// Keep the reviewed Harness generation alongside the directory and model.
// No attachments, chat history, automatic routing or implicit fallback.
class WorkspaceSearchSkillSessionPort {
public:
    virtual ~WorkspaceSearchSkillSessionPort() = default;
    virtual QString generation() const = 0; // Empty when the tool is unavailable.
    virtual Task submitSkill(SubmitIntent intent, QString generation) = 0;
};
}
