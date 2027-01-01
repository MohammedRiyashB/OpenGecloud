#pragma once

#include "opengecloud/provider/cloud_provider.hpp"

#include <string>

namespace opengecloud {

struct GfnDeepLinkParameters {
    std::string gameId;
    std::string utmSource;
    std::string utmCampaign;
    std::string utmMedium;
    std::string utmTerm;
    std::string utmContent;
};

// Builds NVIDIA's documented game-details deep link. This only creates a URL;
// it does not authenticate, provision a session, open a browser, or receive video.
Status buildGfnDeepLink(
    const GfnDeepLinkParameters& parameters,
    std::string& outputUrl
);

} // namespace opengecloud
