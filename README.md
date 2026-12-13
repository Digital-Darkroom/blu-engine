# Blu Engine

## Summary

A modular C++ application engine, featuring DX12, Vulkan, and Metal support, on Windows, Mac, Linux, iOS, and Android, (maybe web via Emscripten and WGPU), built with an ECS and event system.

## Contributing

Please read [CONTRIBUTING](./CONTRIBUTING.md) before making pull requests.

## Progress

A roadmap can be found in the [TODO](./TODO.md)

## Documentation

Full documentation can be found in [docs](https://bluengine.digitaldarkroom.app/html/)

## Modules

- **`engine/core`** Core utilities. 
- **`engine/platform`** Windowing, input, and OS abstractions.
- **`engine/rhi`** Low-level graphics abstractions.
- **`engine/render`** High-level renderer.
- **`engine/assets`** Asset loading.
- **`engine/runtime`** Main loop and application lifecycle.

### Planned

- **`engine/vr`** OpenXR VR engine.
- **`engine/ui`** UI layout, state, and interaction system.
- **`engine/scripting`** Lua scripting engine.
- **`engine/physics`** Physics engine.
- **`engine/net`** Networking and transport engine.
- **`engine/audio`** Spatial audio processing.

## How to build

**Run commands from project root**

1. **Setup VCPKG**

```bash
./vcpkg/bootstrap-vcpkg.sh -disableMetrics
```

2. **Install dependencies**

**Additional dependencies may need to be manually installed via the OS package manager depending on OS**

```
./vcpkg/vcpkg install --allow-unsupported
```

### CMake Presets

Presets follow the naming convention `<platform>-<arch>-<backend>-<build-type>` (e.g `linux-x86_64-vulkan-release`)

| Dimension | Values |
| :--- | :--- |
| **Platform** | `linux`, `macos`, `windows`, `ios`, `android`, `wasm` |
| **Architecture** | `x86_64`, `arm64`, `emscripten` |
| **Backend** | `vulkan`, `dx12`, `metal`, `wgpu` |
| **Build Type** | `debug`, `release` |
`dx12` is Windows only; `metal` is macOS and iOS only; `vulkan` is fully compatible with Windows, Linux, Android, and partially with MacOS via MoltenVK; `wgpu` is WASM only.

Run `cmake --list-preset` to list available presets.

3. **Configure project**

```bash
cmake --preset <PRESET>
```

4. **Build project**

```bash
cmake --build --preset <PRESET>
```

5. **Package project**

**NOTE: Works only on release builds**

```bash
cmake --install build/<PRESET> --prefix build/stage/bluEngine-<PRESET>
```

```bash
mkdir -p build/dist
```

```bash
tar -C build/stage -czf build/dist/bluEngine-<PRESET>.tar.gz bluEngine-<PRESET>
```

**Alternatively you can use make as we ship a [makefile](./Makefile)**

## License

Blu Engine is currently licensed under [BSD-3-Clause](./LICENSE.txt). Additionally read [third_party_notices](./THIRD_PARTY_NOTICES.txt).
