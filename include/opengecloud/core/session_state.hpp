#pragma once

namespace opengecloud {

enum class SessionState {
    Idle,
    CheckingProvider,
    ProviderReady,
    ProviderBlocked,
    Authenticating,
    Launching,
    Negotiating,
    Streaming,
    Reconnecting,
    Stopping,
    Failed
};

} // namespace opengecloud
