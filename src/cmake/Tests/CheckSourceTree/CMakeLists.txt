add_test(NAME CMake.CheckSourceTree
  COMMAND ${CMAKE_CMAKE_COMMAND} -D 版本库工具=${版本库工具}
                                 -D CMake_SOURCE_DIR=${CMake_SOURCE_DIR}
                                 -P ${CMAKE_CURRENT_LIST_DIR}/check.配置脚本
  )
set_property(TEST CMake.CheckSourceTree PROPERTY RUN_SERIAL 1)
