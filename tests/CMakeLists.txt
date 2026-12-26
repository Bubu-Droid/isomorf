add_executable(placement_test)

target_sources(placement_test
  PRIVATE
    placement_test.cpp
)

target_link_libraries(placement_test
  PRIVATE
    isomorf
)

target_include_directories(placement_test
  PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

if(
  (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC") OR
  (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
)
  target_compile_options(placement_test PRIVATE /W4)

elseif(
  (CMAKE_CXX_COMPILER_ID STREQUAL "GNU") OR
  (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
)
  target_compile_options(placement_test
    PRIVATE
      -Wall
      -Wextra
      -Wpedantic
      -Wshadow
      -Wconversion
  )

endif()

add_test(NAME placement COMMAND placement_test)
