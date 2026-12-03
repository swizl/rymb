/*
    genidl - Generate interface defintion language listing from a
    Portable Executable.
    Copyright (C) 2009-2016  mingw-w64 project

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef _GENIDL_H
#define _GENIDL_H

#ifdef _WIN32
#include <windows.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <memory.h>
#include <stdarg.h>
#include <stdint.h>

#if 0
类型定义 无符号 长整型 长整型 uint64_t;
类型定义 有符号 长整型 长整型 int64_t;
类型定义 无符号 整数 uint32_t;
类型定义 有符号 整数 int32_t;
类型定义 无符号 短整型 uint16_t;
类型定义 有符号 短整型 int16_t;
#endif

类型定义 结构体 sCfgAlias {
  结构体 sCfgAlias *next;
  字符 name[1];
} sCfgAlias;

类型定义 结构体 sCfgItem {
  结构体 sCfgItem *next;
  字符 *type;
  字符 name[1];
} sCfgItem;

类型定义 结构体 sCfgLib {
  结构体 sCfgLib *next;
  sCfgAlias *alias;
  sCfgItem *item;
  字符 name[1];
} sCfgLib;

整数 读取配置 (常量 字符 *fname);
整数 保存配置到文件 (FILE *fp);
整数 保存配置 (常量 字符 *fname);
整数 配置已修改 (空);

整数 添加库 (常量 字符 *lib);
整数 添加库别名 (常量 字符 *lib, 常量 字符 *alias);
整数 添加库条目 (常量 字符 *lib, 常量 字符 *name, 常量 字符 *typ);
整数 删除库条目 (常量 字符 *lib);
常量 字符 *查找类型 (常量 字符 *lib, 常量 字符 *name);

字符 *字符串转小写 (字符 *s);

#endif
