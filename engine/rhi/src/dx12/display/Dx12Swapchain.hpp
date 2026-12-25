#pragma once

#include <d3d12.h>
#include <display/Swapchain.hpp>
#include <dxgi1_5.h>
#include <wrl/client.h>

#include <vector>

namespace Engine {
    struct Swapchain::Impl {
        Microsoft::WRL::ComPtr<IDXGISwapChain4> swapchain;
        std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> swapchainImages;
    };
} // namespace Engine
