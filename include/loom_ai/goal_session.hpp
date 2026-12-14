#pragma once
#include "session.hpp"

namespace loom_ai::ports {
inline constexpr char goalSessionKey[] = "loom.ai.session.goals";

enum class GoalAction { SaveAndRun, Resume, Pause, Clear };

struct GoalSessionSnapshot {
    QString sessionId, workspaceId, goalId, objective, status;
    quint64 revision = 0;
    int admittedRounds = 0, roundLimit = 8;
    bool maySave = false, mayResume = false, mayPause = false, mayClear = false;
    bool modelControl = false;
    QString workspaceSearchGeneration;
};

struct GoalCommand {
    QString sessionId, workspaceId, goalId;
    quint64 revision = 0;
    GoalAction action = GoalAction::SaveAndRun;
    QString objective;
    int roundLimit = 8;
    ModelRoute route;
    bool modelControl = false;
    std::optional<SessionSearch> search;
    QString workspaceSearchGeneration;
};

class GoalSessionPort {
public:
    virtual ~GoalSessionPort() = default;
    virtual std::unique_ptr<SessionSubscription> watch(std::function<void(const GoalSessionSnapshot&)>) = 0;
    virtual Task command(GoalCommand) = 0;
};
}
