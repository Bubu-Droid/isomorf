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
option(ISOMORF_BUILD_CLI
  "Build isomorf's command-line tool"
  ${PROJECT_IS_TOP_LEVEL}
)

find_package(qpdf REQUIRED)

add_subdirectory(src)

if(ISOMORF_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if(ISOMORF_BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()

if(ISOMORF_BUILD_CLI)
  add_subdirectory(cli)
endif()
