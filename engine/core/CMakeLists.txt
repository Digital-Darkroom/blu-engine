engine_add_module(core
    SOURCES src/Logger.cpp)

target_compile_definitions(engine::core PRIVATE SPDLOG_HEADER_ONLY)