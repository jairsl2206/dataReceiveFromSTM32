# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\ConsolePortsTest_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ConsolePortsTest_autogen.dir\\ParseCache.txt"
  "ConsolePortsTest_autogen"
  )
endif()
