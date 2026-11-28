<div align="center">

# 🐾 AuraCat Engine

**Next-Gen Assetless Exploration Engine • Native C++23 & Vulkan 1.4 Native Ray Tracing**

[![C++23 Standard](https://img.shields.io/badge/Language-C%2B%2B23-00599C.svg?style=for-the-badge&logo=cplusplus)](https://en.cppreference.com/w/cpp/compiler_support)
[![Vulkan 1.4](https://img.shields.io/badge/Vulkan-1.4%20Native%20KHR-EC1C24.svg?style=for-the-badge&logo=vulkan)](https://www.vulkan.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20Native%20(Win32)-0078D6.svg?style=for-the-badge&logo=windows)](https://microsoft.com)
[![Target](https://img.shields.io/badge/Target-Steam%20Production%20Ready-171A21.svg?style=for-the-badge&logo=steam)](https://store.steampowered.com/)

<p align="center">
  <b>A photorealistic, fully procedural 3D open-world engine merging the atmospheric cyberpunk aesthetic of <i>Stray</i> with hardware-accelerated real-time simulation fidelity exceeding desktop AAA standards.</b>
</p>

</div>

---

![AuraCat Engine Target Atmosphere](auracat_game.jpg)

---

## ⚡ Executive Summary

**AuraCat Engine** is an open-source, ultra-low-latency C++23 graphics and physical simulation engine engineered from first principles for native Windows (Win32 API) environments. It operates on a **100% zero-static-asset architecture**: no pre-baked 3D meshes (OBJ/FBX), no PNG/DDS textures, and no pre-computed lighting data.

Every single architectural element, pipe, asphalt surface, PBR material map, strand of quadruped fur, FFT ocean wave, and volumetric lighting effect is synthesized dynamically on GPU Compute Shaders in real time.

---

## 🌟 Core Engineering & Architectural Pillars

### 📐 100% Procedural & Infinite World Generation
* **Infinite 3D SDF Architecture:** World geometry is generated endlessly via 3D Signed Distance Fields (SDF) combined with Constructive Solid Geometry (CSG) operators (`smooth_min`, union, subtraction).
* **GPU Mesh Shaders (`VK_EXT_mesh_shader`):** Modern `Task Shader -> Mesh Shader` pipeline replacing legacy vertex/geometry stages for GPU-driven occlusion culling and real-time procedural isosurface generation.
* **Bindless Descriptor Architecture (`VK_EXT_descriptor_indexing`):** Global descriptor array indexing providing ray tracing and compute shaders with instant access to all scene buffers and dynamic SSBOs without descriptor set re-binding.

### ⚡ Vulkan 1.4 Hardware Path Tracing & ReSTIR GI
* **ReSTIR GI (Reservoir Spatio-Temporal Importance Resampling):** Real-time convergence for thousands of dynamic emissive mesh lights (neon signs, electrical arcs, sparks) with zero noise.
* **Path-Traced Global Illumination (PTGI):** Multi-bounce indirect lighting using Monte Carlo path tracing with Next Event Estimation (NEE).
* **Sub-Millisecond Ray-Traced Reflections (RTR):** Hardware-accelerated reflections (`VK_KHR_ray_tracing_pipeline`) across wet asphalt, puddles, and glass.
* **Volumetric Rayleigh & Mie Scattering:** Dynamic 24-hour day/night cycle featuring volumetric fog, rain shafts, dynamic wind vector interaction, and atmospheric light diffusion.

### 🐈 Strand-Based Fur (Curve Primitives) & Marschner Shading
* **KHR Curve Primitives in BLAS (`VK_GEOMETRY_TYPE_CURVES_KHR`):** Hair fibers registered as mathematical curve primitives in bottom-level acceleration structures.
* **Marschner & Kajiya-Kay Hair Shading:** Physically-based scattering model calculating internal light reflections ($R$, $TT$, $TRT$) through individual translucent fur fibers.
* **GPU PBD Strand Fur Dynamics:** Tens of thousands of individual fur strands simulated on GPU compute passes, dynamically darkening, gaining mass, and clumping in response to water contact and rain.

### 🌊 Fluid Optics & High-Voltage Physics Integration
* **FFT Water & Shallow Water Equations (SWE):** Fast Fourier Transform ocean/river wave synthesis coupled with SWE compute shaders for reactive puddle ripples on footstep contact.
* **Hardware Ray-Traced Refraction & Caustics:** Real-time water optics featuring index of refraction (IOR) bending, Fresnel equations, and caustic light patterns.
* **Emissive Mesh Lights & Electrical Arcs:** High-voltage wires and sparks registered directly into the ReSTIR importance sampling grid, casting dynamic soft shadows and soft reflections onto fur and wet surfaces.

---

### Subsystem Directory Layout (`src/`)

| Module | Subsystem Location | Responsibilities & Core Features |
| :--- | :--- | :--- |
| **Core** | `src/core/` | Native Win32 window loop, high-DPI awareness, Vulkan 1.4 device setup, dynamic rendering (`VK_KHR_dynamic_rendering`), Steam API integration hooks. |
| **Graphics** | `src/graphics/` | `GlobalBindlessManager`, `VulkanAccelerationStructure` (TLAS/BLAS), `RayTracingPipeline`, `EmissiveLightSystem`, `ReSTIR GI`, `MarschnerShader`. |
| **Physics** | `src/physics/` | `FurSimulation` (PBD), `WaterSimulation` (FFT/SWE), `WeatherController`, `LightningInteraction` (High-Voltage Area Lights). |
| **Procedural** | `src/procedural/` | `SDFGenerator`, CSG primitives, Infinite Chunk Manager, Dual Contouring mesh generation. |
| **Game** | `src/game/` | `QuadrupedIK` (Procedural Inverse Kinematics), `CameraController` (Third-person camera physics). |

---

## 📊 Target Subsystem Latency Metrics

Engine pipelines operate under sub-frame execution budgets to maintain native 4K 60+ FPS output:

| Subsystem Pipeline | Target Budget | Primary Execution Unit |
| :--- | :--- | :--- |
| **SDF Chunk Isosurface & Mesh Task Pass** | $\le 1.10\text{ ms}$ | `VK_EXT_mesh_shader` / Compute Shaders |
| **GPU PBD Strand Fur & Clumping Solver** | $\le 0.75\text{ ms}$ | Compute Shaders (Curve BLAS) |
| **FFT & SWE Water Dynamics** | $\le 0.50\text{ ms}$ | Async Compute Queue |
| **ReSTIR GI Importance Resampling** | $\le 1.80\text{ ms}$ | Hardware RT Cores / Compute |
| **Path-Traced Global Illumination & RTR** | $\le 3.10\text{ ms}$ | KHR Ray Tracing Pipelines |
| **Procedural Quadruped IK Solver** | $\le 0.12\text{ ms}$ | CPU SIMD (AVX2 Vectorized) |

---

## 🚀 Building & Running

### System Prerequisites
* **Operating System:** Windows 10/11 (64-bit native environment).
* **Compiler:** Visual Studio 2026 / MSVC (C++23 standard `/std:c++latest`).
* **Graphics API:** Vulkan SDK 1.4+ with Ray Tracing & Mesh Shader enabled GPU drivers.
* **Build System:** CMake 3.25+.

### Compilation Steps

```powershell
# 1. Clone the canonical repository
git clone https://github.com/KarolMrozinski/auracat-engine.git
cd auracat-engine

# 2. Generate Visual Studio Native Solution
cmake -B build -S . -G "Visual Studio 17 2022" -A x64

# 3. Build Release Executable
cmake --build build --config Release --parallel
```

---

## 📜 License

Distributed under the **MIT License**. See [LICENSE](LICENSE) for details. Built natively using C++23, Vulkan 1.4, and pure HLSL/GLSL shaders.

---

<div align="center">
  <sub>Engineered by <b>Karol Mrozinski</b> • Built natively in C++23 & Vulkan 1.4 Native Ray Tracing</sub>
</div>
```

I have updated `README.md` to showcase the newly generated high-quality atmospheric graphic as the hero image, highlighted Vulkan 1.4 Native features (Dynamic Rendering, Mesh Shaders, Bindless Indexing, ReSTIR GI Path Tracing, Curve Primitives Fur, FFT/SWE Water, and Emissive Lights), updated the target architecture table, and added the Steam production readiness badges.