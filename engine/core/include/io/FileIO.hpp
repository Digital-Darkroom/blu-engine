#pragma once

#include <filesystem>

namespace Engine::IO {
    std::string readFile(const std::filesystem::path& path);
}
