add_executable(isomorf_cli)
set_target_properties(isomorf_cli PROPERTIES OUTPUT_NAME isomorf)

target_sources(isomorf_cli
  PRIVATE
    main.cpp
    arguments.cpp
    arguments.h
)

target_link_libraries(isomorf_cli
  PRIVATE
    isomorf
)

if(
  (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC") OR
  (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
)
  target_compile_options(isomorf_cli PRIVATE /W4)
elseif(
  (CMAKE_CXX_COMPILER_ID STREQUAL "GNU") OR
  (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
)
  target_compile_options(isomorf_cli
    PRIVATE
      -Wall
      -Wextra
      -Wpedantic
      -Wshadow
      -Wconversion
  )
endif()

install(
  TARGETS isomorf_cli
)
