# Revisited source code for _Introduction to 3D Game Programming with DirectX 12_

## Introduction

This is an effort at revisiting the source code for [Frank D. Luna's](https://www.d3dcoder.net/default.htm) second edition of [*Introduction to 3D Game Programming with DirectX 12*](https://www.d3dcoder.net/d3d12_v2.htm). Luna's books on DX12 (and its predecessors) are considered the _de facto_ standard reference for learning DX12, and the primary intent here is not so much a revision per se, but to simplify and make the codebase easier to study by adapting the codebase to modern C++ standards and best practices. DirectX 12 is already a very difficult API to work with, and any way we can make it easier to understand is a good thing.

It should be noted that you _must_ own the book to understand the samples -- the samples are complex (because DX12 itself is complex) and this is not a "tutorialised" version of the book's source code. Having a baseline level of understanding of modern C++ (C++20 and onwards) is also helpful, since C++20 modules are used to eliminate the antiquated C header/source file distinction and improve code locality. This implies that if you're looking for C or "C-like C++" code for working with DX12, then this repo and book are not for you.

I originally began this effort with the first edition of the book, but moved on to the second edition after I discovered its existence.

## Building and running

Before cloning this repo, please note that I have used symlinks to add shared resources (common textures, shaders, etc) to each project without duplicating them or having to mess with each sample's projects directory settings. This means git must be enabled with symlink mode: `git config --global core.symlinks true`. You will likely need to enable Windows Developer Mode (`Settings > System > Advanced > Developer Mode`) to allow git to create symlinks without requiring elevation.

Building requires Microsoft Visual Studio 2026 with the _Desktop development with C++_ and _Game development with C++_ workloads installed. You will also need the preview MSVC tools, which are installed via the _MSVC Build Tools for x64/x86 (Preview)_ component in Visual Studio installer. I prefer to use the preview tools to catch compiler bugs early, but they're not strictly necessary and you can disable them in each project's settings if you don't want to install them. The projects depend on the DirectX 12 Agility nuget package, which must be restored for the build to succeed. You can either restore the package manually in your environment or run `.\Restore-NuGetPackages.ps1` from the `src` directory. To test a clean restore, run `.\Restore-NuGetPackages.ps1 -Clean`; the script finds MSBuild through the current environment or Visual Studio's `vswhere.exe`.

Once you've satisfied the requirements, you can open and build all the samples at once by opening the `dx12-2nd-revisited.slnx` solution file. The very first build after cloning will likely fail due to missing vcpkg dependencies -- simply run the build again and it should succeed. This is a vcpkg quirk and not something I have control over. **I strongly recommend** using the `Show All Files` setting in Solution Explorer when using `dx12-2nd-revisited.slnx` to explore the samples. This will show you the actual layout of the project files on the disk instead of the default "filtered" view (I don't use Visual Studio filters, as I find them obnoxious to work with).

You obviously must have a GPU with DirectX 12 support to actually run the samples. Most modern GPUs shouldn't have any issues running them, but some integrated GPUs may not support all DX12 features.

x86 is largely dead and irrelevant for Windows games and apps in general. I've thus removed all Win32/x86 build configs and only x64 builds are now supported. 32-bit era macros which have no effect for x64 builds (e.g. `CALLBACK`, `WINAPI`) have been left as-is, but I may eventually opt to remove these too.

## Considerations

DX12 is not an API for graphics programming novices or the faint-of-heart. It's low-level, complex, and introduces many pitfalls that would otherwise be abstracted away in its predecessor APIs. If you're a novice at graphics programming, you'll likely be better off [learning DX11 first](https://github.com/yottaawesome/intro-to-dx11-revisited), as it's much nicer to work with and will still teach you the fundamentals of working with graphics APIs. Any concerns you might have that DX11 is out-of-date or "deprecated" should not give you pause: DX11 is still a core component of Windows and Microsoft is not removing it anytime soon, even if it's no longer getting new features. Understand that many new games are still being developed with DX11 as their preferred graphics API, because it still gets the job done.

## Status

All projects have been successfully updated and are functional. There are likely some small style changes I've missed here and there, and I'll clean those up as I further review the code and explore the samples.

