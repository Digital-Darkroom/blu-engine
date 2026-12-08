#include <fstream>
#include <io/FileIO.hpp>
#include <ios>
#include <iosfwd>
#include <log/Logger.hpp>

namespace Engine::IO {
    std::string readFile(const std::filesystem::path& path) {
        std::ifstream file(path, std::ios::ate | std::ios::binary);

        if (!file.is_open()) {
            Logger::error("Failed to open file: {}", path.string());
            return "";
        }

        const std::streampos size = file.tellg();

        if (size < 0) {
            Logger::error("Failed to determine file size: {}", path.string());
            return "";
        }

        std::string buffer(size, '\0');

        file.seekg(0, std::ios::beg);

        if (!file.read(buffer.data(), static_cast<std::streamsize>(size))) {
            Logger::error("Failed to read file: {}", path.string());
            return "";
        }

        return buffer;
    }
} // namespace Engine::IO
