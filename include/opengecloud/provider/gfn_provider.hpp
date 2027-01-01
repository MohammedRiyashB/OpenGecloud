#pragma once

#include "opengecloud/provider/cloud_provider.hpp"

namespace opengecloud {

// Safe placeholder until NVIDIA provides an authorized, Tizen-compatible
// consumer-client integration. This class deliberately makes no private API calls.
class GfnProviderUnavailable final : public CloudProvider {
public:
    const char* providerId() const noexcept override;
    ProviderCapabilities capabilities() const noexcept override;
    Status beginSignIn() override;
    Status refreshLibrary() override;
    Status launchGame(const std::string& gameId) override;
    Status stopSession() override;
};

} // namespace opengecloud
