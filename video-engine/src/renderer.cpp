#include "renderer.hpp"

#include "process.hpp"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

namespace evren::video {
namespace {

std::string path_to_utf8(const std::filesystem::path& path) {
    const auto encoded = path.u8string();
    return std::string(
        reinterpret_cast<const char*>(encoded.data()),
        encoded.size()
    );
}

std::string lowercase(std::string value) {
    std::transform(
        value.begin(),
        value.end(),
        value.begin(),
        [](const unsigned char character) {
            return static_cast<char>(std::tolower(character));
        }
    );
    return value;
}

} // namespace

bool render_still_image(
    const RenderOptions& options,
    std::string& error
) {
    if (options.input_image.empty() || options.output_video.empty()) {
        error = "Input image and output video paths are required.";
        return false;
    }
    if (options.ffmpeg_executable.empty()) {
        error = "FFmpeg executable path cannot be empty.";
        return false;
    }
    if (options.duration_seconds < 1 || options.duration_seconds > 300) {
        error = "Duration must be between 1 and 300 seconds.";
        return false;
    }

    std::error_code filesystem_error;
    const std::filesystem::path input_path =
        std::filesystem::absolute(options.input_image, filesystem_error);
    if (filesystem_error || !std::filesystem::is_regular_file(input_path)) {
        error = "Input image does not exist or is not a regular file.";
        return false;
    }

    filesystem_error.clear();
    const std::filesystem::path output_path =
        std::filesystem::absolute(options.output_video, filesystem_error);
    if (filesystem_error) {
        error = "Could not resolve the output path.";
        return false;
    }
    if (lowercase(path_to_utf8(output_path.extension())) != ".mp4") {
        error = "Output file must use the .mp4 extension.";
        return false;
    }
    if (std::filesystem::exists(output_path, filesystem_error)) {
        error = "Output already exists; refusing to overwrite it.";
        return false;
    }
    if (filesystem_error) {
        error = "Could not inspect the output path.";
        return false;
    }

    const std::vector<std::string> arguments{
        "-hide_banner",
        "-loglevel", "warning",
        "-n",
        "-loop", "1",
        "-framerate", "30",
        "-i", path_to_utf8(input_path),
        "-t", std::to_string(options.duration_seconds),
        "-vf",
        "scale=1920:1080:force_original_aspect_ratio=decrease:force_divisible_by=2,"
        "pad=1920:1080:(ow-iw)/2:(oh-ih)/2,setsar=1",
        "-r", "30",
        "-c:v", "libx264",
        "-preset", "veryfast",
        "-crf", "23",
        "-pix_fmt", "yuv420p",
        "-threads", "1",
        "-filter_threads", "1",
        "-an",
        "-movflags", "+faststart",
        "-f", "mp4",
        path_to_utf8(output_path)
    };

    const int exit_code = run_process(options.ffmpeg_executable, arguments);
    if (exit_code != 0) {
        error = "FFmpeg failed with exit code " + std::to_string(exit_code) +
                ". Check the input image, FFmpeg installation, and output permissions.";
        return false;
    }

    if (!std::filesystem::is_regular_file(output_path, filesystem_error) ||
        filesystem_error ||
        std::filesystem::file_size(output_path, filesystem_error) == 0U ||
        filesystem_error) {
        error = "FFmpeg returned success, but the output MP4 is missing or empty.";
        return false;
    }

    error.clear();
    return true;
}

} // namespace evren::video
