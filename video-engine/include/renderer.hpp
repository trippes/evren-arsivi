#pragma once

#include <string>
#include <vector>

namespace evren::video {

struct RenderOptions {
    std::string input_image;
    std::string output_video;
    std::string ffmpeg_executable{"ffmpeg"};
    int duration_seconds{5};
};

struct TimelineRenderOptions {
    std::vector<std::string> scene_images;
    std::string output_video;
    std::string ffmpeg_executable{"ffmpeg"};
};

[[nodiscard]] bool render_still_image(
    const RenderOptions& options,
    std::string& error
);

[[nodiscard]] bool render_timeline(
    const TimelineRenderOptions& options,
    std::string& error
);

} // namespace evren::video
