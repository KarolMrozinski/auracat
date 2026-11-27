# AuraCat Engine Development Roadmap

This document outlines the development plan for the AuraCat Engine, a next-generation graphics engine built on Vulkan 1.4 with advanced features.

## Phase 1: Core Engine Update (Vulkan 1.4 Native, Bindless & Mesh Shaders)
- [x] Upgrade API to Vulkan 1.4
- [x] Enable Dynamic Rendering (`VK_KHR_dynamic_rendering`)
- [x] Implement Bindless Architecture (`VK_EXT_descriptor_indexing`)
- [x] Integrate Mesh Shaders (`VK_EXT_mesh_shader`)
- [ ] Verify clean build with no MSVC warnings or Vulkan validation errors

## Phase 2: Path Tracing Pipelines & ReSTIR GI Infrastructure
- [ ] Acceleration Structures (TLAS/BLAS)
- [ ] Monte Carlo Path Tracing with NEE
- [ ] ReSTIR GI Implementation
- [ ] Temporal & Spatial Denoising
- [ ] Verify clean build

## Phase 3: Advanced Fur (Strand Curves, PBD & Marschner Shading)
- [ ] Curve Primitives in BLAS (`VK_GEOMETRY_TYPE_CURVES_KHR`)
- [ ] Marschner / Kajiya-Kay PBR Lighting Model
- [ ] Physics-based Fur Simulation on Compute Shaders (PBD)
- [ ] Verify clean build

## Phase 4: Water (FFT + SWE) and Global Weather Controller
- [ ] Water Simulation (FFT + Shallow Water Equations)
- [ ] Water Optics in RT
- [ ] Global Weather Controller Implementation
- [ ] Verify clean build

## Phase 5: Emissive Mesh Lights & High-Voltage Physics Integration
- [ ] Emissive Mesh Lights System
- [ ] Lightning Interactions with Wet Surfaces and Fur
- [ ] Final System & VRAM Audit
- [ ] Verify clean build

## Development Notes
All code must compile cleanly without MSVC warnings (`/W4`) or Vulkan Validation Layer errors.