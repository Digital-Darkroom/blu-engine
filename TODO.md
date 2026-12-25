# TODO list

`[ ] for not complete, [x] for complete, and [-] for in progress` 

## Project

- [x] Compile and link flags
- [x] Compile and link flags for GCC 
- [ ] Compile and link flags for Clang
- [ ] Compile and link flags for MSVC

## Core subsystem

- [x] Logger
- [x] Event system
- [ ] Entity component system
- [x] Console variables
- [ ] A way to propely couple console variables and engine

## Render subsystem

- [ ] Add resource pool and handles
- [ ] Add scenes
- [ ] Integrate ECS into renderer
- [x] Add frame pacer

## RHI subsystem

| **Feature** | **Header** | **Vulkan** | **DX12** | **Metal** | **WebGPU** |
| :--- | :---: | :---: | :---: | :---: | :---: |
| Instance | [x] | [x] | [x] | [x] | [ ] | 
| Physical device | [x] | [x] | [x] | [ ] | [ ] |
| Logical device | [x] | [x] | [x] | [ ] | [ ] | 
| Window surface | [x] | [x] | ~~[x] DX12 doesn't use window surfaces~~ | [ ] | [ ] |
| Swapchain | [x] | [x] | [x] | [ ] | [ ] |
| Command lists | [x] | [x] | [ ] | [ ] | [ ] |
| Presentation | [x] | [x] | [ ] | [ ] | [ ] |
| Frames in flight | [x] | [x] | [ ] | [ ] | [ ] |
| Graphics pipeline | [x] | [x] | [ ] | [ ] | [ ] |
| Rendering | [x] | [x] | [ ] | [ ] | [ ] |
| Vertex and index buffers | [x] | [x] | [ ] | [ ] | [ ] |
| Indexed drawing | [x] | [x] | [ ] | [ ] | [ ] |
| Descriptors | [x] | [ ] | [ ] | [ ] | [ ] |
| Uniforms | [x] | [ ] | [ ] | [ ] | [ ] |
| Push constants | [ ] | [ ] | [ ] | [ ] | [ ] |
| Images | [x] | [-] | [ ] | [ ] | [ ] |
| Image views | [-] | [ ] | [ ] | [ ] | [ ] |
| Image samplers | [ ] | [ ] | [ ] | [ ] | [ ] |
| Depth buffer | [ ] | [ ] | [ ] | [ ] | [ ] |

## Examples

- [x] Add example Android APK build

## Misc

- [x] Add a way to compile time compile shaders for Android, and runtime on other platforms
- [ ] Add emscripten main loop