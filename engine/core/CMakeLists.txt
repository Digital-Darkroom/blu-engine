engine_add_module(core
    SOURCES src/log/Logger.cpp src/time/StepTimer.cpp src/events/EventBus.cpp src/io/FileIO.cpp src/console/CVarRegistry.cpp 
    PRIVATE_DEPS spdlog::spdlog TBB::tbb)