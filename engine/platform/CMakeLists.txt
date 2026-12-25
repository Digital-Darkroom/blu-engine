engine_add_module(platform
    SOURCES src/window/Window.cpp src/Platform.cpp src/audio/AudioSink.cpp src/io/FileIO.cpp
    PRIVATE_DEPS SDL3::SDL3 engine::core)