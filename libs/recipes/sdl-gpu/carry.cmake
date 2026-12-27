# The engine's changes to SDL's sources (libs/recipes/sdl-gpu.sh names this
# file as CMAKE_PROJECT_SDL3_INCLUDE). The submodule stays as SDL has it: the
# recipe lays each changed file in the build tree under changed/, and the
# deferred call compiles it in the original's place once SDL's lists have
# gathered their sources. A file SDL does not compile here is left out: its
# PipeWire driver where PipeWire's headers do not stand.
function(islands_changed)
  get_target_property(sources SDL3-static SOURCES)
  file(GLOB_RECURSE changed RELATIVE "${CMAKE_BINARY_DIR}/changed"
    "${CMAKE_BINARY_DIR}/changed/*.c")
  foreach(file IN LISTS changed)
    set(original "${CMAKE_SOURCE_DIR}/${file}")
    if(NOT original IN_LIST sources)
      message(STATUS "Not compiled here, change left out: ${file}")
      continue()
    endif()
    list(REMOVE_ITEM sources "${original}")
    list(APPEND sources "${CMAKE_BINARY_DIR}/changed/${file}")
    get_filename_component(home "${original}" DIRECTORY)
    set_source_files_properties("${CMAKE_BINARY_DIR}/changed/${file}"
      PROPERTIES INCLUDE_DIRECTORIES "${home}")
  endforeach()
  set_property(TARGET SDL3-static PROPERTY SOURCES "${sources}")
endfunction()
cmake_language(DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL islands_changed)
