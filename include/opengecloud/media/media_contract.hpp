#pragma once

#include "opengecloud/provider/cloud_provider.hpp"

#include <cstddef>
#include <cstdint>

namespace opengecloud {

enum class VideoCodec { Unknown, H264, H265, AV1 };
enum class AudioCodec { Unknown, Opus, AAC, PcmS16le };

struct StreamFormat {
    VideoCodec videoCodec{VideoCodec::Unknown};
    AudioCodec audioCodec{AudioCodec::Unknown};
    std::uint16_t width{0};
    std::uint16_t height{0};
    std::uint16_t framesPerSecond{0};
    std::uint32_t audioSampleRate{0};
    std::uint8_t audioChannels{0};
};

// Non-owning packet view. The producer retains ownership and must keep data
// valid until the sink call returns. Timestamps are microseconds on one stream clock.
struct EncodedPacketView {
    const std::uint8_t* data{nullptr};
    std::size_t size{0};
    std::uint64_t timestampUs{0};
    bool keyFrame{false};
};

class MediaSink {
public:
    virtual ~MediaSink() = default;
    virtual Status open(const StreamFormat& format) = 0;
    virtual Status submitVideo(const EncodedPacketView& packet) = 0;
    virtual Status submitAudio(const EncodedPacketView& packet) = 0;
    virtual void close() noexcept = 0;
};

} // namespace opengecloud
