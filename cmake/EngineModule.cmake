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
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

  if(M_PUBLIC_DEPS)
    target_link_libraries(engine_${name} PUBLIC ${M_PUBLIC_DEPS})
  endif()
  if(M_PRIVATE_DEPS)
    target_link_libraries(engine_${name} PRIVATE ${M_PRIVATE_DEPS})
  endif()
endfunction()
