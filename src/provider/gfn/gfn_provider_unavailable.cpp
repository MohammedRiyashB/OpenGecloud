#include "opengecloud/provider/gfn_provider.hpp"

namespace opengecloud {

const char* GfnProviderUnavailable::providerId() const noexcept {
    return "nvidia-geforce-now";
}

ProviderCapabilities GfnProviderUnavailable::capabilities() const noexcept {
    return ProviderCapabilities{false, false, false, false};
}

Status GfnProviderUnavailable::beginSignIn() {
    return Status::failure(
        ErrorCode::NotConfigured,
        "No authorized Tizen-compatible GeForce NOW consumer-client interface is configured."
    );
}

Status GfnProviderUnavailable::refreshLibrary() {
    return Status::failure(
        ErrorCode::NotConfigured,
        "The GeForce NOW library interface is not configured."
    );
}

Status GfnProviderUnavailable::launchGame(const std::string& gameId) {
    if (gameId.empty()) {
        return Status::failure(ErrorCode::InvalidArgument, "gameId must not be empty.");
    }
    return Status::failure(
        ErrorCode::NotConfigured,
        "The GeForce NOW launch/session interface is not configured."
    );
}

Status GfnProviderUnavailable::stopSession() {
    return Status::failure(
        ErrorCode::NotConfigured,
        "There is no active GeForce NOW session adapter to stop."
    );
}

} // namespace opengecloud
