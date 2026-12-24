set(DEPS "")

if(NOT EMSCRIPTEN AND NOT ANDROID AND NOT IOS)
    list(APPEND DEPS slang::slang)
endif()

engine_add_module(assets
    SOURCES src/shader/ShaderCompiler.cpp 
    PRIVATE_DEPS ${DEPS})