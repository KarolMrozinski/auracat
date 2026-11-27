# AuraCat Engine

AuraCat Engine is an open-source, fully procedurally generated 3D photorealistic exploration game set in a dynamic, infinite, atmospheric cyberpunk/post-apocalyptic world.

## Project Structure

```
auracat/
├── docs/                      # Technical architecture & GPU pipeline documentation
├── shaders/                   # Pure HLSL / GLSL Shaders
│   ├── compute/               # Infinite SDF, Dual Contouring, Material Noise
│   ├── physics/               # GPU Fur PBD, XPBD Cloth, Fluid & Wind Vector Field
│   ├── raytracing/            # KHR Ray Tracing, Path Tracing GI, RTR
│   └── atmosphere/            # Volumetric Weather, Day/Night Scattering
├── src/
│   ├── core/                  # Engine Loop, Arena Allocators, Win32/Vulkan Setup
│   ├── math/                  # SIMD Vectorized Math (AVX2/AVX-512)
│   ├── procedural/            # Infinite Chunk Manager, SDF World Math
│   ├── physics/               # Fur Clumping, Wind Solver, XPBD Engine
│   └── game/                  # Procedural Quadruped IK & Camera Dynamics
└── CMakeLists.txt             # Canonical C++23 CMake Configuration
```

## Features

- **100% Procedural Generation & Infinite World:** Zero pre-baked assets. World geometry, urban terrain, and building structures are synthesized endlessly via 3D SDF CSG math, Dual Contouring, and Compute Shaders.
- **Photorealistic Vulkan 1.3 Ray Tracing Engine:** Hardware-accelerated KHR Ray Tracing, Path-Traced GI, Ray-Traced Reflections (RTR) on wet surfaces, and Volumetric Atmosphere.
- **Advanced Dynamic Strand Fur & Wetness Simulation:** GPU-based Position-Based Dynamics (PBD) for hair. Fur realistically reacts to wind, wetness, clumping in puddles, and mud accumulation.
- **Global Wind & Cloth Physics:** Global 3D Wind Vector Field affecting flags, cables, fans, atmospheric fog, and vegetation.
- **Dynamic Weather & Day/Night Cycle:** Full 24-hour sun/moon orbit with atmospheric scattering and seamless transition to rain, storm, and fog.

## Building

This project uses CMake for building. To build the engine:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## License

This project is licensed under the MIT License.