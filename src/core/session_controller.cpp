#include "opengecloud/core/session_controller.hpp"

namespace opengecloud {

SessionState SessionController::state() const noexcept {
    return state_;
}

Status SessionController::transition(SessionState next) {
    if (!isTransitionAllowed(state_, next)) {
        return Status::failure(
            ErrorCode::InvalidTransition,
            "Session state transition is not allowed."
        );
    }

    state_ = next;
    return Status::success();
}

bool SessionController::isTransitionAllowed(
    SessionState from,
    SessionState to
) noexcept {
    if (from == to) {
        return false;
    }

    switch (from) {
        case SessionState::Idle:
            return to == SessionState::CheckingProvider;
        case SessionState::CheckingProvider:
            return to == SessionState::ProviderReady ||
                   to == SessionState::ProviderBlocked ||
                   to == SessionState::Failed;
        case SessionState::ProviderReady:
            return to == SessionState::Authenticating ||
                   to == SessionState::Launching ||
                   to == SessionState::Idle;
        case SessionState::ProviderBlocked:
            return to == SessionState::Idle;
        case SessionState::Authenticating:
            return to == SessionState::ProviderReady || to == SessionState::Failed;
        case SessionState::Launching:
            return to == SessionState::Negotiating || to == SessionState::Failed;
        case SessionState::Negotiating:
            return to == SessionState::Streaming || to == SessionState::Failed;
        case SessionState::Streaming:
            return to == SessionState::Reconnecting ||
                   to == SessionState::Stopping ||
                   to == SessionState::Failed;
        case SessionState::Reconnecting:
            return to == SessionState::Streaming ||
                   to == SessionState::Stopping ||
                   to == SessionState::Failed;
        case SessionState::Stopping:
            return to == SessionState::Idle || to == SessionState::Failed;
        case SessionState::Failed:
            return to == SessionState::Idle;
    }
    return false;
}

} // namespace opengecloud
