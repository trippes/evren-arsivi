#include "process.hpp"

#include <cerrno>
#include <iostream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <string_view>
#include <vector>
#else
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace evren::video {

#ifdef _WIN32
namespace {

bool utf8_to_wide(const std::string& input, std::wstring& output) {
    if (input.empty()) {
        output.clear();
        return true;
    }

    const int required = MultiByteToWideChar(
        CP_UTF8,
        MB_ERR_INVALID_CHARS,
        input.data(),
        static_cast<int>(input.size()),
        nullptr,
        0
    );
    if (required <= 0) {
        return false;
    }

    output.resize(static_cast<std::size_t>(required));
    return MultiByteToWideChar(
        CP_UTF8,
        MB_ERR_INVALID_CHARS,
        input.data(),
        static_cast<int>(input.size()),
        output.data(),
        required
    ) == required;
}

std::wstring quote_windows_argument(const std::wstring& argument) {
    std::wstring quoted;
    quoted.push_back(L'"');

    std::size_t backslashes = 0;
    for (const wchar_t character : argument) {
        if (character == L'\\') {
            ++backslashes;
            continue;
        }

        if (character == L'"') {
            quoted.append(backslashes * 2U + 1U, L'\\');
            quoted.push_back(L'"');
            backslashes = 0;
            continue;
        }

        quoted.append(backslashes, L'\\');
        backslashes = 0;
        quoted.push_back(character);
    }

    quoted.append(backslashes * 2U, L'\\');
    quoted.push_back(L'"');
    return quoted;
}

} // namespace
#endif

int run_process(
    const std::string& executable,
    const std::vector<std::string>& arguments
) {
#ifdef _WIN32
    std::wstring wide_executable;
    if (!utf8_to_wide(executable, wide_executable)) {
        std::cerr << "Could not convert executable path to UTF-16.\n";
        return -1;
    }

    std::wstring command_line = quote_windows_argument(wide_executable);
    for (const auto& argument : arguments) {
        std::wstring wide_argument;
        if (!utf8_to_wide(argument, wide_argument)) {
            std::cerr << "Could not convert process argument to UTF-16.\n";
            return -1;
        }
        command_line.push_back(L' ');
        command_line += quote_windows_argument(wide_argument);
    }

    STARTUPINFOW startup_info{};
    startup_info.cb = sizeof(startup_info);
    PROCESS_INFORMATION process_info{};

    if (!CreateProcessW(
            wide_executable.c_str(),
            command_line.data(),
            nullptr,
            nullptr,
            FALSE,
            CREATE_NO_WINDOW,
            nullptr,
            nullptr,
            &startup_info,
            &process_info
        )) {
        std::cerr << "Could not start FFmpeg. Windows error: "
                  << GetLastError() << '\n';
        return -1;
    }

    const DWORD wait_result = WaitForSingleObject(process_info.hProcess, INFINITE);
    DWORD exit_code = 1;
    const bool exit_code_read = GetExitCodeProcess(process_info.hProcess, &exit_code) != 0;

    CloseHandle(process_info.hThread);
    CloseHandle(process_info.hProcess);

    if (wait_result != WAIT_OBJECT_0 || !exit_code_read) {
        std::cerr << "Could not collect FFmpeg process result.\n";
        return -1;
    }

    return static_cast<int>(exit_code);
#else
    std::vector<char*> argv;
    argv.reserve(arguments.size() + 2U);
    argv.push_back(const_cast<char*>(executable.c_str()));
    for (const auto& argument : arguments) {
        argv.push_back(const_cast<char*>(argument.c_str()));
    }
    argv.push_back(nullptr);

    const pid_t child = fork();
    if (child < 0) {
        std::cerr << "Could not create FFmpeg process. errno=" << errno << '\n';
        return -1;
    }

    if (child == 0) {
        execvp(executable.c_str(), argv.data());
        _exit(127);
    }

    int status = 0;
    pid_t waited = -1;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited < 0 && errno == EINTR);

    if (waited < 0) {
        std::cerr << "Could not wait for FFmpeg process. errno=" << errno << '\n';
        return -1;
    }

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    if (WIFSIGNALED(status)) {
        return 128 + WTERMSIG(status);
    }
    return -1;
#endif
}

} // namespace evren::video
