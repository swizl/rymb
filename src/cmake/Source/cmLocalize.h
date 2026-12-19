/* Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
   file LICENSE.rst or https://cmake.org/licensing for details.  */

/* 中文 CMake 方言：命令名、内置变量名、参数关键字与条件运算符的中文映射。
   英文写法保持完全兼容；映射只作用于精确匹配的中文词，其它文本原样保留。 */
#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "cmListFileCache.h"

namespace cmLocalize {

namespace 细节 {

inline std::unordered_map<std::string, std::string> const& 命令表()
{
  static std::unordered_map<std::string, std::string> const 表 = {
    { "配置最低版本", "cmake_minimum_required" },
    { "项目", "project" },
    { "消息", "message" },
    { "设置", "set" },
    { "选项", "option" },
    { "如果", "if" },
    { "否则", "else" },
    { "否则如果", "elseif" },
    { "结束如果", "endif" },
    { "包含", "include" },
    { "安装", "install" },
    { "启用测试", "enable_testing" },
    { "添加测试", "add_test" },
    { "设置测试属性", "set_tests_properties" },
    { "设置目标属性", "set_target_properties" },
    { "设置目录属性", "set_directory_properties" },
    { "设置属性", "set_property" },
    { "获取属性", "get_property" },
    { "添加库", "add_library" },
    { "添加可执行文件", "add_executable" },
    { "添加自定义命令", "add_custom_command" },
    { "添加自定义目标", "add_custom_target" },
    { "添加编译定义", "add_compile_definitions" },
    { "目标编译定义", "target_compile_definitions" },
    { "目标编译选项", "target_compile_options" },
    { "目标包含目录", "target_include_directories" },
    { "设置源文件属性", "set_source_files_properties" },
    { "添加依赖", "add_dependencies" },
    { "解析参数", "cmake_parse_arguments" },
    { "获取文件名组件", "get_filename_component" },
    { "添加子目录", "add_subdirectory" },
    { "包含目录", "include_directories" },
    { "查找程序", "find_program" },
    { "查找库", "find_library" },
    { "查找文件", "find_file" },
    { "查找路径", "find_path" },
    { "查找包", "find_package" },
    { "配置文件", "configure_file" },
    { "执行进程", "execute_process" },
    { "文件", "file" },
    { "字符串", "string" },
    { "列表", "list" },
    { "数学", "math" },
    { "遍历", "foreach" },
    { "结束遍历", "endforeach" },
    { "函数", "function" },
    { "结束函数", "endfunction" },
    { "宏", "macro" },
    { "结束宏", "endmacro" },
    { "返回", "return" },
    { "中断", "break" },
    { "继续", "continue" },
    { "取消设置", "unset" },
    { "标记高级", "mark_as_advanced" },
    { "外部项目_添加", "externalproject_add" },
    { "外部项目_取属性", "externalproject_get_property" },
  };
  return 表;
}

inline std::unordered_map<std::string, std::string> const& 变量表()
{
  static std::unordered_map<std::string, std::string> const 表 = {
    { "项目源目录", "CMAKE_SOURCE_DIR" },
    { "项目构建目录", "CMAKE_BINARY_DIR" },
    { "当前源目录", "CMAKE_CURRENT_SOURCE_DIR" },
    { "当前构建目录", "CMAKE_CURRENT_BINARY_DIR" },
    { "当前清单目录", "CMAKE_CURRENT_LIST_DIR" },
    { "当前清单文件", "CMAKE_CURRENT_LIST_FILE" },
    { "当前清单行号", "CMAKE_CURRENT_LIST_LINE" },
    { "当前函数名", "CMAKE_CURRENT_FUNCTION" },
    { "配置程序", "CMAKE_COMMAND" },
    { "构建程序", "CMAKE_MAKE_PROGRAM" },
    { "构建器", "CMAKE_GENERATOR" },
    { "C编译器", "CMAKE_C_COMPILER" },
    { "C编译器版本", "CMAKE_C_COMPILER_VERSION" },
    { "C++编译器", "CMAKE_CXX_COMPILER" },
    { "汇编编译器", "CMAKE_ASM_COMPILER" },
    { "C编译选项", "CMAKE_C_FLAGS" },
    { "C++编译选项", "CMAKE_CXX_FLAGS" },
    { "汇编选项", "CMAKE_ASM_FLAGS" },
    { "系统名称", "CMAKE_SYSTEM_NAME" },
    { "构建类型", "CMAKE_BUILD_TYPE" },
    { "尝试编译目标类型", "CMAKE_TRY_COMPILE_TARGET_TYPE" },
    { "模块路径", "CMAKE_MODULE_PATH" },
    { "打包生成器", "CPACK_GENERATOR" },
    { "打包名称", "CPACK_PACKAGE_NAME" },
    { "打包版本", "CPACK_PACKAGE_VERSION" },
    { "打包文件名", "CPACK_PACKAGE_FILE_NAME" },
    { "打包含顶层目录", "CPACK_INCLUDE_TOPLEVEL_DIRECTORY" },
    { "打包忽略文件", "CPACK_SOURCE_IGNORE_FILES" },
  };
  return 表;
}

inline std::unordered_map<std::string, std::string> const& 关键字表()
{
  static std::unordered_map<std::string, std::string> const 表 = {
    { "版本", "VERSION" },
    { "语言", "LANGUAGES" },
    { "描述", "DESCRIPTION" },
    { "缓存", "CACHE" },
    { "路径", "PATH" },
    { "文件路径", "FILEPATH" },
    { "字符串类型", "STRING" },
    { "布尔类型", "BOOL" },
    { "强制", "FORCE" },
    { "父作用域", "PARENT_SCOPE" },
    { "必需", "REQUIRED" },
    { "搜索路径", "PATHS" },
    { "无默认路径", "NO_DEFAULT_PATH" },
    { "目标", "TARGETS" },
    { "目录", "DIRECTORY" },
    { "文件集合", "FILES" },
    { "模式", "PATTERN" },
    { "文件匹配", "FILES_MATCHING" },
    { "排除", "EXCLUDE" },
    { "归档", "ARCHIVE" },
    { "动态库", "LIBRARY" },
    { "可执行", "RUNTIME" },
    { "全部", "ALL" },
    { "静态", "STATIC" },
    { "共享", "SHARED" },
    { "接口", "INTERFACE" },
    { "公有", "PUBLIC" },
    { "私有", "PRIVATE" },
    { "系统", "SYSTEM" },
    { "依赖", "DEPENDS" },
    { "注释", "COMMENT" },
    { "工作目录", "WORKING_DIRECTORY" },
    { "原样", "VERBATIM" },
    { "源目录", "SOURCE_DIR" },
    { "二进制目录", "BINARY_DIR" },
    { "配置命令", "CONFIGURE_COMMAND" },
    { "编译命令", "BUILD_COMMAND" },
    { "安装命令", "INSTALL_COMMAND" },
    { "更新命令", "UPDATE_COMMAND" },
    { "构建产物", "BUILD_BYPRODUCTS" },
    { "安装目录", "INSTALL_DIR" },
    { "超时", "TIMEOUT" },
    { "属性", "PROPERTIES" },
    { "目标目录", "DESTINATION" },
    { "可选", "OPTIONAL" },
    { "无", "NONE" },
    { "脚本", "SCRIPT" },
    { "输出名称", "OUTPUT_NAME" },
    { "输出文件", "OUTPUT_FILE" },
    { "输出变量", "OUTPUT_VARIABLE" },
    { "去除尾部空白", "OUTPUT_STRIP_TRAILING_WHITESPACE" },
    { "结果变量", "RESULT_VARIABLE" },
    { "错误静默", "ERROR_QUIET" },
    { "连接", "JOIN" },
    { "追加", "APPEND" },
    { "附加", "APPEND" },
    { "子串", "SUBSTRING" },
    { "长度", "LENGTH" },
    { "查找", "FIND" },
    { "替换", "REPLACE" },
    { "转大写", "TOUPPER" },
    { "转小写", "TOLOWER" },
    { "正则", "REGEX" },
    { "相对", "RELATIVE" },
    { "绝对", "ABSOLUTE" },
    { "名称去扩展名", "NAME_WE" },
    { "扩展名", "EXT" },
    { "源文件", "SOURCES" },
    { "输出产物", "BYPRODUCTS" },
    { "编译后", "POST_BUILD" },
    { "编译前", "PRE_BUILD" },
    { "链接前", "PRE_LINK" },
    { "目标对象", "TARGET" },
    { "包含项", "INCLUDES" },
    { "编译选项参数", "COMPILE_OPTIONS" },
    { "提示路径", "HINTS" },
    { "重命名", "RENAME" },
    { "前缀", "PREFIX" },
    { "位置无关代码", "POSITION_INDEPENDENT_CODE" },
    { "对象库", "OBJECT" },
    { "属性项", "PROPERTY" },
    { "去重", "REMOVE_DUPLICATES" },
    { "生成", "GENERATE" },
    { "通配", "GLOB" },
    { "取得", "GET" },
    { "排序", "SORT" },
    { "内容", "CONTENT" },
    { "创建目录", "MAKE_DIRECTORY" },
    { "命令展开列表", "COMMAND_EXPAND_LISTS" },
    { "链接库", "LIBS" },
    { "链接选项", "LDFLAGS" },
    { "CXX选项", "CXXFLAGS" },
    { "生成C标识符", "MAKE_C_IDENTIFIER" },
    { "输出", "OUTPUT" },
    { "写入", "WRITE" },
    { "在", "IN" },
    { "项", "ITEMS" },
    { "列表", "LISTS" },
    { "真", "TRUE" },
    { "假", "FALSE" },
    { "开", "ON" },
    { "关", "OFF" },
    { "非", "NOT" },
    { "并且", "AND" },
    { "或者", "OR" },
    { "且", "AND" },
    { "或", "OR" },
    { "等同", "STREQUAL" },
    { "匹配", "MATCHES" },
    { "大于", "GREATER" },
    { "小于", "LESS" },
    { "相等", "EQUAL" },
    { "内部", "INTERNAL" },
    { "已定义", "DEFINED" },
    { "存在", "EXISTS" },
    { "是目录", "IS_DIRECTORY" },
    { "是绝对路径", "IS_ABSOLUTE" },
    { "命令", "COMMAND" },
    { "目标名称", "TARGET" },
    { "策略", "POLICY" },
  };
  return 表;
}

inline std::unordered_map<std::string, std::string> const& 消息模式表()
{
  static std::unordered_map<std::string, std::string> const 表 = {
    { "状态", "STATUS" },           { "警告", "WARNING" },
    { "致命错误", "FATAL_ERROR" },  { "提示", "NOTICE" },
    { "详细", "VERBOSE" },          { "调试", "DEBUG" },
    { "作者警告", "AUTHOR_WARNING" },{ "发送错误", "SEND_ERROR" },
    { "检查通过", "CHECK_PASS" },   { "检查失败", "CHECK_FAIL" },
  };
  return 表;
}

inline std::unordered_map<std::string, std::string> const& 模块表()
{
  static std::unordered_map<std::string, std::string> const 表 = {
    { "外部项目", "ExternalProject" },
    { "打包", "CPack" },
    { "测试", "CTest" },
    { "处理器", "ProcessorCount" },
    { "解析参数", "CMakeParseArguments" },
    { "检查CXX编译器标志", "CheckCXXCompilerFlag" },
    { "检查C编译器标志", "CheckCCompilerFlag" },
    { "检查包含文件", "CheckIncludeFile" },
    { "检查符号存在", "CheckSymbolExists" },
    { "检查类型大小", "CheckTypeSize" },
    { "检查CXX源文件编译", "CheckCXXSourceCompiles" },
  };
  return 表;
}

inline std::unordered_map<std::string, std::unordered_map<std::string,
                                                       std::string>> const&
命令专用表()
{
  static std::unordered_map<std::string,
                            std::unordered_map<std::string, std::string>> const
    表 = {
      { "add_test", { { "名称", "NAME" } } },
      { "find_program", { { "名称", "NAMES" } } },
      { "find_library", { { "名称", "NAMES" } } },
      { "find_file", { { "名称", "NAMES" } } },
      { "find_path", { { "名称", "NAMES" } } },
      { "find_package", { { "名称", "NAMES" } } },
    };
  return 表;
}

inline std::string 查(std::unordered_map<std::string, std::string> const& 表,
                      std::string const& 词)
{
  auto i = 表.find(词);
  return i == 表.end() ? 词 : i->second;
}

} // namespace 细节

// 中文命令名 → 英文命令名（小写）；未知则原样返回。
inline std::string 命令名(std::string const& 名字)
{
  return 细节::查(细节::命令表(), 名字);
}

// 中文内置变量名 → 英文变量名；未知则原样返回。
inline std::string 变量名(std::string const& 名字)
{
  return 细节::查(细节::变量表(), 名字);
}

// 条件表达式中的运算符匹配（中英文均可）。
inline bool 匹配关键字(std::string const& 英文关键字, std::string const& 词)
{
  return 细节::查(细节::关键字表(), 词) == 英文关键字;
}

// 中文布尔字面量：1 真，0 假，-1 不是布尔词。
inline int 布尔字面量(std::string const& 词)
{
  if (词 == "真" || 词 == "开" || 词 == "是") {
    return 1;
  }
  if (词 == "假" || 词 == "关" || 词 == "否") {
    return 0;
  }
  return -1;
}

// 把一条命令的参数中的中文关键字替换为英文；按命令做特殊处理。
inline void 翻译参数(std::string const& 英文命令,
                    std::vector<cmListFileArgument>& 参数)
{
  if (英文命令 == "message") {
    // 消息正文不得翻译，只映射首个模式词。
    if (!参数.empty() &&
        参数[0].Delim == cmListFileArgument::Unquoted) {
      参数[0].Value = 细节::查(细节::消息模式表(), 参数[0].Value);
    }
    return;
  }
  if (英文命令 == "if" || 英文命令 == "elseif" || 英文命令 == "while") {
    // 条件运算符由 cmConditionEvaluator 按词匹配，避免误改右值文本。
    return;
  }
  if (英文命令 == "function" || 英文命令 == "macro") {
    // 函数/宏的参数名是标识符，不能按关键字表翻译。
    return;
  }
  if (英文命令 == "include") {
    for (auto& 项 : 参数) {
      if (项.Delim == cmListFileArgument::Unquoted) {
        项.Value = 细节::查(细节::模块表(), 项.Value);
      }
    }
    return;
  }
  auto const& 专用 = 细节::命令专用表().find(英文命令);
  bool const 有专用 = 专用 != 细节::命令专用表().end();
  for (auto& 项 : 参数) {
    if (项.Delim == cmListFileArgument::Unquoted) {
      if (有专用) {
        项.Value = 细节::查(专用->second, 项.Value);
      }
      项.Value = 细节::查(细节::关键字表(), 项.Value);
    }
  }
}

} // namespace cmLocalize
