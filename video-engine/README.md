# Evren Arsivi Video Engine

C++20 video-production tool for Evren Arsivi documentary projects. The application orchestrates the FFmpeg command-line program using a platform-specific process launcher; FFmpeg is not linked into the executable as a library.

## Current project

- Film: Sah Cem Sultan
- Style: historical documentary
- Target runtime: 5 minutes
- Master target: 1920x1080, 30 FPS, H.264 video, AAC audio (audio pipeline is not implemented yet)

## MVP 0.3: six-scene silent assembly

The engine can now assemble the six-scene Cem Sultan timeline into one silent H.264 MP4. It requires one image for each scene, in timeline order, and uses the durations defined by the C++ timeline (40, 45, 50, 50, 65, and 50 seconds; 300 seconds total).

Each still is scaled proportionally into a 1920x1080 frame and padded without stretching. Scene boundaries are hard cuts in this version. Narration, music, subtitles, animated camera moves, and transitions are not implemented yet.

The renderer uses one encoder thread and one filter thread to limit resource use. It refuses to overwrite an existing output file. Process arguments are passed without shell interpolation. Media files and generated MP4s are excluded from Git.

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

```powershell
.\build\evren-video.exe
```

## Tests

```sh
ctest --test-dir build --output-on-failure
```

The tests cover the six-scene/300-second baseline, empty timelines, invalid scene duration, and total-runtime mismatch.

## Render a test clip

```sh
./build/evren-video render-still assets/images/test-image.jpg output/test.mp4 5
```

## Render the five-minute silent timeline

Supply six image paths in this exact order: opening, education, succession, exile, turning-point, new-history.

```sh
./build/evren-video render-timeline output/cem-sultan-silent.mp4 \
  assets/images/01-opening.jpg \
  assets/images/02-education.jpg \
  assets/images/03-succession.jpg \
  assets/images/04-exile.jpg \
  assets/images/05-turning-point.jpg \
  assets/images/06-new-history.jpg
```

If FFmpeg is not available through `PATH`, append its executable path as the final argument.

## Historical integrity

Historical research and alternate-history decisions remain governed by the parent archive. This video project does not modify the archive's canon or historical source documents. The first meeting date with the Time Knight remains unresolved and must not be narrated as a settled historical fact. The Time Knight and parallel-world material must be visibly identified as fiction.

## Not yet implemented

- JSON manifest parsing
- Audio, narration, and music mixing
- Subtitles and title cards
- Animated camera movement and scene transitions
- Progress reporting and cancellation
- Final five-minute master with approved visual assets
