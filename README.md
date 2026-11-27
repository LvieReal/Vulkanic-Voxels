# Vulkanic Voxels

A Vulkan compute-shader voxel terrain experiment. The renderer marches one ray
per pixel through an infinite X/Z grid of generated chunks and presents the
result with GLFW.

Terrain chunks are `32 × 128 × 32` voxels by default. They use deterministic
3D density terrain, material-aware colors and textures, GPU atlas storage,
height-guided ray traversal, chunk streaming and distance fog.

## Lighting

The default lighting path is a per-voxel skylight flood fill. Each chunk seeds
open vertical sky cells at level 15, then propagates light through neighboring
air cells with one level of falloff. The packed 4-bit light map is uploaded with
the chunk and shades every visible near-field surface without per-pixel shadow
rays.

Exact ray-traced sun shadows are available only as an opt-in with
`--ray-traced-shadows` or `VV_RAY_TRACED_SHADOWS=1`. They are disabled by
default to keep the standard renderer on the cheaper light-map path.

## Controls

| Input | Action |
| --- | --- |
| `W` `A` `S` `D` | Move |
| `Space` / `Ctrl` | Fly up / down |
| `Shift` | Sprint |
| Mouse | Look |
| `Esc` | Release or restore the cursor |

Movement bindings use physical key positions, so the movement layout stays
consistent across common keyboard layouts.

## Build requirements

- CMake 3.26 or newer
- C++23 compiler
- Vulkan SDK headers and loader
- `glslangValidator`

GLFW and glm are vendored in `third_party/`. Linux builds also need the desired
window-backend development packages; the null GLFW backend is sufficient for
the test suite.

### Linux

```sh
sudo apt install build-essential cmake libvulkan-dev glslang-tools
sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev \
    libxi-dev libxkbcommon-dev libwayland-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build
./build/release/bin/game
```

### Windows (MSYS2 / MinGW-w64)

```sh
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake \
    mingw-w64-ucrt-x86_64-vulkan-headers \
    mingw-w64-ucrt-x86_64-vulkan-loader mingw-w64-ucrt-x86_64-glslang
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/release/bin/game.exe
```

### macOS

Install a Vulkan implementation such as [MoltenVK], then configure and build
with CMake as above.

## Runtime options

`game --help` prints the complete list.

| Option | Effect |
| --- | --- |
| `--ray-traced-shadows` | Enable exact sun-shadow rays; off by default. |
| `--far-lod` | Enable the coarse far-terrain LOD field. |
| `--validation` | Enable the Khronos validation layer. |
| `--perf` | Log slow frames. |
| `--present <mode>` | `immediate`, `mailbox`, or `fifo`. |
| `--platform <name>` | `auto`, `x11`, `wayland`, `null`, `cocoa`, or `win32`. |
| `--debug-term` | Color pixels by their ray termination cause. |
| `--debug-hole <x,z>` | Enable far-LOD diagnostics for a chunk. |

Boolean settings have matching `--no-` forms. The relevant `VV_*` environment
variables are fallbacks for scripts; a command-line switch takes precedence.

[MoltenVK]: https://github.com/KhronosGroup/MoltenVK
