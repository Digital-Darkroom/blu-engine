#include <instance/Instance.hpp>

namespace Engine {
    struct Instance::Impl {
        ComPtr<IDXGIFactory4> factory;
        ComPtr<ID3D12Debug> debugController;
    };
} // namespace Engine
