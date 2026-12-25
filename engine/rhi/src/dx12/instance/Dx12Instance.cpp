#include "dx12/instance/Dx12Instance.hpp"

#include <combaseapi.h>
#include <d3d12.h>
#include <dxgi1_3.h>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <minwindef.h>
#include <winerror.h>
#include <winnt.h>

namespace Engine {
    Instance::Instance() = default;

    Instance::~Instance() = default;

    /**
     * @brief Creates DX12 instance
     *
     * @param instanceInfo Info for instance creation
     *
     * @note name and version is not required for DirectX 12
     *
     * @return False on failure
     */
    bool Instance::createInstance(const InstanceInfo& instanceInfo) {
        auto newImpl = std::make_unique<Impl>();

        UINT dxgiFactoryFlags = 0;

        if (instanceInfo.enableValidation) {
            if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&newImpl->debugController)))) {
                newImpl->debugController->EnableDebugLayer();
                dxgiFactoryFlags |= DXGI_CREATE_FACTORY_DEBUG;
            } else {
                Logger::warn("Validation requested, but debug layer is not available");
            }
        }

        HRESULT hresult = CreateDXGIFactory2(dxgiFactoryFlags, IID_PPV_ARGS(&newImpl->factory));

        if (FAILED(hresult)) {
            Logger::error("Failed to create DXGI factory, HRESULT: 0x{:08X}", static_cast<unsigned int>(hresult));
            return false;
        }

        impl = std::move(newImpl);

        return true;
    }
} // namespace Engine
