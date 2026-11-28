# AuraCat Engine - Roadmap

## KROK 1: Porządkowanie repozytorium i usunięcie duplikatów

- [x] Usuń przestarzały katalog `auracat/auracat/src/`
- [x] Przenieś wszystkie moduły produkcyjne do głównego katalogu `src/`:
  - `src/core/` (Win32, Vulkan 1.4 Instance, Dynamic Rendering, Window Loop)
  - `src/graphics/` (Bindless, Path Tracing, ReSTIR GI, RayTracing Pipeline, Acceleration Structures, Emissive Lights)
  - `src/physics/` (Fur Simulation, Water FFT/SWE, Weather Controller, Lightning Physics)
  - `src/procedural/` (SDF Generator, Dual Contouring, Infinite Chunk Manager)
  - `src/game/` (Procedural Quadruped IK, Camera Controller)
- [x] Zaktualizuj główny `CMakeLists.txt`, linkując wyłącznie z plikami w `src/` oraz bibliotekami systemu Windows

## KROK 2: Generowanie shaderów atmosfery i proceduralnej architektury (*STRAY* Cyberpunk)

- [ ] Wygeneruj `shaders/compute/procedural_architecture_sdf.glsl` / `.hlsl`
  - Funkcje SDF CSG dla budynków miejskich, uliczek, rur, gzymsów, wentylatorów i krawężników
  - Połączone algorytmy szumu proceduralnego (FBM 3D / Voronoi) do generowania mikro-detali
- [ ] Wygeneruj `shaders/compute/procedural_pbr_materials.glsl` / `.hlsl`
  - Proceduralna syntezę map PBR w locie (Albedo, Normal, Roughness, Height)
  - Dynamiczne obniżanie szorstkości i przyciemnianie Albedo
- [ ] Wygeneruj `shaders/raytracing/cyberpunk_atmosphere.rgen` / `.rchit` / `.rmiss`
  - Śledzenie promieni dla wolumetrycznej mgły rozpraszającej światło neonowe (Mie & Rayleigh Scattering)
  - Odbicia Ray-Traced Reflections (RTR) na mokrej powierzchni z uwzględnieniem świateł emisyjnych

## KROK 3: Native Win32 entry point (`src/main.cpp` & `src/core/Application.cpp`)

- [ ] Zbuduj punkt wejścia Win32 (`wWinMain` / `WinMain`) bez użycia ciężkich zewnętrznych zależności
- [ ] Zaimplementuj pełną pętlę wiadomości (`PeekMessageW`, `TranslateMessage`, `DispatchMessageW`)
- [ ] Obsługa dynamicznej rozdzielczości i DPI-Awareness
- [ ] Tryb Borderless Fullscreen
- [ ] Bezszwową inicjalizację `VulkanDevice` (Vulkan 1.4 Native z `VK_KHR_dynamic_rendering` i Bindless)
- [ ] Automatyczny start generowania świata po uruchomieniu pliku `.exe`