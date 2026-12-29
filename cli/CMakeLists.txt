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

isomorf_set_warnings(isomorf_cli)

install(
  TARGETS isomorf_cli
)
