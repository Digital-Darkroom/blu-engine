#include "dx12/device/Dx12Device.hpp"
#include <combaseapi.h>
#include <d3d12.h>
#include <d3dcommon.h>
#include <device/Device.hpp>
#include <dxgi1_6.h>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <winerror.h>
#include <winnt.h>
#include <wrl/client.h>
#include "dx12/instance/Dx12Instance.hpp"

namespace Engine {
    Device::Device() = default;

    Device::~Device() = default;

    /**
     * @brief Creates DirectX adapter and selects device
     *
     * @param instance DirectX instance object
     * @return False on failure
     */
    bool Device::createDevice(const DeviceInfo& deviceInfo) {
        const Instance::Impl* instanceImpl = deviceInfo.instance.getImpl();
        auto deviceImpl = std::make_unique<Device::Impl>();

        Microsoft::WRL::ComPtr<IDXGIAdapter4> candidate;

        for (UINT i = 0;
             instanceImpl->factory->EnumAdapterByGpuPreference(i, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,
                                                               IID_PPV_ARGS(&candidate)) != DXGI_ERROR_NOT_FOUND;
             i++) {
            if (SUCCEEDED(
                        D3D12CreateDevice(candidate.Get(), D3D_FEATURE_LEVEL_12_0, __uuidof(ID3D12Device), nullptr))) {
                deviceImpl->adapter = candidate;
                break;
            }
        }

        if (!deviceImpl->adapter) {
            Logger::error("Failed to find suitable adapter");
            return false;
        }

        HRESULT hresult =
                D3D12CreateDevice(deviceImpl->adapter.Get(), D3D_FEATURE_LEVEL_12_0, IID_PPV_ARGS(&deviceImpl->device));

        if (FAILED(hresult)) {
            Logger::error("Failed to create device HRESULT: 0x{:08X}", static_cast<unsigned int>(hresult));
            return false;
        }

        D3D12_COMMAND_QUEUE_DESC queueDesc{};

        queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
        queueDesc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;
        queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
        queueDesc.NodeMask = 0;

        hresult = deviceImpl->device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&deviceImpl->graphicsQueue));

        if (FAILED(hresult)) {
            Logger::error("Failed to create graphics queue HRESULT: 0x{:08X}", static_cast<unsigned int>(hresult));
            return false;
        }

        impl = std::move(deviceImpl);

        return true;
    }
} // namespace Engine
