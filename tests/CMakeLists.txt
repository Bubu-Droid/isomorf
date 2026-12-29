# function to add tests for isomorf
function(add_isomorf_test op)
  add_executable(${op})

  target_sources(${op}
    PRIVATE
      ${op}.cpp
  )

  target_link_libraries(${op}
    PRIVATE
      isomorf
      qpdf::libqpdf
  )

  target_include_directories(${op}
    PRIVATE
      ${PROJECT_SOURCE_DIR}/src
  )

  isomorf_set_warnings(${op})

  add_test(
    NAME ${op}
    COMMAND ${op}
  )
endfunction()

add_isomorf_test(placement_test)
add_isomorf_test(page_geometry_test)
add_isomorf_test(stamp_test)
add_isomorf_test(impose_test)
add_isomorf_test(imposer_test)
add_isomorf_test(links_test)
add_isomorf_test(page_jumps_test)
add_isomorf_test(layers_test)

# the parser belongs to the cli and not to the library
add_isomorf_test(arguments_test)
target_sources(arguments_test
  PRIVATE
    ${PROJECT_SOURCE_DIR}/cli/arguments.cpp
)
target_include_directories(arguments_test
  PRIVATE
    ${PROJECT_SOURCE_DIR}/cli
)
