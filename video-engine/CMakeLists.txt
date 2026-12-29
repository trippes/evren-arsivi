cmake_minimum_required(VERSION 3.20)

project(evren_video_engine
    VERSION 0.1.0
    DESCRIPTION "Evren Arsivi documentary video production engine"
    LANGUAGES CXX
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
    libavformat
    libavcodec
    libavutil
    libavfilter
    libswscale
    libswresample
)

add_executable(evren-video
    src/main.cpp
    src/timeline.cpp
)

target_compile_features(evren-video PRIVATE cxx_std_20)
set_target_properties(evren-video PROPERTIES
    CXX_EXTENSIONS OFF
)

target_include_directories(evren-video PRIVATE include)
target_link_libraries(evren-video PRIVATE PkgConfig::FFMPEG)

if(MSVC)
    target_compile_options(evren-video PRIVATE /W4 /permissive-)
else()
    target_compile_options(evren-video PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
    )
endif()
