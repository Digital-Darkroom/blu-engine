#include "dx12/display/Dx12Swapchain.hpp"
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_video.h>
#include <Window.hpp>
#include <combaseapi.h>
#include <cstddef>
#include <device/Device.hpp>
#include <display/Swapchain.hpp>
#include <dxgi.h>
#include <dxgi1_2.h>
#include <dxgi1_5.h>
#include <dxgicommon.h>
#include <dxgiformat.h>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <memory>
#include <minwindef.h>
#include <tuple>
#include <windef.h>
#include <winerror.h>
#include <winnt.h>
#include "dx12/device/Dx12Device.hpp"
#include "dx12/instance/Dx12Instance.hpp"


namespace Engine {
    namespace {
        std::tuple<DXGI_FORMAT, DXGI_COLOR_SPACE_TYPE> chooseSurfaceFormat() {
            // TODO add HDR query
            return {DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709};
        }

        HWND getNativeHWND(Window& window) {
            SDL_PropertiesID props = SDL_GetWindowProperties(window.getWindow());

            return static_cast<HWND>(SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
        }
    } // namespace

    Swapchain::Swapchain() = default;
    Swapchain::~Swapchain() = default;

    /**
     * @brief Creates DX12 swapchain
     *
     * @param swapchainInfo Swapchain create info
     * @return False on failure
     */
    bool Swapchain::createSwapchain(const SwapchainInfo& swapchainInfo) {
        const Device::Impl* deviceImpl = swapchainInfo.device.getImpl();
        const Instance::Impl* instanceImpl = swapchainInfo.instance.getImpl();

        auto newImpl = std::make_unique<Impl>();

        HWND hwnd = getNativeHWND(swapchainInfo.window);

        if (!hwnd) {
            Logger::error("Failed to retrieve Win32 HWND");
            return false;
        }

        int width = 0, height = 0;

        SDL_GetWindowSizeInPixels(swapchainInfo.window.getWindow(), &width, &height);

        auto [format, colorSpace] = chooseSurfaceFormat();

        DXGI_SWAP_CHAIN_DESC1 desc{};

        desc.Width = width;
        desc.Height = height;
        desc.Format = format;
        desc.Stereo = FALSE;
        desc.SampleDesc = {1, 0};
        desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        desc.BufferCount = 3;
        desc.Scaling = DXGI_SCALING_STRETCH;
        desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
        desc.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
        desc.Flags = 0;

        Microsoft::WRL::ComPtr<IDXGISwapChain1> swapchain1;

        HRESULT hresult = instanceImpl->factory->CreateSwapChainForHwnd(deviceImpl->graphicsQueue.Get(), hwnd, &desc,
                                                                        nullptr, nullptr, &swapchain1);

        if (FAILED(hresult)) {
            Logger::error("Failed to create swapchain");
            return false;
        }

        instanceImpl->factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);

        if (FAILED(swapchain1.As(&newImpl->swapchain))) {
            Logger::error("Failed to query swapchain");
            return false;
        }

        newImpl->swapchain->SetColorSpace1(colorSpace);

        newImpl->swapchainImages.resize(3);

        for (uint32_t i = 0; i < 3; i++) {
            if (FAILED(newImpl->swapchain->GetBuffer(i, IID_PPV_ARGS(&newImpl->swapchainImages[i])))) {
                Logger::error("Failed to retrieve swapchain back buffer");
                return false;
            }
        }

        impl = std::move(newImpl);
        return true;
    }
} // namespace Engine
