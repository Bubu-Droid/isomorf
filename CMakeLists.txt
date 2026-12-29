cmake_minimum_required(VERSION 3.23)

project(isomorf
  VERSION 0.1.0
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

include(GNUInstallDirs)
include(cmake/warnings.cmake)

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

install(
  EXPORT isomorfTargets
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/isomorf
  NAMESPACE isomorf::
)

include(CMakePackageConfigHelpers)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/isomorfConfigVersion.cmake
  COMPATIBILITY SameMinorVersion
)

install(
  FILES
    cmake/isomorfConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/isomorfConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/isomorf
)
