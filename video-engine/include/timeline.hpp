#pragma once

#include <string>
#include <vector>

namespace evren::video {

struct Scene {
    std::string id;
    std::string title;
    int duration_seconds;
    bool alternate_history;
};

[[nodiscard]] const std::vector<Scene>& initial_cem_timeline();
[[nodiscard]] bool validate_timeline(
    const std::vector<Scene>& scenes,
    int expected_duration_seconds,
    std::string& error
);

} // namespace evren::video
