#pragma once

#include "opengecloud/core/session_state.hpp"
#include "opengecloud/provider/cloud_provider.hpp"

namespace opengecloud {

class SessionController {
public:
    SessionState state() const noexcept;
    Status transition(SessionState next);

    static bool isTransitionAllowed(SessionState from, SessionState to) noexcept;

private:
    SessionState state_{SessionState::Idle};
};

} // namespace opengecloud
