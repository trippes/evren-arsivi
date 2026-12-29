# Evren Arsivi Video Engine

C++20 and FFmpeg-based production tool for Evren Arsivi documentary projects.

## Current project

- Film: Sah Cem Sultan
- Style: historical documentary
- Target runtime: 5 minutes
- Output target: 1920x1080, 30 FPS, H.264 video, AAC audio

## Scope of this bootstrap

This first version establishes the build system, FFmpeg development-library discovery, and a validated six-scene timeline. It reports the runtime versions of the linked FFmpeg libraries.

**It does not render an MP4 yet.** The renderer, media decoding/encoding pipeline, audio mixing, transitions, subtitles, and asset loading will be implemented in subsequent steps. No source media is currently included in this project.

## Dependencies

- CMake 3.20 or newer
- A C++20 compiler
- FFmpeg development libraries: libavformat, libavcodec, libavutil, libavfilter, libswscale, libswresample
- pkg-config

### Ubuntu / Debian

```sh
sudo apt update
sudo apt install cmake ninja-build g++ pkg-config \
  libavformat-dev libavcodec-dev libavutil-dev \
  libavfilter-dev libswscale-dev libswresample-dev
```

### MSYS2 UCRT64

Install the UCRT64 toolchain and packages from the UCRT64 environment:

```sh
pacman -S --needed \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-pkgconf \
  mingw-w64-ucrt-x86_64-ffmpeg
```

## Build

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/evren-video
```

On Windows, run the executable from the UCRT64 shell:

```sh
./build/evren-video.exe
```

## Timeline

The initial six-scene plan is in `project/script.json`. Its durations total exactly 300 seconds. The executable currently validates the matching in-code timeline; JSON parsing is not part of this bootstrap version.

Historical research and alternate-history decisions remain governed by the parent archive. This video project does not modify the archive's canon or historical source documents.

## Planned implementation sequence

1. Verify build and FFmpeg linkage on the target development environment.
2. Add media asset inventory and metadata validation.
3. Implement still-image scene rendering and MP4 muxing.
4. Add narration, music, subtitles, and transitions.
5. Add bounded-memory rendering, progress reporting, cancellation, and safe failure handling.
6. Produce and inspect the five-minute master.

Large media files and generated renders are intentionally excluded from Git.
