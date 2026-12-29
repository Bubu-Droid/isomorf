add_library(isomorf)
add_library(isomorf::isomorf ALIAS isomorf)

target_sources(isomorf
  PRIVATE
    imposer.cpp
    impose.cpp
    impose.h
    checks.cpp
    checks.h
    links.cpp
    links.h
    layers.cpp
    layers.h
    placement.cpp
    placement.h
    page_geometry.cpp
    page_geometry.h
    stamp.cpp
    stamp.h
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      ${PROJECT_SOURCE_DIR}/include
    FILES
      ${PROJECT_SOURCE_DIR}/include/isomorf/isomorf.h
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

install(
  TARGETS isomorf
  EXPORT isomorfTargets
  FILE_SET HEADERS
)
