# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\SystemLogistique_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\SystemLogistique_autogen.dir\\ParseCache.txt"
  "SystemLogistique_autogen"
  )
endif()
