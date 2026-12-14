#pragma once
#include "ports.hpp"

namespace loom_ai::ports {
inline constexpr char titleSessionKey[] = "loom.ai.session.titles";

class TitleSessionPort {
public:
    virtual ~TitleSessionPort() = default;
    virtual bool autoTitle() const = 0;
    // Defaults off. When enabled only the first direct question can be used.
    virtual Task setAutoTitle(bool enabled) = 0;
};
}