* [Common](./src/Shared)
* [01 - Vector Algebra: XMVECTOR](./src/01/XMVECTOR)
* [02 - Matrix Algebra: XMMATRIX](./src/02/XMMATRIX)
* [04 - Direct3D Initialization: InitDirect3D](./src/04/InitDirect3D)
* [06 - Drawing in Direct3D I: Box](./src/06/Box)
* [06 - Drawing in Direct3D I: BoxGrid](./src/06/BoxGrid)
* [07 - Drawing in Direct3D II: Shapes](./src/07/Shapes)
* [07 - Drawing in Direct3D II: Waves](./src/07/Waves)
* [08 - Lighting: LitShapes](./src/08/LitShapes)
* [08 - Lighting: LitWaves](./src/08/LitWaves)
* [09 - Texturing: Crate](./src/09/Crate)
* [09 - Texturing: TexturedShapes](./src/09/TexturedShapes)
* [09 - Texturing: TexWaves](./src/09/TexWaves)
* [10 - Blending: BlendDemo](./src/10/BlendDemo)
* [11 - Stenciling: Stenciling](./src/11/Stenciling)
* [12 - The Geometry Shader: BillboardGS](./src/12/BillboardGS)
* [13 - The Compute Shader: Blur](./src/13/Blur)
* [13 - The Compute Shader: VecAddCS](./src/13/VecAddCS)
* [13 - The Compute Shader: WavesCS](./src/13/WavesCS)
* [14 - The Tesselation Stages: BasicTesselation](./src/14/BasicTesselation)
* [14 - The Tesselation Stages: BezierPatch](./src/14/BezierPatch)
* [16 - Instancing and Frustum Culling: InstancingAndCulling](./src/16/InstancingAndCulling)
* [17 - Picking: Picking](./src/17/Picking)
* [18 - Cube Mapping: CubeAndNormalMaps](./src/18/CubeAndNormalMaps)
* [18 - Cube Mapping: DynamicCubeMap](./src/18/DynamicCubeMap)
* [19 - NormalMapping: DisplacementMapping](./src/19/DisplacementMapping)
* [20 - Shadow Mapping: Shadows](./src/20/Shadows)
* [21 - Ambient Occlusion: Ssao](./src/21/Ssao)
* [22 - Quaternions: QuatApp](./src/22/QuatApp)
* [23 - Character Animation: SkinnedMesh](./src/23/SkinnedMesh)
* [24 - Terrain Rendering: Terrain](./src/24/Terrain)
* [25 - Particle Systems: ParticlesCS](./src/25/ParticlesCS)
* [26 - Amplification and Mesh Shaders: ParticlesMS](./src/26/ParticlesMS)
* [26 - Amplification and Mesh Shaders: TerrainMS](./src/26/TerrainMS)
* [27 - Ray Tracing: HybridRayTracing](./src/27/HybridRayTracing)
* [27 - Ray Tracing: RayTracingIntro](./src/27/RayTracingIntro)

## Running summary of changes

