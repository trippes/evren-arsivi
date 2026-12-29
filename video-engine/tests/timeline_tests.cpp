#include "timeline.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {

bool expect(const bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        return false;
    }
    return true;
}

} // namespace

int main() {
    bool passed = true;
    std::string error;

    const auto& scenes = evren::video::initial_cem_timeline();
    passed &= expect(scenes.size() == 6U, "initial timeline has six scenes");
    passed &= expect(
        evren::video::validate_timeline(scenes, 300, error),
        "initial timeline totals 300 seconds"
    );
    passed &= expect(error.empty(), "successful validation clears the error");

    const std::vector<evren::video::Scene> empty_scenes;
    passed &= expect(
        !evren::video::validate_timeline(empty_scenes, 0, error),
        "empty timeline is rejected"
    );

    auto invalid_duration = scenes;
    invalid_duration.front().duration_seconds = 0;
    passed &= expect(
        !evren::video::validate_timeline(invalid_duration, 300, error),
        "zero-duration scene is rejected"
    );

    passed &= expect(
        !evren::video::validate_timeline(scenes, 299, error),
        "runtime mismatch is rejected"
    );

    if (!passed) {
        return 1;
    }

    std::cout << "Timeline tests passed.\n";
    return 0;
}
