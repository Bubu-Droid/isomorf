add_executable(stamp_all)

target_sources(stamp_all
  PRIVATE
    stamp_all.cpp
)

target_link_libraries(stamp_all
  PRIVATE
    isomorf
    qpdf::libqpdf
)

target_include_directories(stamp_all
  PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)
