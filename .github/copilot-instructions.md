# Copilot instructions

## Build and validation

- This is a Windows-only Visual Studio C++ repository. Use Visual Studio 2026 with the **Desktop development with C++** and **Game development with C++** workloads. The x64 projects use toolset `v145`, preview MSVC, C++ modules, and `stdcpplatest`.
- Resource files are tracked as Windows symlinks. Before cloning/checking out, enable them with `git config --global core.symlinks true`; Windows Developer Mode may also be required.
- Run build commands from a Visual Studio Developer PowerShell so `msbuild.exe` is available.

```powershell
# Restore the centrally managed DirectX Agility NuGet package for every project.
Set-Location .\src
.\Restore-NuGetPackages.ps1

# Remove the package cache first and test a clean restore.
.\Restore-NuGetPackages.ps1 -Clean

# Build the complete solution.
msbuild .\dx12-2nd-revisited.slnx /m /t:Build /p:Configuration=Debug /p:Platform=x64 /v:minimal

# Build only one affected sample; prefer this during iteration.
msbuild .\06\Box\Box.vcxproj /m /t:Build /p:Configuration=Debug /p:Platform=x64 /v:minimal

# Clean one sample.
msbuild .\06\Box\Box.vcxproj /t:Clean /p:Configuration=Debug /p:Platform=x64 /v:minimal
```

- The first build after dependency restoration can fail while vcpkg installs manifest dependencies; retry the same build once.
- There is no automated test or lint suite. Validate changes by building the affected project and running that sample on a DirectX 12-capable GPU. Because shaders and assets use project-relative paths, launch a CLI-built executable from its project directory, for example `src\06\Box\x64\Debug\Box.exe` while the current directory is `src\06\Box`.
- To remove all generated `x64` directories outside `src\packages`, run `.\Clear-SrcX64.ps1` from the repository root.

## Architecture

- `src\dx12-2nd-revisited.slnx` is the aggregate solution. Its folders correspond to book chapters; each chapter contains one or more independently runnable sample applications.
- `src\Shared` is a static library exporting the primary C++ module `Shared`. Its partitions contain the reusable application framework and graphics utilities, including `D3DApp`, descriptor management, upload buffers, geometry, textures, materials, shader management, waves, shadow maps, SSAO support, and Win32 wrappers. Put logic reused by multiple samples here rather than copying it between demos.
- A typical sample contains a small `main.cpp`, one primary `.ixx` module or a primary module that re-exports several partitions, an MSBuild project, and symlinked `Shaders`, `Textures`, or `Models` resources. Samples import `std`, `Shared`, and their own module.
- `D3DApp` owns the Win32 message loop, device/swap-chain setup, command queues, descriptor heaps, ImGui integration, and resize/input plumbing. Sample app classes inherit it and implement the demo-specific initialization, update, draw, and resource-building stages.
- HLSL is not compiled by MSBuild. Shaders are project resources and are compiled at runtime with DXC, generally targeting Shader Model 6.6. Shared shader programs are registered in `Shared:ShaderLib`; sample-specific shaders are compiled by that sample.
- Dependency management is split deliberately: `src\Directory.Packages.props` centrally pins the DirectX 12 Agility NuGet package, while each project uses a vcpkg manifest for `directxtk12` and ImGui bindings.

## Repository conventions

- Prefer C++20 modules over headers/source pairs. The first DirectXMath samples are exceptions; later samples use `.ixx` module units.
- Module names, partition names, and `.ixx` filenames use PascalCase. Acronyms shorter than four characters stay uppercase (`GPU`, `CS`); longer acronyms use only an initial capital (`Ssao`).
- For a multi-file sample, expose one primary module that re-exports its partitions, as in `WavesCS.ixx`, `SsaoDemo.ixx`, or `TerrainDemo.ixx`. Shared code uses `Shared:<Partition>`.
- Keep new source/resource entries synchronized with the owning `.vcxproj` and `.vcxproj.filters`. Preserve resource symlinks rather than replacing them with duplicated files.
- Sample app constructors call their private `Initialize()` override. `main.cpp` uses a function-try-block, constructs the app, calls `Run()`, and reports exceptions through `ShowErrorMessage`; preserve this single-stage initialization and exception-based failure model.
- Follow the repository's modernization style in touched code: `auto` with braced/designated initialization where practical, trailing return types for value-returning functions, fixed-width integer types, `std::array`, `constexpr`, and alternative tokens such as `not`.
- Use full AAA for DirectXMath expression results: write `auto value = DirectX::XM...` rather than wrapping a single expression in `XMVECTOR{...}`, `XMMATRIX{...}`, or `XMFLOAT*{...}`. Keep the explicit type for genuine empty or component-wise construction.
- Each Direct3D sample exports `D3D12SDKVersion` and `D3D12SDKPath` from `main.cpp`. When updating `Microsoft.Direct3D.D3D12` in `Directory.Packages.props`, update every sample's exported SDK version to match.
- Preserve existing Frank D. Luna and Microsoft copyright notices when moving or adapting source.
