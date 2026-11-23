#pragma once

#include <d3d12.h>
#include <d3d12sdklayers.h>
#include <dxgi1_6.h>
#include <instance/Instance.hpp>
#include <wrl/client.h>

namespace Engine {
    struct Instance::Impl {
        Microsoft::WRL::ComPtr<IDXGIFactory6> factory;
        Microsoft::WRL::ComPtr<ID3D12Debug> debugController;
    };
} // namespace Engine
