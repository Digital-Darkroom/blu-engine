#pragma once

#include <d3d12.h>
#include <device/Device.hpp>
#include <dxgi1_6.h>
#include <wrl/client.h>

namespace Engine {
    struct Device::Impl {
        Microsoft::WRL::ComPtr<IDXGIAdapter4> adapter;
        Microsoft::WRL::ComPtr<ID3D12Device> device;
        Microsoft::WRL::ComPtr<ID3D12CommandQueue> graphicsQueue;
    };
} // namespace Engine
