engine_add_module(core
    SOURCES src/log/Logger.cpp src/time/StepTimer.cpp
    PRIVATE_DEPS spdlog::spdlog TBB::tbb)