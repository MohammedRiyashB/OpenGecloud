#include "opengecloud/input/input_router.hpp"

namespace opengecloud {

void InputRouter::observe(const InputEvent& event) {
    const bool isHeldControl = event.kind == InputKind::Key ||
        event.kind == InputKind::MouseButton ||
        event.kind == InputKind::GamepadButton;
    if (!isHeldControl) {
        return;
    }

    const ControlKey key{event.kind, event.code};
    if (event.pressed) {
        held_.insert(key);
    } else {
        held_.erase(key);
    }
}

std::vector<InputEvent> InputRouter::releaseAll() noexcept {
    std::vector<InputEvent> releases;
    releases.reserve(held_.size());
    for (const ControlKey& control : held_) {
        InputEvent event;
        event.kind = control.first;
        event.code = control.second;
        event.pressed = false;
        releases.push_back(event);
    }
    held_.clear();
    return releases;
}

std::size_t InputRouter::heldControlCount() const noexcept {
    return held_.size();
}

} // namespace opengecloud