* Only x64 builds are now supported. Win32/x86 build configuration has been removed from all projects.
* The common code has been moved into a shared library `Shared`, which exports the `Shared` module, and which is consumed by the samples. Previously, the common files were included in each project via VCPROJ links, leading to unnecessarily increased build times when building all samples.
* Ported compiler settings from `c++17` to `c++latest`. This required fixing some compiler errors present in `c++20` and onward, mainly to do with temporaries being passed as arguments to functions.
* The code has been ported to C++20 modules (with the exception of the first DirectX math related ones), with platform and dependecies exported via modules. This has eliminated the need for separate header and source files, which has improved the code locality and significantly reduced the total LoC.
* `vcpkg` (in manifest mode) has been used to manage dependencies such as the `DirectX12 Toolkit` ([dx12tk](https://github.com/microsoft/directxtk12)) and `imgui` ([imgui](https://github.com/ocornut/imgui)). This has resulted in the removal of these files being bundled with the sample projects, which makes it more obvious what is sample code and what's dependency code.
* Use of `constexpr` where applicable, such as the replacement of the `Identity4x4()` function with a simpler `constexpr` variable.
* `Initialize()` has been moved to a private method in the demo subclasses and is now invoked automatically by the relevant constructor, removing the need to invoke it from `main()` as a two-stage initialization process.
* The DirectX Agility SDK has been updated to version 619.
* `MathHelper`'s `Min()`, `Max()` and `Clamp()` functions have been replaced with `std::min()`, `std::max()` and `std::clamp()` respectively.
* The `Waves` class was repeated across multiple demos. Rather than have copies of it in the different projects, I've consolidated it into Shared to reduce the noise.
* The relevant resources files used in each sample have been added as non-build symlinks to each MSVC project, allowing you to view them quickly when studying each sample.
* Removal of macros like `CALLBACK` and `WINAPI`, these are ignored for x64 builds and add visual noise.
* The original code used an obsolete version of `imgui`. Newer versions of `imgui` require the application to provide SRV allocation/deallocation functions; this is now done in the `D3DApp` superclass.
* Multiprocessor compilation has been enabled in the project settings.
* Use of the `ZeroMemory` macro was replaced with simpler empty initialisers. Some types also used `ZeroMemory` in their constructor to zero themselves out, I replaced this with inline member initialisers.
* The code was a mixture of `UINT` and `std::uint32_t` use for unsigned ints, I'm standardising it to use `std::uint32_t` only. On a similar note, I'm also replacing `UINT64` with `std::uint64_t`.
* A back buffer state transition bug in the Blur demo is now fixed. The bug didn't crash the demo, but caused the DX12 runtime to log debug error messages.
* A lightweight `Event` class has been added to prevent a potential memory leak in `FlushCommandQueue()`.
* The unused struct `WaveDispatchCB` was removed from the Blur and WavesCS demos.
* The `ShadowMap` class was duplicated across all the demos starting from `ShadowMap` one. Rather than have this duplicated, I moved it to the `Shared` library.
* Function signatures are being updated to use trailing return type syntax, which are visually easier to navigate in classes with many methods.
* Various class-level `static` member variables have been made `inline`, simplifying their initialisation.
* Variable declarations are being ported to Almost Always Auto (AAA) idiom with braced or designated initialisation. AAA is easier to visually navigate, while braced initialisation guarantees left-to-right evaluation order and catches otherwise invisible narrowing conversions. Designated initialisation is much cleaner for aggregate types.
* `MeshGen::CreateBox()` has been updated to use `std::begin()` and `std::end()` in the `assign()` calls. The previous code did a direct index past the end of the range, which interestingly triggered a debug check, even though it's technically safe.
* Replacement of certain raw arrays with `std::array`, which also removes the need for the non-standard `_countof()` extension.
* `Texture::Info()` returned a reference to a temporary, which was undefined behaviour. This has been fixed.
* `SkinnedMesh::LoadSkinnedModel()` now throws an exception if it fails to load the model, instead of returning `false`.
* The use of `!` is being with replaced with the more obvious `not`.
* Use of certain macros and preprocessor checks such as `#if defined(DEBUG)` have been replaced with `if constexpr(...)` checks, which are far less uglier.
* Add an `unsigned` overload to `MathHelper::Rand()`.
* `DxException` has been cleaned up, with the reliance on macros for lines and file numbers replaced by the standard `std::source_location` object.
* `D3DApp`'s `Initialize()`, `InitMainWindow()`, and `InitDirect3D()` were a mix of exception throwing and returning `bool`s on error. The `bool` return has been removed and now exceptions are thrown consistently. This also eliminates the need to check the return value of `Initialize()`.
* Use of `FLT_MAX` has been removed in favour of the standard `std::numeric_limits<float>::max()`.
* `main()` code has been ported to function-try-block syntax.
* Converted the statics-only type `MathHelper` to a namespace. 
* General code cleanup. This includes removal of redundant conditionals, improvements to static initialisation, improvements to the `Random` class, and removal of declared but undefined functions that were found to not be used anywhere.

## License and copyright

Most of the code is copyrighted by Frank D. Luna, with the exception of some of the code extracted from Microsoft samples and included in Luna's samples, such as the code contained `DirectXRayTracingHelper.ixx`. I've preserved the relevant copyright notices for the source code. However, some of the source code has no notice, or the notices (particularly dates) don't match up between header and source file pairs, so it's not exact.

It's unclear what license applies to Luna's code, as no notices are posted anywhere including on the official site, but given there are various longstanding copies/remixes of Luna's code on Github, I assume the author is OK so long as they retain the copyright notices. Code files I've exclusively authored are copyrighted by me and licensed under the MIT license.

## AI usage disclosure

AI was used for code review after the changes were manually coded to ensure the modernisation didn't introduce bugs or deviate from the original sample's behaviour. AI was also used for certain bulk editing tasks that would be tedious and error prone to do manually, like removing the Win32/x86 build config from all projects. I also used AI for generating the `Clear-SrcX64.ps1` and `Restore-NuGetPackages.ps1` utility scripts, mainly because I hate PowerShell.

## Additional resources

* [Microsoft's DirectX graphics samples](https://github.com/microsoft/DirectX-Graphics-Samples)
* [Revisited source code for _Introduction to 3D Game Programming with DirectX 11_](https://github.com/yottaawesome/intro-to-dx11-revisited)
