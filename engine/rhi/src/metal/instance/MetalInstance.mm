#include "metal/instance/MetalInstance.hpp"
#include <instance/Instance.hpp>

namespace Engine {
Instance::Instance() = default;

Instance::~Instance() = default;

/**
 * @brief No-op on Metal
 *
 * @param instanceInfo Instance create info (ignored)
 * @return False on failure
 */
bool Instance::createInstance(const InstanceInfo &instanceInfo) { return true; }
} // namespace Engine