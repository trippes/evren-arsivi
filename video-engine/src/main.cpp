#include "timeline.hpp"

extern "C" {
#include <libavcodec/version.h>
#include <libavfilter/version.h>
#include <libavformat/version.h>
#include <libavutil/version.h>
#include <libswresample/version.h>
#include <libswscale/version.h>
}

#include <iostream>
#include <string>

int main() {
    constexpr int target_runtime_seconds = 5 * 60;

    std::string validation_error;
    const auto& scenes = evren::video::initial_cem_timeline();

    if (!evren::video::validate_timeline(
            scenes,
            target_runtime_seconds,
            validation_error
        )) {
        std::cerr << "Timeline validation failed: "
                  << validation_error << '\n';
        return 1;
    }

    std::cout << "Evren Video Engine 0.1.0\n"
              << "Timeline: Sah Cem Sultan\n"
              << "Scenes: " << scenes.size() << '\n'
              << "Runtime: " << target_runtime_seconds << " seconds\n"
              << "FFmpeg library versions (runtime):\n"
              << "  libavformat: " << avformat_version() << '\n'
              << "  libavcodec: " << avcodec_version() << '\n'
              << "  libavutil: " << avutil_version() << '\n'
              << "  libavfilter: " << avfilter_version() << '\n'
              << "  libswscale: " << swscale_version() << '\n'
              << "  libswresample: " << swresample_version() << '\n'
              << "Timeline validation: OK\n"
              << "Rendering is not implemented in this bootstrap version.\n";

    return 0;
}
