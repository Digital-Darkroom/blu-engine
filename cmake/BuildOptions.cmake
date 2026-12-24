add_library(engine_build_options INTERFACE)

set(COMPILE_OPTIONS "")
set(LINK_OPTIONS "")

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    list(APPEND COMPILE_OPTIONS
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow=compatible-local
        -Wduplicated-cond
        -Wduplicated-branches
        -Wlogical-op
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
        -Wundef
        -Wcast-qual
        -Wzero-as-null-pointer-constant
        -Wuseless-cast
        -Wmissing-declarations
    )

    list(APPEND LINK_OPTIONS
    )

    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        list(APPEND COMPILE_OPTIONS
            -Og
            -fno-omit-frame-pointer
            -ftrivial-auto-var-init=pattern
            #-fsanitize=address
            #-fsanitize=undefined
           # -fsanitize-address-use-after-scope
            # -fsanitize=thread
        )
        
        list(APPEND LINK_OPTIONS
            # -fsanitize=address
            # -fsanitize=undefined
        )
    elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
        list(APPEND COMPILE_OPTIONS
            -O3
            -flto=auto
            -fno-semantic-interposition
            -fno-math-errno
            -ffunction-sections
            -fdata-sections
            -fhardened
        )
        
        list(APPEND LINK_OPTIONS
            -O3
            -flto=auto
            LINKER:--gc-sections
        )
    endif()
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
endif()

if(EMSCRIPTEN)
    list(APPEND COMPILE_OPTIONS
        --use-port=emdawnwebgpu
    )

    list(APPEND LINK_OPTIONS
        --use-port=emdawnwebgpu
        -sASYNCIFY=1
    )
endif()

target_compile_options(engine_build_options INTERFACE
    "$<BUILD_INTERFACE:${COMPILE_OPTIONS}>"
)

target_link_options(engine_build_options INTERFACE
    "$<BUILD_INTERFACE:${LINK_OPTIONS}>"
)