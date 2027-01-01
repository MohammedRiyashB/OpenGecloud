#pragma once

#include <cstdint>

namespace opengecloud {

enum class InputKind { Key, MouseButton, GamepadButton, GamepadAxis, MouseMove, MouseWheel };

struct InputEvent {
    InputKind kind{InputKind::Key};
    std::int32_t code{0};
    float x{0.0F};
    float y{0.0F};
    bool pressed{false};
};

} // namespace opengecloud
