#include "opengecloud/provider/gfn_deep_link.hpp"

#include <cctype>
#include <string_view>

namespace opengecloud {
namespace {

bool hasRequiredValue(const std::string& value) {
    for (unsigned char ch : value) {
        if (!std::isspace(ch)) {
            return true;
        }
    }
    return false;
}

std::string encodeQueryComponent(std::string_view value) {
    static constexpr char hex[] = "0123456789ABCDEF";
    std::string encoded;
    encoded.reserve(value.size());

    for (unsigned char ch : value) {
        const bool unreserved =
            (ch >= 'A' && ch <= 'Z') ||
            (ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9') ||
            ch == '-' || ch == '.' || ch == '_' || ch == '~';

        if (unreserved) {
            encoded.push_back(static_cast<char>(ch));
        } else {
            encoded.push_back('%');
            encoded.push_back(hex[(ch >> 4U) & 0x0FU]);
            encoded.push_back(hex[ch & 0x0FU]);
        }
    }

    return encoded;
}

void appendOptional(
    std::string& url,
    const char* key,
    const std::string& value
) {
    if (!value.empty()) {
        url.push_back('&');
        url += key;
        url.push_back('=');
        url += encodeQueryComponent(value);
    }
}

} // namespace

Status buildGfnDeepLink(
    const GfnDeepLinkParameters& parameters,
    std::string& outputUrl
) {
    outputUrl.clear();

    if (!hasRequiredValue(parameters.gameId) ||
        !hasRequiredValue(parameters.utmSource) ||
        !hasRequiredValue(parameters.utmCampaign)) {
        return Status::failure(
            ErrorCode::InvalidArgument,
            "GFN deep links require gameId, utmSource, and utmCampaign."
        );
    }

    outputUrl =
        "https://play.geforcenow.com/games?game-id=" +
        encodeQueryComponent(parameters.gameId) +
        "&utm_source=" + encodeQueryComponent(parameters.utmSource) +
        "&utm_campaign=" + encodeQueryComponent(parameters.utmCampaign);

    appendOptional(outputUrl, "utm_medium", parameters.utmMedium);
    appendOptional(outputUrl, "utm_term", parameters.utmTerm);
    appendOptional(outputUrl, "utm_content", parameters.utmContent);

    return Status::success();
}

} // namespace opengecloud
