add_executable(stamp_all)

target_sources(stamp_all
  PRIVATE
    stamp_all.cpp
)

target_link_libraries(stamp_all
  PRIVATE
    isomorf
)

isomorf_set_warnings(stamp_all)
