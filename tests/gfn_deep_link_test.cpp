#include "opengecloud/provider/gfn_deep_link.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

} // namespace

int main() {
    using namespace opengecloud;

    GfnDeepLinkParameters parameters;
    parameters.gameId = "game id&edition";
    parameters.utmSource = "OpenGecloud TV";
    parameters.utmCampaign = "GFN launch/phase 1";
    parameters.utmMedium = "remote control";
    parameters.utmTerm = "action+rpg";
    parameters.utmContent = "hero banner";

    std::string url;
    const Status result = buildGfnDeepLink(parameters, url);
    require(result.ok(), "complete parameters should produce a deep link");
    require(
        url == "https://play.geforcenow.com/games?game-id=game%20id%26edition"
               "&utm_source=OpenGecloud%20TV"
               "&utm_campaign=GFN%20launch%2Fphase%201"
               "&utm_medium=remote%20control"
               "&utm_term=action%2Brpg"
               "&utm_content=hero%20banner",
        "query values must be percent-encoded using the documented parameter names"
    );

    GfnDeepLinkParameters missing;
    missing.gameId = "valid-game";
    missing.utmSource = "OpenGecloud";
    const Status invalid = buildGfnDeepLink(missing, url);
    require(!invalid.ok(), "missing campaign must be rejected");
    require(invalid.code == ErrorCode::InvalidArgument, "missing parameters use InvalidArgument");
    require(url.empty(), "failed generation must not leave a stale URL");

    std::cout << "OpenGecloud GFN deep-link tests passed.\n";
    return EXIT_SUCCESS;
}
