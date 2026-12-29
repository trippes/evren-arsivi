#include "renderer.hpp"

#include "process.hpp"
#include "timeline.hpp"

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

bool resolve_output_path(
    const std::string& requested_path,
    std::filesystem::path& output_path,
    std::string& error
) {
    if (requested_path.empty()) {
        error = "Output video path is required.";
        return false;
    }

    std::error_code filesystem_error;
    output_path = std::filesystem::absolute(requested_path, filesystem_error);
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
    return true;
}

bool verify_output_file(
    const std::filesystem::path& output_path,
    std::string& error
) {
    std::error_code filesystem_error;
    if (!std::filesystem::is_regular_file(output_path, filesystem_error) ||
        filesystem_error) {
        error = "FFmpeg returned success, but the output MP4 is missing.";
        return false;
    }

    const auto output_size = std::filesystem::file_size(output_path, filesystem_error);
    if (filesystem_error || output_size == 0U) {
        error = "FFmpeg returned success, but the output MP4 is empty or unreadable.";
        return false;
    }
    error.clear();
    return true;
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

    std::filesystem::path output_path;
    if (!resolve_output_path(options.output_video, output_path, error)) {
        return false;
    }

    const std::vector<std::string> arguments{
        "-hide_banner", "-loglevel", "warning", "-n",
        "-loop", "1", "-framerate", "30",
        "-i", path_to_utf8(input_path),
        "-t", std::to_string(options.duration_seconds),
        "-vf",
        "scale=1920:1080:force_original_aspect_ratio=decrease:force_divisible_by=2,"
        "pad=1920:1080:(ow-iw)/2:(oh-ih)/2,setsar=1",
        "-r", "30", "-c:v", "libx264", "-preset", "veryfast",
        "-crf", "23", "-pix_fmt", "yuv420p",
        "-threads", "1", "-filter_threads", "1",
        "-an", "-movflags", "+faststart", "-f", "mp4",
        path_to_utf8(output_path)
    };

    const int exit_code = run_process(options.ffmpeg_executable, arguments);
    if (exit_code != 0) {
        error = "FFmpeg failed with exit code " + std::to_string(exit_code) +
                ". Check the input image, FFmpeg installation, and output permissions.";
        return false;
    }
    return verify_output_file(output_path, error);
}

bool render_timeline(
    const TimelineRenderOptions& options,
    std::string& error
) {
    const auto& scenes = initial_cem_timeline();
    if (options.ffmpeg_executable.empty()) {
        error = "FFmpeg executable path cannot be empty.";
        return false;
    }
    if (options.scene_images.size() != scenes.size()) {
        error = "Exactly six scene images are required, in timeline order.";
        return false;
    }

    std::filesystem::path output_path;
    if (!resolve_output_path(options.output_video, output_path, error)) {
        return false;
    }

    std::vector<std::string> arguments{
        "-hide_banner", "-loglevel", "warning", "-n"
    };
    std::string filter_graph;

    for (std::size_t index = 0; index < scenes.size(); ++index) {
        std::error_code filesystem_error;
        const std::filesystem::path image_path =
            std::filesystem::absolute(options.scene_images[index], filesystem_error);
        if (filesystem_error || !std::filesystem::is_regular_file(image_path)) {
            error = "Scene image " + std::to_string(index + 1U) +
                    " does not exist or is not a regular file.";
            return false;
        }

        arguments.insert(
            arguments.end(),
            {"-loop", "1", "-framerate", "30",
             "-t", std::to_string(scenes[index].duration_seconds),
             "-i", path_to_utf8(image_path)}
        );

        filter_graph +=
            "[" + std::to_string(index) + ":v]"
            "scale=1920:1080:force_original_aspect_ratio=decrease:force_divisible_by=2,"
            "pad=1920:1080:(ow-iw)/2:(oh-ih)/2,setsar=1,format=yuv420p"
            "[scene" + std::to_string(index) + "];";
    }

    for (std::size_t index = 0; index < scenes.size(); ++index) {
        filter_graph += "[scene" + std::to_string(index) + "]";
    }
    filter_graph += "concat=n=6:v=1:a=0[outv]";

    arguments.insert(
        arguments.end(),
        {"-filter_complex", filter_graph,
         "-map", "[outv]", "-t", "300",
         "-r", "30", "-c:v", "libx264", "-preset", "veryfast",
         "-crf", "23", "-pix_fmt", "yuv420p",
         "-threads", "1", "-filter_threads", "1",
         "-an", "-movflags", "+faststart", "-f", "mp4",
         path_to_utf8(output_path)}
    );

    const int exit_code = run_process(options.ffmpeg_executable, arguments);
    if (exit_code != 0) {
        error = "FFmpeg failed with exit code " + std::to_string(exit_code) +
                ". Check all six images, FFmpeg filters, and output permissions.";
        return false;
    }
    return verify_output_file(output_path, error);
}

} // namespace evren::video
