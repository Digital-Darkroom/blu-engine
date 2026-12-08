engine_add_module(render
    SOURCES src/Renderer.cpp 
    PRIVATE_DEPS engine::rhi engine::core)