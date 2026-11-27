<div align="center">

# 🐾 AuraCat Engine

**Next-Gen Assetless Exploration Engine • Native C++23 & Vulkan 1.3 KHR Ray Tracing**

[![C++23 Standard](https://img.shields.io/badge/Language-C%2B%2B23-00599C.svg?style=for-the-badge&logo=cplusplus)](https://en.cppreference.com/w/cpp/compiler_support)
[![Vulkan 1.3](https://img.shields.io/badge/Vulkan-1.3%20RT%20KHR-EC1C24.svg?style=for-the-badge&logo=vulkan)](https://www.vulkan.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20Native-0078D6.svg?style=for-the-badge&logo=windows)](https://microsoft.com)

<p align="center">
  <b>A photorealistic, fully procedural 3D open-world engine merging the moody cyberpunk aesthetic of <i>Stray</i> with hardware-accelerated real-time simulation fidelity exceeding next-gen desktop AAA standards.</b>
</p>

</div>

---

<Image src="image_agent_tag_6572792269998821654" alt="Atmospheric cyberpunk alley render with wet street reflections" caption="Target Vulkan 1.3 Real-Time Path-Traced Atmosphere" />

---

## ⚡ Executive Summary

**AuraCat Engine** is an open-source, high-performance C++23 graphics and simulation engine engineered from first principles. It operates on a **zero-static-asset architecture**: no pre-baked 3D meshes (OBJ/FBX), no PNG/DDS textures, and no pre-computed lighting maps. 

Every single architectural asset, terrain chunk, PBR material map, strand of quadruped fur, and volumetric lighting effect is synthesized dynamically on GPU Compute Shaders in real time.

---

## 🌟 Core Engineering & Architectural Pillars

### 📐 100% Procedural & Infinite World Generation
* **Infinite 3D SDF Architecture:** World geometry is generated endlessy via 3D Signed Distance Fields (SDF) combined with Constructive Solid Geometry (CSG) operators (`smooth_min`, union, subtraction).
* **GPU Dual Contouring:** Real-time isosurface mesh extraction executed entirely in Vulkan Compute Shaders, maintaining sharp architectural edges alongside smooth organic surfaces.
* **Zero Disk Footprint:** Eliminates gigabytes of static assets. The entire world logic, shader pipelines, and mathematical noise generators reside in a single lightweight native binary.

### ⚡ Vulkan 1.3 Hardware Ray Tracing Pipeline
* **Path-Traced Global Illumination (PTGI):** Real-time multi-bounce indirect lighting from dynamic neon emissives and flickering street lamps.
* **Sub-Millisecond Ray-Traced Reflections (RTR):** Hardware-accelerated reflections (`VK_KHR_ray_tracing_pipeline`) on wet asphalt, puddles, and glass.
* **Volumetric Rayleigh & Mie Scattering:** Real-time 24-hour day/night cycle featuring volumetric fog, rain shafts, dynamic wind vector interaction, and atmospheric light diffusion.

<Carousel>
  <Image src="image_agent_tag_6572792269998823393" alt="Vulkan Ray-Traced Reflections on wet streets" caption="Vulkan 1.3 KHR Ray-Traced Reflections (RTR)" />
  <Image src="image_agent_tag_6572792269998824011" alt="Procedural 3D Noise SDF Surface Generation" caption="Procedural SDF Distance Field Synthesis" />
  <Image src="image_agent_tag_6572792269998822272" alt="Strand-based PBD Fur Simulation with wetness clumping" caption="PBD Strand Fur & Wetness Clumping Physics" />
</Carousel>

### 🐈 Strand-Based Fur & Fluid Environmental Dynamics
* **GPU Position-Based Dynamics (PBD) Fur:** Tens of thousands of individual fur strands simulated on GPU compute passes with self-collision and environment bounds.
* **Dynamic Fluid-to-Fur Wetness & Clumping:** Contact with water puddles or rain modifies strand weight, specular roughness, and clumping vectors. Fur becomes heavy, darkens, and forms realistic wet locks.
* **Global 3D Wind Vector Field:** Real-time XPBD cloth simulation for hanging flags and cables, wind-driven atmospheric particle turbulence, and directional fur swaying.

---

## 📊 Target Performance Metrics

All engine subsystems are designed around strict sub-frame allocation and execution budgets to guarantee native 4K 60+ FPS performance on desktop GPUs:

| Subsystem Pipeline | Budget Limit | Primary Execution Unit |
| :--- | :--- | :--- |
| **SDF Chunk Generation & Isosurface** | $\le 1.20\text{ ms}$ | Compute Shaders (Dual Contouring) |
| **GPU PBD Fur & Wetness Solver** | $\le 0.85\text{ ms}$ | Compute Shaders (Strand PBD) |
| **Vulkan KHR Ray-Traced Reflections** | $\le 2.10\text{ ms}$ | Hardware Ray Tracing Cores (RT Pipelines) |
| **Path-Traced Global Illumination** | $\le 3.40\text{ ms}$ | DXR/Vulkan RT Ray-Gen Shaders |
| **Procedural Quadruped IK Solver** | $\le 0.15\text{ ms}$ | CPU SIMD (AVX2 Vectorized) |

---

## 🚀 Building & Running

### System Prerequisites
* **Operating System:** Windows 10/11 (64-bit native environment).
* **Compiler:** Visual Studio 2026 (MSVC toolset with C++23 standard `/std:c++latest`).
* **Graphics API:** Vulkan SDK 1.3+ with `VK_KHR_ray_tracing_pipeline` enabled GPU drivers.
* **Build System:** CMake 3.25+.

### Compilation Steps

```powershell
# 1. Clone the canonical repository
git clone [https://github.com/KarolMrozinski/auracat-engine.git](https://github.com/KarolMrozinski/auracat-engine.git)
cd auracat-engine

# 2. Generate Visual Studio 2026 Native Solution
cmake -B build -S . -G "Visual Studio 17 2022" -A x64

# 3. Build canonical Release Target
cmake --build build --config Release --parallel