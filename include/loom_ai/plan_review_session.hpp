#pragma once
#include "plan_review.hpp"
#include <optional>

namespace loom_ai::ports {
inline constexpr char planReviewSessionKey[] = "loom.ai.session.plan-review";
enum class PlanReviewState { Pending, Decided, Approved, Rejected, Expired };

// Read alongside the selected SessionSnapshot. A Decided draft may only be
// verified again with the same persisted choice, including after a restart.
struct PlanReviewSnapshot {
    bool available = false, mayDecide = false, busy = false;
    std::optional<PlanReviewDraft> draft;
    QByteArray digest;
    PlanReviewState state = PlanReviewState::Expired;
    PlanReviewChoice choice = PlanReviewChoice::Unspecified;
};

class PlanReviewSessionPort {
public:
    virtual ~PlanReviewSessionPort() = default;
    virtual PlanReviewSnapshot planReview() const = 0;
    // Approval publishes a checklist. Verification never starts model or tool work.
    virtual Task decidePlan(PlanReviewScope scope, PlanReviewDecision decision) = 0;
};
}
