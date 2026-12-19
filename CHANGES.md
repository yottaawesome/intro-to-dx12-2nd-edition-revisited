# Running summary of changes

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