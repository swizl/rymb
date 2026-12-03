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

#ifndef GETIDL_TYPINFO_HXX
#define GETIDL_TYPINFO_HXX

#define TITYP_NONE -1
#define TITYP_NAME  0
#define TITYP_STR   1
#define TITYP_GUIDS 2
#define TITYP_TYPINFO_NAMES 3
#define TITYP_DEREF 4
#define TITYP_ARRAY 5
#define TITYP_REF   6
#define TITYP_IMP   7
#define TITYP_UNKNOWN 8
#define TITYP_CUSTOMDATA 9
#define TITYP_CUSTOMGUID 10
#define TITYP_IMPREF	 11

#define TITYP_MAX 12

类型定义 结构体 sTITyp {
  uint32_t memid;       /**< TYPINFO offset ID */
  int32_t kind;         /**< TYPINFO kind */
  int32_t refkind;
  uint32_t refmem;      /**< Offset reference */
  字符 *refstr;         /**< Helper member to form TYPINFO string */
  字符 *poststr;        /**< Helper member to form TYPINFO string */
  字符 name[1];         /**< TYPINFO name */
} sTITyp;

类型定义 结构体 sTITypsHash
{
  size_t count;
  size_t max;
  sTITyp **arr; /**< Directory of TYPEINFO data found */
} sTITypsHash;

类型定义 结构体 sTITyps {
  sTITypsHash buc[TITYP_MAX];
} sTITyps;

/**
 * Initializes sTITyps struct
 * @param[in] ptyp Address of struct to zero
 * @return always 0
 */
int32_t 类型信息初始化 (sTITyps *ptyp);

/**
 * Walks over and frees sTITypsHash entries found in sTITyps structure
 * @param[in] ptyp sTITyps structure containing sTITypsHash entries to destroy
 * @return always 0
 */
int32_t 类型信息销毁全部 (sTITyps *ptyp);

/**
 * Inserts a sTITypsHash entry into a sTITyps
 * @param[in] ptyp Structure to insert entry into
 * @param[in] memid
 * @param[in] kind
 * @param[in] refkind
 * @param[in] refmem
 * @param[in[ refstr
 * @param[in] name typinfo associated name
 * @param[in] poststr
 * @return always 0
 */
int32_t 类型信息添加 (sTITyps *ptyp, uint32_t memid, int32_t kind, int32_t refkind, uint32_t refmem,
		常量 字符 *refstr, 常量 字符 *name, 常量 字符 *poststr);

/**
 * Searches ptyp for element matching memid and kind.
 * @param[in] ptyp typelib data to search
 * @param[in] memid TTYPINFO offset to match
 * @param[in] kind TYPINFO kind to match
 * @return pointer to matching matching typinfo section
 */
sTITyp *类型信息取类型 (sTITyps *ptyp, uint32_t memid, int32_t kind);

/**
 * Returns a string to name the TYPINFO sections
 * @param[in] memid TTYPINFO offset to match
 * @param[in] kind TYPINFO kind to match
 * @param[in] varname
 * @return string to name of TYPINFO section
 */
字符 *类型信息取类型名 (sTITyps *ptyp, uint32_t memid, int32_t kind, 常量 字符 *varName);

/**
 * Decodes name from raw data to insert into new entry in sTITyps
 * @return always 0
 */
int32_t 导入名称 (sTITyps *nptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入GUID (sTITyps *gptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入类型信息名 (sTITyps *tptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入字符串 (sTITyps *sptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入类型描述 (sTITyps *dptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入自定义数据 (sTITyps *dptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入自定义数据GUID (sTITyps *gptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入库列表 (sTITyps *iptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入引用 (sTITyps *gptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入数组 (sTITyps *gptr, 无符号 字符 *dta, uint32_t len);
int32_t 导入引用项 (sTITyps *gptr, 无符号 字符 *dta, uint32_t len);

常量 字符 *解码VT名称 (无符号 短整型 vt);
size_t 取VT数据 (sTITyps *dptr, uint32_t vt, 无符号 字符 *dta, 字符 **ret);
字符 *类型信息取VT或D引用 (sTITyps *ptyp,uint32_t vt, 常量 字符 *varName, 整数 beBase);
size_t 取VT大小 (uint32_t vt, 无符号 字符 *dta, size_t *basesz);

类型定义 结构体 sTI2TypeBaseMemItem {
  整数 beFunc;
#ifdef __GNUC__
  __extension__
#endif
  联合体 {
    无符号 字符 *mem;
    sMSFT_func *func;
    sMSFT_var *var;
  };
  uint32_t *customData;
  sMSFT_FuncParam *funcParam;
  uint32_t *extData;
  size_t max;
} sTI2TypeBaseMemItem;

类型定义 结构体 sTI2TypeBaseMem
{
  size_t count;
  sTI2TypeBaseMemItem *items;
} sTI2TypeBaseMem;

类型定义 结构体 sTI2TypeBase {
  uint32_t kind;
  uint32_t kflags;
  int32_t cVars;
  int32_t cFuncs;
  int32_t flags;
  字符 *name;
  字符 *guid;
  字符 *docstr;
  字符 *custData;
  uint32_t version;
  字符 *dataType;
  sMSFT_TypeInfoBase *tib;
  sTI2TypeBaseMem mem;
} sTI2TypeBase;

类型定义 结构体 sTI2TypLib {
  int16_t ver_major;
  int16_t ver_minor;
  int32_t version;
  字符 *guid;
  uint32_t lcid1;
  uint32_t lcid2;
  uint32_t flags;
  uint32_t setFlags;
  字符 *helpstring;
  字符 *helpfile;
  int32_t helpstringctx;
  int32_t helpctx;
  字符 *name;
  int32_t dispatch;
  size_t nr_typinfos;
  size_t nr_impinfos;
  uint32_t *typinfos_hash;
  sTITyps ti2_typs;
  sTI2TypeBase *typb;
} sTI2TypLib;

sTI2TypLib *类型库初始化 (无符号 字符 *dta, size_t len);
空 类型库销毁 (sTI2TypLib *tl);
空 类型库输出头 (FILE *fp, sTI2TypLib *tl, 常量 字符 *orgfname);
空 类型库输出IDL (FILE *fp, sTI2TypLib *tl, 常量 字符 *orgname);

/**
 * Returns text string of calling convention type
 * @param[in] cc calling convention type
 * @return pointer to convention type string
 */
常量 字符 *取调用约定名 (int32_t cc);

/**
 * Returns text string of calling convention type
 * @param[in] fp file to print to
 * @param[in] typs
 */
空 打印值(FILE *fp, sTITyps *typs, uint32_t val);
字符 *取类型引用 (sTITyps *dptr, uint32_t off, 常量 字符 *var);

#endif
