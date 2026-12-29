# Evren Arsivi Video Engine

C++20 video-production tool for Evren Arsivi documentary projects. The application orchestrates the FFmpeg command-line program using a platform-specific process launcher; FFmpeg is not linked into the executable as a library in this MVP.

## Current project

- Film: Sah Cem Sultan
- Style: historical documentary
- Target runtime: 5 minutes
- Master target: 1920x1080, 30 FPS, H.264 video, AAC audio (audio pipeline is not implemented yet)

## MVP 0.2: still-image rendering

The executable can create a silent MP4 from one still image. It preserves the image aspect ratio, fits it inside a 1920x1080 frame, pads unused space, and encodes H.264/yuv420p.

The renderer uses one encoder thread and one filter thread to limit resource usage. Duration is limited to 1..300 seconds. It refuses to overwrite an existing output file. Process arguments are passed without shell interpolation.

This MVP does not yet render the full six-scene film. Audio, narration, subtitles, transitions, motion effects, JSON timeline loading, and final film assembly remain future work.

## Dependencies

- CMake 3.20 or newer
- A C++20 compiler
- FFmpeg executable with the `libx264` encoder available

### Ubuntu / Debian

```sh
sudo apt update
sudo apt install cmake ninja-build g++ ffmpeg
```

### MSYS2 UCRT64

Run from the UCRT64 environment:

```sh
pacman -S --needed \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-ffmpeg
```

## Build

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/evren-video
```

On Windows:

```sh
./build/evren-video.exe
```

## Tests

Build and run the timeline validation tests with CTest:

\`\`\`sh
ctest --test-dir build --output-on-failure
\`\`\`

The tests cover the six-scene/300-second baseline, empty timelines, invalid scene duration, and total-runtime mismatch.

## Render a test clip

```sh
./build/evren-video render-still assets/images/test-image.jpg output/test.mp4 5
```

If FFmpeg is not available through `PATH`, pass its executable path as the final argument:

```sh
./build/evren-video render-still input.jpg output/test.mp4 5 /path/to/ffmpeg
```

Windows example:

```powershell
.\build\evren-video.exe render-still .\assets\images\test.jpg .\output\test.mp4 5 C:\msys64\ucrt64\bin\ffmpeg.exe
```

## Timeline and archive integrity

The initial six-scene plan is in `project/script.json`; its durations total exactly 300 seconds. The executable validates the matching in-code timeline.

Historical research and alternate-history decisions remain governed by the parent archive. This video project does not modify the archive's canon or historical source documents. The first meeting date with the Time Knight remains unresolved and must not be narrated as a settled historical fact.

## Planned implementation sequence

1. Verify the build and still-image render on the target development environment.
2. Add media asset inventory and metadata validation.
3. Implement six-scene timeline rendering and transitions.
4. Add narration, music, and subtitles.
5. Add bounded-memory rendering, progress reporting, cancellation, and safe failure handling.
6. Produce and inspect the five-minute master.

Large media files and generated renders are intentionally excluded from Git.
