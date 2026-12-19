#include <SDL3/SDL_error.h>
#include <SDL3/SDL_iostream.h>
#include <fstream>
#include <io/FileIO.hpp>
#include <ios>
#include <iosfwd>
#include <log/Logger.hpp>

namespace Engine::IO {
    std::string readFile(const std::filesystem::path& path) {
        size_t size = 0;
        void* data = SDL_LoadFile(path.string().c_str(), &size);

        if (!data) {
            Logger::error("Failed to read file {}: {}", path.string(), SDL_GetError());
            return "";
        }

        std::string buffer(static_cast<const char*>(data), size);
        SDL_free(data);

        return buffer;
    }
} // namespace Engine::IO
