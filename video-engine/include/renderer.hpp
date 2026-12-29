#pragma once

#include <string>

namespace evren::video {

struct RenderOptions {
    std::string input_image;
    std::string output_video;
    std::string ffmpeg_executable{"ffmpeg"};
    int duration_seconds{5};
};

[[nodiscard]] bool render_still_image(
    const RenderOptions& options,
    std::string& error
);

} // namespace evren::video
