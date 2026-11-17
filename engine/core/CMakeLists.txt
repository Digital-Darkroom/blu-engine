engine_add_module(core
    SOURCES src/Logger.cpp src/StepTimer.cpp
    PRIVATE_DEPS spdlog::spdlog)