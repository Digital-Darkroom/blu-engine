function(engine_add_module name)
  cmake_parse_arguments(PARSE_ARGV 1 M "" "" "SOURCES;PUBLIC_DEPS;PRIVATE_DEPS")

  if(ENGINE_SHARED_MODULES)
    set(LIB_TYPE SHARED)
  else()
    set(LIB_TYPE STATIC)
  endif()

  add_library(engine_${name} ${LIB_TYPE} ${M_SOURCES})
  add_library(engine::${name} ALIAS engine_${name})

  target_include_directories(engine_${name}
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PUBLIC $<INSTALL_INTERFACE:include> 
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

  target_link_libraries(engine_${name} PRIVATE $<BUILD_INTERFACE:engine_build_options>)

  if(M_PUBLIC_DEPS)
    target_link_libraries(engine_${name} PUBLIC ${M_PUBLIC_DEPS})
  endif()
  if(M_PRIVATE_DEPS)
    target_link_libraries(engine_${name} PRIVATE ${M_PRIVATE_DEPS})
  endif()

  if(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
    install(TARGETS engine_${name}
      EXPORT bluEngineTargets
      ARCHIVE DESTINATION lib
      LIBRARY DESTINATION lib
      RUNTIME DESTINATION bin
      INCLUDES DESTINATION include
    )

    install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/ DESTINATION include)
  endif()
endfunction()
