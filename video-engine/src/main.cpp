#include "renderer.hpp"
#include "timeline.hpp"

#include <charconv>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

namespace {

void print_usage() {
    std::cout
        << "Evren Video Engine 0.3.0\n"
        << "Usage:\n"
        << "  evren-video\n"
        << "  evren-video render-still INPUT_IMAGE OUTPUT.mp4 "
           "[DURATION_SECONDS] [FFMPEG_EXECUTABLE]\n"
        << "  evren-video render-timeline OUTPUT.mp4 "
           "SCENE_1_IMAGE SCENE_2_IMAGE SCENE_3_IMAGE "
           "SCENE_4_IMAGE SCENE_5_IMAGE SCENE_6_IMAGE "
           "[FFMPEG_EXECUTABLE]\n\n"
        << "The six-scene timeline renders 300 seconds at 1920x1080, 30 FPS.\n"
        << "Existing output files are never overwritten.\n";
}

bool parse_duration(const std::string_view value, int& duration) {
    const char* const begin = value.data();
    const char* const end = begin + value.size();
    const auto result = std::from_chars(begin, end, duration);
    return result.ec == std::errc{} && result.ptr == end;
}

} // namespace

int main(const int argc, char* argv[]) {
    if (argc >= 2 && std::string_view(argv[1]) == "--help") {
        print_usage();
        return 0;
    }

    if (argc >= 2 && std::string_view(argv[1]) == "render-still") {
        if (argc < 4 || argc > 6) {
            print_usage();
            return 2;
        }

        evren::video::RenderOptions options;
        options.input_image = argv[2];
        options.output_video = argv[3];

        if (argc >= 5 && !parse_duration(argv[4], options.duration_seconds)) {
            std::cerr << "Duration must be a whole number of seconds.\n";
            return 2;
        }
        if (argc == 6) {
            options.ffmpeg_executable = argv[5];
        }

        std::string error;
        if (!evren::video::render_still_image(options, error)) {
            std::cerr << "Render failed: " << error << '\n';
            return 1;
        }
        std::cout << "MP4 created: " << options.output_video << '\n';
        return 0;
    }

    if (argc >= 2 && std::string_view(argv[1]) == "render-timeline") {
        if (argc != 9 && argc != 10) {
            print_usage();
            return 2;
        }

        evren::video::TimelineRenderOptions options;
        options.output_video = argv[2];
        for (int index = 3; index <= 8; ++index) {
            options.scene_images.emplace_back(argv[index]);
        }
        if (argc == 10) {
            options.ffmpeg_executable = argv[9];
        }

        std::string error;
        if (!evren::video::render_timeline(options, error)) {
            std::cerr << "Timeline render failed: " << error << '\n';
            return 1;
        }
        std::cout << "Five-minute timeline rendered: "
                  << options.output_video << '\n';
        return 0;
    }

    if (argc != 1) {
        print_usage();
        return 2;
    }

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

    std::cout << "Evren Video Engine 0.3.0\n"
              << "Timeline: Sah Cem Sultan\n"
              << "Scenes: " << scenes.size() << '\n'
              << "Runtime: " << target_runtime_seconds << " seconds\n"
              << "Timeline validation: OK\n"
              << "Use --help for rendering commands.\n";
    return 0;
}
