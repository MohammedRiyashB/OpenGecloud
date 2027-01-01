#pragma once

#include "opengecloud/input/input_event.hpp"

#include <cstddef>
#include <set>
#include <utility>
#include <vector>

namespace opengecloud {

class InputRouter {
public:
    void observe(const InputEvent& event);
    std::vector<InputEvent> releaseAll() noexcept;
    std::size_t heldControlCount() const noexcept;

private:
    using ControlKey = std::pair<InputKind, std::int32_t>;
    std::set<ControlKey> held_;
};

} // namespace opengecloud
