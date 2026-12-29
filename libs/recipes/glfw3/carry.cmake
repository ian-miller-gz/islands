# The engine's additions to the GLFW archive (libs/recipes/glfw3.sh names
# this file as CMAKE_PROJECT_GLFW_INCLUDE). GLFW's own sources stay as the
# submodule has them: the deferred call joins carry.c, monitor.c and outline.c
# to the `glfw` target once GLFW's lists have defined it, so the files compile with
# the library's own definitions and reach the generated Wayland protocol
# headers. The paths are kept in a variable because a deferred call reads
# its arguments when it runs, by which time the current list file is GLFW's
# own.
set(ISLANDS_CARRY
  "${CMAKE_CURRENT_LIST_DIR}/carry.c" "${CMAKE_CURRENT_LIST_DIR}/monitor.c"
  "${CMAKE_CURRENT_LIST_DIR}/outline.c")
cmake_language(DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL
  target_sources glfw PRIVATE ${ISLANDS_CARRY})
