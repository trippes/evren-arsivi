#include "timeline.hpp"

#include <numeric>

namespace evren::video {

const std::vector<Scene>& initial_cem_timeline() {
    static const std::vector<Scene> scenes{
        {"opening", "Bir sehzadenin dogusu", 40, false},
        {"education", "Sehzadenin yetismesi", 45, false},
        {"succession", "1481: Taht mucadelesi", 50, false},
        {"exile", "Surgun ve Avrupa", 50, false},
        {"turning-point", "Tarihin kirilma noktasi", 65, true},
        {"new-history", "Sah Cem: Baska bir tarih", 50, true},
    };
    return scenes;
}

bool validate_timeline(
    const std::vector<Scene>& scenes,
    const int expected_duration_seconds,
    std::string& error
) {
    if (scenes.empty()) {
        error = "Timeline must contain at least one scene.";
        return false;
    }

    for (const auto& scene : scenes) {
        if (scene.id.empty() || scene.title.empty()) {
            error = "Every scene must have an id and title.";
            return false;
        }
        if (scene.duration_seconds <= 0) {
            error = "Scene durations must be positive.";
            return false;
        }
    }

    const int total_duration = std::accumulate(
        scenes.begin(),
        scenes.end(),
        0,
        [](const int total, const Scene& scene) {
            return total + scene.duration_seconds;
        }
    );

    if (total_duration != expected_duration_seconds) {
        error = "Timeline duration does not match the expected runtime.";
        return false;
    }

    error.clear();
    return true;
}

} // namespace evren::video
