engine_add_module(core
    SOURCES src/log/Logger.cpp src/time/StepTimer.cpp src/events/EventBus.cpp src/console/CVarRegistry.cpp src/time/FramePacer.cpp 
    PRIVATE_DEPS spdlog::spdlog TBB::tbb magic_enum::magic_enum SDL3::SDL3)