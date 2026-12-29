#pragma once

#include <string>
#include <vector>

namespace evren::video {

[[nodiscard]] int run_process(
    const std::string& executable,
    const std::vector<std::string>& arguments
);

} // namespace evren::video
