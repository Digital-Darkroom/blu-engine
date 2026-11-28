engine_add_module(runtime
    SOURCES src/Application.cpp
    PRIVATE_DEPS engine::core engine::platform engine::render)