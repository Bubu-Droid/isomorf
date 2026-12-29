cmake_minimum_required(VERSION 3.23)

project(isomorf
  VERSION 0.0.0
  LANGUAGES CXX
)

option(ISOMORF_BUILD_TESTS
  "Build isomorf's tests"
  ${PROJECT_IS_TOP_LEVEL}
)
option(ISOMORF_BUILD_EXAMPLES
  "Build isomorf's examples"
  ${PROJECT_IS_TOP_LEVEL}
)

find_package(qpdf REQUIRED)

add_library(isomorf)

target_sources(isomorf
  PRIVATE
    src/imposer.cpp
    src/impose.cpp
    src/impose.h
    src/checks.cpp
    src/checks.h
    src/links.cpp
    src/links.h
    src/layers.cpp
    src/layers.h
    src/placement.cpp
    src/placement.h
    src/page_geometry.cpp
    src/page_geometry.h
    src/stamp.cpp
    src/stamp.h
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      include
    FILES
      include/isomorf/isomorf.h
)

target_compile_features(isomorf PUBLIC cxx_std_23)
target_link_libraries(isomorf PRIVATE qpdf::libqpdf)

if(
  (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC") OR
  (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
)
  target_compile_options(isomorf PRIVATE /W4)
elseif(
  (CMAKE_CXX_COMPILER_ID STREQUAL "GNU") OR
  (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
)
  target_compile_options(isomorf
    PRIVATE
      -Wall
      -Wextra
      -Wpedantic
      -Wshadow
      -Wconversion
  )
endif()

if(ISOMORF_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if(ISOMORF_BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()
