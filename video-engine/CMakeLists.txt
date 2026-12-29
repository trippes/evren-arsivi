cmake_minimum_required(VERSION 3.20)

project(evren_video_engine
    VERSION 0.2.0
    DESCRIPTION "Evren Arsivi documentary video production engine"
    LANGUAGES CXX
)

add_executable(evren-video
    src/main.cpp
    src/timeline.cpp
    src/process.cpp
    src/renderer.cpp
)

target_compile_features(evren-video PRIVATE cxx_std_20)
set_target_properties(evren-video PROPERTIES
    CXX_EXTENSIONS OFF
)

target_include_directories(evren-video PRIVATE include)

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
