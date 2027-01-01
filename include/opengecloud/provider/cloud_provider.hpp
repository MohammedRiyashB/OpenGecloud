#pragma once

#include <string>
#include <utility>

namespace opengecloud {

enum class ErrorCode {
    None,
    NotConfigured,
    InvalidArgument,
    InvalidTransition,
    UnsupportedPlatform,
    NetworkUnavailable,
    NotImplemented
};

struct Status {
    ErrorCode code{ErrorCode::None};
    std::string message;

    bool ok() const noexcept { return code == ErrorCode::None; }

    static Status success() {
        return Status{ErrorCode::None, "ok"};
    }

    static Status failure(ErrorCode error, std::string detail) {
        return Status{error, std::move(detail)};
    }
};

struct ProviderCapabilities {
    bool signIn{false};
    bool gameLibrary{false};
    bool launchGame{false};
    bool receiveStream{false};
};

class CloudProvider {
public:
    virtual ~CloudProvider() = default;

    virtual const char* providerId() const noexcept = 0;
    virtual ProviderCapabilities capabilities() const noexcept = 0;
    virtual Status beginSignIn() = 0;
    virtual Status refreshLibrary() = 0;
    virtual Status launchGame(const std::string& gameId) = 0;
    virtual Status stopSession() = 0;
};

} // namespace opengecloud
