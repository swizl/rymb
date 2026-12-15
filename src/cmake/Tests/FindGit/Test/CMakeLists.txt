cmake_minimum_required(VERSION 3.12)
project(TestFindGit NONE)
include(CTest)

find_package(Git REQUIRED)

add_test(NAME test_git
  COMMAND ${CMAKE_COMMAND}
  "-D版本库工具=${版本库工具}"
  "-D版本库目标=$<TARGET_FILE:Git::Git>"
  "-DGit_VERSION=${Git_VERSION}"
  "-DGIT_VERSION_STRING=${GIT_VERSION_STRING}"
  -P "${CMAKE_CURRENT_LIST_DIR}/RunGit.配置脚本"
  )
