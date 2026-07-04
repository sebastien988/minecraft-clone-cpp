# Voxel Clone

A small Minecraft-inspired voxel game written in C++17 and OpenGL 3.3 core.
Infinite-ish terrain streams in around the player as chunked, meshed,
texture-atlased geometry, with block breaking/placing via a DDA voxel
raycast.

## Features

- Chunked world (16 × 128 × 16 columns) with 2D heightmap terrain generation
  ([FastNoiseLite](https://github.com/Auburn/FastNoiseLite) OpenSimplex2 + fBm).
- Per-chunk greedy-free meshing with face culling against neighbor solidity,
  including correct lookups across chunk borders.
- Chunk streaming: load within render distance, unload far chunks, bounded
  dirty-mesh rebuilds per frame.
- First-person camera + WASD/gravity/jump player movement with simple
  AABB-vs-voxel collision.
- Left-click breaks blocks, right-click places the selected block, via an
  Amanatides & Woo DDA raycast.
- Procedurally generated 4×4 texture atlas (`tools/gen_atlas.py`) — no binary
  art assets required.

## Dependencies

All C++ dependencies are fetched automatically by CMake — you do not need to
install GLFW, GLM, or GLAD system-wide. You do need a C/C++ toolchain, CMake,
and OpenGL development headers/drivers for your platform.

### Linux (Debian/Ubuntu)

```bash
sudo apt update
sudo apt install -y build-essential cmake git xorg-dev libgl1-mesa-dev
cmake -S . -B build
cmake --build build -j
```

### Windows (Visual Studio / MSVC)

Install Visual Studio 2019+ with the "Desktop development with C++" workload
and CMake (bundled with VS, or install separately). Then, from a "Developer
Command Prompt":

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release -j
```

The resulting `voxel_clone.exe` will be under `build/Release/` (or
`build/Debug/`), alongside copied `shaders/` and `assets/` folders.

### macOS

Install Xcode command line tools (`xcode-select --install`) and CMake
(`brew install cmake`), then:

```bash
cmake -S . -B build
cmake --build build -j
```

### Running

Run the binary from wherever it ends up (`build/voxel_clone`,
`build/Release/voxel_clone.exe`, etc.) — CMake's post-build step copies
`shaders/` and `assets/` next to the executable so the relative paths used
in code (`shaders/block.vert`, `assets/atlas.png`) resolve correctly.

## Controls

| Input          | Action                          |
|----------------|----------------------------------|
| `W A S D`      | Move                             |
| Mouse          | Look around                      |
| `Space`        | Jump                             |
| `Left Shift`   | Sneak / move slower              |
| Left Click     | Break the targeted block         |
| Right Click    | Place the selected block         |
| `1`–`7`        | Select block type for placing    |
| `Esc`          | Toggle mouse cursor grab          |

## Architecture

### Chunking

The world is a `std::unordered_map<ChunkKey, std::unique_ptr<Chunk>>`
(`World.hpp`), where `ChunkKey` is an `int64_t` packing chunk coordinates
`(cx, cz)` into a single 64-bit integer (`Common.hpp: packChunkKey`). Each
`Chunk` is a full-height column, `16 (X) × 128 (Y) × 16 (Z)` blocks, stored
as a flat `std::vector<uint8_t>` of `BlockId`s. `World::worldToChunk` /
`worldToLocal` convert between world-space and chunk-local coordinates.

### Meshing

`ChunkMesh` (one VAO/VBO/EBO per chunk) rebuilds its geometry from a
`Chunk`'s block array. For each solid block, each of its 6 faces is only
emitted if the neighboring block is air or transparent (`ChunkMesh.cpp`).
Neighbor lookups that fall outside the current chunk's local bounds are
routed through `World::getBlock`, so faces on chunk borders are culled
correctly against the actual adjacent chunk instead of assuming air. Each
chunk carries a `dirty` flag (`Chunk::markDirty`); `Chunk::setBlock` also
notifies neighboring chunks via a callback into `World::markChunkDirty` when
the edit is on a border, since it can reveal/hide faces across the seam.
`World::update` rebuilds up to `MAX_CHUNK_REBUILDS_PER_FRAME` dirty meshes
per call to avoid frame stalls. The vertex format is 9 floats:
`px, py, pz, nx, ny, nz, u, v, tileIndex`.

### Terrain generation

`TerrainGenerator` samples 2D OpenSimplex2 fractal noise
(`FastNoiseLite::NoiseType_OpenSimplex2`, `FractalType_FBm`) per world-space
`(x, z)` column to get a height around `BASE_TERRAIN_HEIGHT` (64). Each
column is filled bottom-up: stone below `height - 4`, dirt/sand for the next
layers (sand instead of dirt/grass near `SEA_LEVEL`, 62), and air above the
surface.

### Rendering

`App` owns the GLFW `Window`, the `block.vert`/`block.frag` `Shader`, the
`TextureAtlas`, `World`, `Player`, and `Camera`. Each frame: poll input,
step player physics, stream/rebuild world chunks, then iterate all loaded
chunks, skip any whose chunk-grid distance from the player exceeds the
render distance, and draw the rest via their `ChunkMesh`.

## Known limitations / TODO

- **Greedy meshing** — faces are currently emitted per-block-face rather
  than merged into larger quads, so triangle counts are higher than needed.
- **Caves** — terrain is a pure 2D heightmap; no 3D noise carving for caves
  or overhangs.
- **Lighting** — shading is a single hardcoded directional light in the
  fragment shader; no per-vertex ambient occlusion or flood-fill block
  light propagation.
- **Collision** — per-axis AABB resolution is simple and can behave oddly
  in corner cases; a proper swept-AABB solver would be more robust.
- **Save/load** — the world is regenerated from the noise seed every run;
  there's no region-file or binary chunk serialization.
- **Multiplayer** — single-player only; no networking layer (would need
  something like ENet or Asio plus client/server state sync).

## Third-party sources

- GLFW: https://github.com/glfw/glfw
- GLM: https://github.com/g-truc/glm
- glad (Dav1dde): https://github.com/Dav1dde/glad
- stb_image: https://github.com/nothings/stb
- FastNoiseLite: https://github.com/Auburn/FastNoiseLite
