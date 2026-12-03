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

#define _CRT_SECURE_NO_WARNINGS
#include "genidl_cfg.h"
#include "genidl_typeinfo.h"
#include "genidl_typinfo.h"

静态 空
填充类型库 (sTI2TypLib *tl, sTI2TypeBase *tb, size_t off, 无符号 字符 *dsrc, 无符号 字符 *tdta, uint32_t length);
静态 空
打印类型库选项 (FILE *fp, sTI2TypLib *tl, sTI2TypeBase *tb, 常量 字符 *prefix, 常量 字符 *dllname);
静态 空
打印接口函数变量 (FILE *fp, sTI2TypLib *tl, sTI2TypeBase *tb, 常量 字符 *prefix);
静态 空
打印参数标志 (FILE *fp, uint32_t aflags);
静态 空
printFuncOption (FILE *fp, uint32_t flags, uint32_t id, uint32_t defid,
		 uint32_t funcKind, 常量 字符 **fctPrefix, 常量 字符 *prefix,
		 uint32_t invokeKind);
静态 空
printVarOption (FILE *fp, uint32_t flags, uint32_t id, uint32_t defid,
		uint32_t varKind, 常量 字符 **varPrefix,
		常量 字符 *prefix);
静态 空
打印枚举 (FILE *fp, sTI2TypLib *tl, sTI2TypeBase *tb, 常量 字符 *prefix_);

空
类型库销毁 (sTI2TypLib *tl)
{
  如果 (!tl)
    返回;
  类型信息销毁全部 (&tl->ti2_typs);
  如果 (tl->guid)
    free (tl->guid);
  如果 (tl->helpstring)
    free (tl->helpstring);
  如果 (tl->helpfile)
    free (tl->helpfile);
  如果 (tl->name)
    free (tl->name);
  如果 (tl->typinfos_hash)
    free (tl->typinfos_hash);
  如果 (tl->typb)
    {
      size_t i;
      循环 (i=0;i<tl->nr_typinfos;i++)
      {
	; /* Clean typb */
      }
      free (tl->typb);
    }
  free (tl);
}

sTI2TypLib *
类型库初始化 (无符号 字符 *dta, size_t len)
{
  sTI2TypLib *tl = NULL;
  sTypeLibMSFT *t = (sTypeLibMSFT *) dta;
  sSegMSFT *segs;
  无符号 字符 *d;
  int32_t *typeinfos;
  整数 i = 0;

  如果 (!len || !dta || t->magic1 != TYPELIB_MSFT_MAGIC)
    返回 NULL;
  tl = (sTI2TypLib *) malloc (大小 (sTI2TypLib));
  memset (tl, 0, 大小 (sTI2TypLib));
  类型信息初始化 (&tl->ti2_typs);

  i = 0;
  如果 (t->var_flags & 0x100)
    i++;
  typeinfos = (int32_t *) &t->dta[i];
  d = (无符号 字符 *) &typeinfos[t->nr_typeinfos];
  segs = (sSegMSFT *) d;
  d = (无符号 字符 *) &segs[eSegMSFT_MAX];

  /* Initialize constants pools.  */
  导入名称 (&tl->ti2_typs,dta + segs[eSegMSFT_NAME].offset, segs[eSegMSFT_NAME].length);
  导入字符串 (&tl->ti2_typs,dta + segs[eSegMSFT_STRING].offset, segs[eSegMSFT_STRING].length);
  导入GUID (&tl->ti2_typs,dta + segs[eSegMSFT_GUID].offset, segs[eSegMSFT_GUID].length);
  导入库列表 (&tl->ti2_typs, dta + segs[eSegMSFT_IMPORTFILES].offset, segs[eSegMSFT_IMPORTFILES].length);
  导入引用项 (&tl->ti2_typs, dta + segs[eSegMSFT_IMPORTINFO].offset, segs[eSegMSFT_IMPORTINFO].length);
  导入类型信息名 (&tl->ti2_typs,
    dta + segs[eSegMSFT_TYPEINFO].offset, segs[eSegMSFT_TYPEINFO].length);
  导入类型描述 (&tl->ti2_typs,dta + segs[eSegMSFT_TYPEDESC].offset, segs[eSegMSFT_TYPEDESC].length);
  导入自定义数据 (&tl->ti2_typs, dta + segs[eSegMSFT_CUSTDATA].offset, segs[eSegMSFT_CUSTDATA].length);
  导入数组 (&tl->ti2_typs, dta + segs[eSegMSFT_ARRAYDESC].offset, segs[eSegMSFT_ARRAYDESC].length);
  导入引用 (&tl->ti2_typs, dta + segs[eSegMSFT_REFERENCES].offset, segs[eSegMSFT_REFERENCES].length);
  导入自定义数据GUID (&tl->ti2_typs, dta + segs[eSegMSFT_CUSTDATAGUID].offset, segs[eSegMSFT_CUSTDATAGUID].length);

  tl->ver_major = t->ver_major;
  tl->ver_minor = t->ver_minor;
  tl->version = t->version;
  tl->lcid1 = t->lcid;
  tl->lcid2 = t->lcid2;
  如果 (t->pos_guid != -1)
    tl->guid = 类型信息取类型名 (&tl->ti2_typs, t->pos_guid, TITYP_GUIDS, "");
  tl->flags = t->flags;
  tl->setFlags = t->var_flags;
  tl->helpstringctx = t->helpstringcontext;
  tl->helpctx = t->helpcontext;
  如果 (t->helpstring != -1)
    tl->helpstring = 类型信息取类型名 (&tl->ti2_typs, t->helpstring, TITYP_STR, "");
  如果 (t->helpfile != -1)
    tl->helpfile = 类型信息取类型名 (&tl->ti2_typs, t->helpfile, TITYP_STR, "");
  如果 (t->name_offset != -1)
    {
      tl->name = 类型信息取类型名 (&tl->ti2_typs, t->name_offset, TITYP_NAME, "");
      字符串转小写 (tl->name);
    }
  tl->dispatch = t->dispatchpos;
  tl->nr_typinfos = t->nr_typeinfos;
  tl->nr_impinfos = t->nr_impinfos;
  如果 (tl->nr_typinfos > 0)
    {
      size_t ii;
      tl->typinfos_hash = (uint32_t *) malloc (大小 (uint32_t) * tl->nr_typinfos);
      memcpy (tl->typinfos_hash, typeinfos, 大小 (uint32_t) * tl->nr_typinfos);
      tl->typb = (sTI2TypeBase *) malloc (大小 (sTI2TypeBase) * tl->nr_typinfos);
      memset (tl->typb, 0, 大小 (sTI2TypeBase) * tl->nr_typinfos);
      循环 (ii = 0;ii < tl->nr_typinfos; ii++)
      {
	填充类型库 (tl, &tl->typb[ii], ii, dta, dta + segs[eSegMSFT_TYPEINFO].offset, segs[eSegMSFT_TYPEINFO].length);
      }
    }
  返回 tl;
}

静态 空
填充类型库 (sTI2TypLib *tl, sTI2TypeBase *tb, size_t off, 无符号 字符 *dsrc, 无符号 字符 *tdta, uint32_t length)
{
  sMSFT_TypeInfoBase *t = (sMSFT_TypeInfoBase *) &tdta[off * 大小 (sMSFT_TypeInfoBase)];
  如果 (length <= (off * 大小 (sMSFT_TypeInfoBase)))
    返回;
  tb->kind = (t->typekind & 0xf);
  tb->kflags = (t->typekind >> 4) & 0xfff;
  tb->flags= t->flags;
  tb->cFuncs = t->cElement & 0xffff;
  tb->cVars = (t->cElement >> 16) & 0xffff;
  tb->name = 类型信息取类型名 (&tl->ti2_typs, (uint32_t) (off * 大小 (sMSFT_TypeInfoBase)),
    TITYP_TYPINFO_NAMES, "");
  如果 (t->posguid != -1)
    tb->guid = 类型信息取类型名 (&tl->ti2_typs, (uint32_t) t->posguid, TITYP_GUIDS, "");
  如果 (t->docstringoffs != -1)
    tb->docstr = 类型信息取类型名 (&tl->ti2_typs, (uint32_t) t->docstringoffs, TITYP_STR, "");
  如果 (t->oCustData != -1)
    tb->custData = 类型信息取类型名 (&tl->ti2_typs, (uint32_t) t->oCustData,
      TITYP_CUSTOMDATA, "");
  tb->version = t->version;
  如果 (t->datatype1 != -1)
    {
      开关 (tb->kind)
      {
      情况 TKIND_COCLASS:
	tb->dataType =
	  类型信息取类型名 (&tl->ti2_typs, (uint32_t) t->datatype1, TITYP_REF, "");
	中断;
      情况 TKIND_MODULE:
	tb->dataType =
	  类型信息取类型名 (&tl->ti2_typs, (uint32_t) t->datatype1, TITYP_STR, "");
	中断;
      情况 TKIND_INTERFACE:
      情况 TKIND_DISPATCH:
	tb->dataType =
	  取类型引用 (&tl->ti2_typs, (uint32_t) t->datatype1,"");
	中断;
      默认:
	tb->dataType =
	  类型信息取VT或D引用 (&tl->ti2_typs, (uint32_t) t->datatype1, "", 0);
	中断;
      }
    }
  tb->tib = t;
  如果 (tb->cFuncs || tb->cVars)
  {
    sMSFT_memblob *b = (sMSFT_memblob *) &dsrc[t->memoffset];
    uint32_t *doff = (uint32_t *) &b->dta[b->size];
    uint32_t offs = 0;
    size_t cf = tb->cFuncs;
    size_t cv = tb->cVars;
    size_t idx = 0;
    tb->mem.count = cf + cv;
    tb->mem.items = (sTI2TypeBaseMemItem *)
      malloc ( 大小 (sTI2TypeBaseMemItem) * tb->mem.count);
    memset (tb->mem.items, 0, 大小 (sTI2TypeBaseMemItem) * tb->mem.count);
    当 (offs < b->size)
    {
      tb->mem.items[idx].mem = &b->dta[offs];
      如果 (cf > 0)
      {
	sMSFT_FuncParam *params;
	sMSFT_func *func;
	uint32_t oVars = 0, *pData, *pCustomData = NULL;

	func = (sMSFT_func *) &b->dta[offs];
	oVars = func->rlen - (func->nrArgs * 12);
	params = (sMSFT_FuncParam *) &b->dta[offs + oVars];
	pData = func->data;
	pCustomData = NULL;
	如果 (func->f.hasParamDefValue)
	  pCustomData = (uint32_t *) &b->dta[offs + oVars-func->nrArgs*4];
	tb->mem.items[idx].customData = pCustomData;
	tb->mem.items[idx].funcParam = params;
	tb->mem.items[idx].extData = doff;
	tb->mem.items[idx].max = tb->mem.count;
	tb->mem.items[idx].beFunc = 1;
	offs += func->rlen;
	--cf;
      }
      否则 如果 (cv > 0)
      {
	sMSFT_var *var = (sMSFT_var *) &b->dta[offs];
	offs += var->rlen;
	tb->mem.items[idx].extData = doff;
	tb->mem.items[idx].max = tb->mem.count;
      }
      否则
	abort ();
      doff++;
      idx++;
    }
  }
}

静态 空
更新配置 (sTI2TypLib *tl, 常量 字符 *orgfname)
{
  size_t no = tl->nr_typinfos;
  size_t i;
  字符 *tlbname;
  字符 *sec = NULL;

  添加库 (tl->name);
  sec = (字符 *) malloc (strlen (orgfname) + 5);
  /* Do we have a .tlb input file? If so add alias of name.  */
  strcpy (sec, orgfname);
  如果 (strrchr (sec, '.') != NULL)
    {
      如果 (strcmp (strrchr (sec, '.'), ".tlb") != 0)
        strcpy (strrchr (sec, '.'), ".tlb");
    }
  否则
    {
      strcat (sec, ".tlb");
    }
  添加库别名 (sec, tl->name);
  free (sec);

  /* We remove possibly old items.  */
  删除库条目 (tl->name);
  如果 (!no && tl->ti2_typs.buc[TITYP_NAME].count != 0
      && tl->ti2_typs.buc[TITYP_GUIDS].count != 0)
    返回;
  tlbname = (字符 *) malloc (strlen ("TypeD_") + 8 + 1);
  *tlbname = 0;

  循环 (i = 0;i < no; i++)
    {
      /* uint32_t mem = tl->ti2_typs.buc[TITYP_TYPINFO_NAMES].arr[i]->memid; */
      字符 *name = tl->ti2_typs.buc[TITYP_TYPINFO_NAMES].arr[i]->name;
      /* sprintf (tlbname, "TypeB_%x", mem); */
      sprintf (tlbname, "TypeB_%x", (无符号 整数) i);
      添加库条目 (tl->name, tlbname, name);

      如果 (tl->typb[i].guid)
        {
	  字符 *hp = strdup (tl->typb[i].guid + 1);
	  如果 (strrchr (hp, '\"') != NULL)
	    * strrchr (hp, '\"') = 0;
	  添加库条目 (tl->name, hp, name);
	  free (hp);
        }
      /*if (tl->typb[i].tib->NameOffset != -1)
	{
	  sprintf (tlbname, "Name_%x", tl->typb[i].tib->NameOffset);
	  genidl_add_lib_item (tl->name, tlbname, name);
	} */
    }
  free (tlbname);
}

静态 整数
打印版本 (FILE *fp, uint32_t version, 整数 befirst, 整数 befirstret, 常量 字符 *prefix)
{
  如果 (befirst == 0)
    fprintf (fp, ",\n%s  ", prefix);
  否则 如果 (befirst == -1)
    fprintf (fp, ", ");
  否则 如果 (befirstret == 0)
    fprintf (fp, "%s  ", prefix);
  fprintf (fp,"version(%d.%d)", version & 0xffff, (version>>16) & 0xffff);
  返回 befirstret;
}

静态 整数
打印标志串 (FILE *fp, 常量 字符 *attr, 整数 befirst, 整数 befirstret, 常量 字符 *prefix)
{
  如果 (befirst == 0)
    fprintf (fp, ",\n%s  ", prefix);
  否则 如果 (befirst == -1)
    fprintf (fp, ", ");
  否则 如果 (befirstret == 0)
    fprintf (fp, "%s  ", prefix);
  fprintf (fp, "%s", attr);
  返回 befirstret;
}

静态 整数
打印字符串 (FILE *fp, 常量 字符 *name, 常量 字符 *str, 整数 befirst, 整数 befirstret, 常量 字符 *prefix)
{
  如果 (befirst == 0)
    fprintf (fp, ",\n%s  ", prefix);
  否则 如果 (befirst == -1)
    fprintf (fp, ", ");
  否则 如果 (befirstret == 0)
    fprintf (fp, "%s  ", prefix);
  如果 (!str) str = "";
  如果 (*str != '"')
    fprintf (fp, "%s(\"%s\")", name, str);
  否则
    fprintf (fp, "%s(%s)", name, str);
  返回 befirstret;
}

静态 整数
打印UUID (FILE *fp, 字符 *str,整数 befirst,整数 befirstret, 常量 字符 *prefix)
{
  如果 (befirst == 0)
    fprintf (fp, ",\n%prefix  ", prefix);
  否则 如果 (befirst == -1)
    fprintf (fp, ", ");
  否则 如果 (befirstret == 0)
    fprintf (fp, "%s  ", prefix);
  如果 (!str || (str[0] == '"' && str[1]=='"'))
    fprintf (fp, "uuid(00000000-0000-0000-0000-000000000000)");
  否则 如果 (*str != '"')
    {
      fprintf (fp, "uuid(%s)", str);
    }
  否则
    {
      str++;
      fprintf (fp, "uuid(");
      当 (*str != 0 && *str != '"')
	{
	  fputc (*str,fp);
	  ++str;
	}
      fprintf (fp, ")");
    }
  返回 befirstret;
}

静态 常量 字符 *varflags[32] = {
  "readonly", "source", "bindable", "requestedit",
  "displaybind", "defaultbind", "hidden", "restricted",
  "defaultcollelem", "uidefault", "nonbrowsable", "replaceable",
  "immediatebind", "VARFLAG_2000","VARFLAG_4000","VARFLAG_8000",
  "VARFLAG_10000","VARFLAG_20000","VARFLAG_40000","VARFLAG_80000",
  "VARFLAG_100000","VARFLAG_200000","VARFLAG_400000","VARFLAG_800000",
  "VARFLAG_1000000","VARFLAG_2000000","VARFLAG_4000000","VARFLAG_8000000",
  "VARFLAG_10000000","VARFLAG_20000000","VARFLAG_40000000","VARFLAG_80000000"
};

静态 常量 字符 *funcflags[32] =
{
  "restricted", "source", "bindable", "requestedit",
  "displaybind", "defaultbind", "hidden", "uselasterror",
  "defaultcollelem", "uidefault", "nonbrowsable", "replaceable",
  "immediatebind", "FUNCFLAG_2000","FUNCFLAG_4000","FUNCFLAG_8000",
  "FUNCFLAG_10000","FUNCFLAG_20000","FUNCFLAG_40000","FUNCFLAG_80000",
  "FUNCFLAG_100000","FUNCFLAG_200000","FUNCFLAG_400000","FUNCFLAG_800000",
  "FUNCFLAG_1000000","FUNCFLAG_2000000","FUNCFLAG_4000000","FUNCFLAG_8000000",
  "FUNCFLAG_10000000","FUNCFLAG_20000000","FUNCFLAG_40000000","FUNCFLAG_80000000"
};

静态 常量 字符 *typb_flags[32] = {
  "appobject", "cancreate", "licensed", "predeclid",
  "hidden", "control", "dual", "nonextensible",
  "oleautomation", "restricted", "aggregatable", "replaceable",
  "dispatchable", "reversebind", "proxy", "TYPEFLAG_8000",
  "TYPEFLAG_10000","TYPEFLAG_20000","TYPEFLAG_40000","TYPEFLAG_80000",
  "TYPEFLAG_100000","TYPEFLAG_200000","TYPEFLAG_400000","TYPEFLAG_800000",
  "TYPEFLAG_1000000","TYPEFLAG_2000000","TYPEFLAG_4000000","TYPEFLAG_8000000",
  "TYPEFLAG_10000000","TYPEFLAG_20000000","TYPEFLAG_40000000","TYPEFLAG_80000000"
};

静态 常量 字符 *param_flags[32] = {
  "in", "out", "lcid", "retval",
  "opt", "\0hasdefault", "hascustomdata", "PARAMFLAG_80",
  "PARAMFLAG_100","PARAMFLAG_200","PARAMFLAG_400","PARAMFLAG_800",
  "PARAMFLAG_1000","PARAMFLAG_2000","PARAMFLAG_4000","PARAMFLAG_8000",
  "PARAMFLAG_10000","PARAMFLAG_20000","PARAMFLAG_40000","PARAMFLAG_80000",
  "PARAMFLAG_100000","PARAMFLAG_200000","PARAMFLAG_400000","PARAMFLAG_800000",
  "PARAMFLAG_1000000","PARAMFLAG_2000000","PARAMFLAG_4000000","PARAMFLAG_8000000",
  "PARAMFLAG_10000000","PARAMFLAG_20000000","PARAMFLAG_40000000","PARAMFLAG_80000000"
};

静态 空
打印参数标志 (FILE *fp, uint32_t aflags)
{
  整数 idx = 0, befirst = 1;
  如果 (!aflags || (aflags & ~PARAMFLAG_FHASDEFAULT)==0)
    返回;
  fprintf (fp, "[");
  当 (aflags != 0 && idx < 32)
  {
    如果 ((aflags & 1)!=0 && param_flags[idx][0] != 0)
    {
      fprintf (fp, "%s%s", befirst ? "" : " ", param_flags[idx]);
      befirst = 0;
    }
    aflags >>= 1;
    idx++;
  }
  fprintf (fp, "] ");
}

静态 空
打印类型库选项 (FILE *fp, sTI2TypLib *tl, sTI2TypeBase *tb, 常量 字符 *prefix, 常量 字符 *dllname)
{
  整数 befirst = 1;
  uint32_t flags = tb->flags, idx = 0;

  如果 (tl)
    befirst = 1;
  如果 (!tb)
    返回;
  如果 (tb->flags == 0 && tb->docstr == NULL && tb->guid == NULL
    && tb->version == 0 && dllname == NULL)
    返回;
  fprintf (fp, "%s[\n", prefix);
  如果 (tb->guid != NULL)
    befirst = 打印UUID (fp, tb->guid,befirst, 0, prefix);
  如果 (tb->version != 0)
    befirst = 打印版本 (fp, tb->version, befirst, 0, prefix);
  如果 (tb->docstr)
    befirst = 打印字符串 (fp, "helpstring", tb->docstr, befirst, 0, prefix);
  当 (flags != 0 && idx != 32)
  {
    如果 ((flags & 1) != 0 && typb_flags[idx][0] != 0)
      befirst = 打印标志串 (fp, typb_flags[idx], befirst, 0, prefix);
    flags >>= 1; idx++;
  }
  如果 (dllname)
    befirst = 打印字符串 (fp, "dllname", dllname, befirst, 0, prefix);
  如果 (befirst != 1)
    fprintf (fp, "\n");
  fprintf (fp, "%s]\n", prefix);
}

静态 空
类型库导入 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix)
{
  size_t i;
  sTITypsHash *th = &tl->ti2_typs.buc[TITYP_IMP];
  循环 (i = 0;i < th->count; i++)
    {
      fprintf (fp, "%simportlib(\"%s\");\n", prefix, th->arr[i]->name);
    }
  如果 (i != 0)
    fprintf (fp, "\n");
}

静态 字符 *创建守卫名 (常量 字符 *name, 常量 字符 *addition)
{
  字符 *r, *h;
  size_t len;
  如果 (!addition)
    addition = "";
  len = strlen (name) + strlen (addition) + 1 + strlen ("__");
  r = (字符 *) malloc (len);
  sprintf (r, "__%s%s", name, addition);
  h = r;
  当 (*h != 0)
    {
      如果 (*h >= 'a' && *h <= 'z')
      {
        h[0] -= 'a';
        h[0] += 'A';
      }
      否则 如果 (*h <= 0x20)
        *h = '_';
      h++;
    }
  返回 r;
}

静态 空
类型库前置声明 (FILE *fp, sTI2TypLib *tl, 整数 behdr)
{
  size_t i;
  字符 *guard = NULL;
  整数 befirst;
  befirst = 1;
  如果 (!behdr)
  {
    /*
    fprintf (fp, "/ * Typedef definitions of basic types.  * /\n"
      "typedef unsigned short USHORT;\n"
      "typedef signed short SHORT;\n"
      "typedef unsigned char UCHAR;\n"
      "typedef signed char CHAR;\n"
      "typedef unsigned int UINT;\n"
      "typedef signed int INT;\n"
      "typedef int WINBOOL;\n"
      "typedef struct _tagVARIANT VARIANT;\n"
      "typedef unsigned short *BSTR;\n"
      "typedef int SCODE;\n"
      "typedef struct _CY CY;\n");
    */
  }
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_INTERFACE)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "/* Interface forward declarations.  */\n");
	  befirst = 0;
	}
      如果 (behdr)
        guard = 创建守卫名 (tl->typb[i].name, "_FORWARDER_DEFINED");
      如果 (guard && *guard != 0)
        fprintf (fp, "#ifndef %s\n#define %s\n", guard, guard);
      fprintf (fp, "%s;\n", tl->typb[i].name);
      如果 (guard)
        {
	  如果 (*guard != 0)
	    fprintf (fp,"#endif /* %s */\n\n", guard);
	  free (guard);
	  guard = NULL;
        }
    }
  如果 (!befirst)
    fprintf (fp, "\n");
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      字符 *hn;
      如果 (tl->typb[i].kind != TKIND_RECORD)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "/* Structure forward declarations.  */\n");
	  befirst = 0;
	}
      如果 (behdr)
        guard = 创建守卫名 (tl->typb[i].name, "_FORWARDER_DEFINED");
      如果 (guard && *guard != 0)
        fprintf (fp, "#ifndef %s\n#define %s\n", guard, guard);
      如果 ((hn = strchr (tl->typb[i].name, ' ')) == NULL)
        hn = tl->typb[i].name;
      否则 hn++;
      fprintf (fp, "typedef %s %s;\n", tl->typb[i].name, hn);
      如果 (guard)
        {
	  如果 (*guard != 0)
	    fprintf (fp,"#endif /* %s */\n\n", guard);
	  free (guard);
	  guard = NULL;
        }
    }
  如果 (!befirst)
    fprintf (fp, "\n");
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      字符 *hn;
      如果 (tl->typb[i].kind != TKIND_UNION)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "/* Union record forward declarations.  */\n");
	  befirst = 0;
	}
      如果 (behdr)
        guard = 创建守卫名 (tl->typb[i].name, "_FORWARDER_DEFINED");
      如果 (guard && *guard != 0)
        fprintf (fp, "#ifndef %s\n#define %s\n", guard, guard);
      如果 ((hn = strchr (tl->typb[i].name, ' ')) == NULL)
        hn = tl->typb[i].name;
      否则 hn++;
      fprintf (fp, "typedef %s %s;\n", tl->typb[i].name, hn);
      如果 (guard)
        {
	  如果 (*guard != 0)
	    fprintf (fp,"#endif /* %s */\n\n", guard);
	  free (guard);
	  guard = NULL;
        }
    }
  如果 (!befirst)
    fprintf (fp, "\n");
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_DISPATCH)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "/* Dispatch record forward declarations.  */\n");
	  befirst = 0;
	}
      如果 (behdr)
        guard = 创建守卫名 (tl->typb[i].name, "_FORWARDER_DEFINED");
      如果 (guard && *guard != 0)
        fprintf (fp, "#ifndef %s\n#define %s\n", guard, guard);
      fprintf (fp, "%s;\n", tl->typb[i].name);
      如果 (guard)
        {
	  如果 (*guard != 0)
	    fprintf (fp,"#endif /* %s */\n\n", guard);
	  free (guard);
	  guard = NULL;
        }
    }
  如果 (!befirst)
    fprintf (fp, "\n");
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_COCLASS)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "/* Coclass record forward declarations.  */\n");
	  befirst = 0;
	}
      如果 (behdr)
        guard = 创建守卫名 (tl->typb[i].name, "_FORWARDER_DEFINED");
      如果 (guard && *guard != 0)
        fprintf (fp, "#ifndef %s\n#define %s\n", guard, guard);
      fprintf (fp, "%s;\n", tl->typb[i].name);
      如果 (guard)
        {
	  如果 (*guard != 0)
	    fprintf (fp,"#endif /* %s */\n\n", guard);
	  free (guard);
	  guard = NULL;
        }
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
类型库类型定义 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix, 整数 behdr)
{
  字符 *guard = NULL;
  size_t i;
  整数 befirst;
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_ALIAS)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "%s/* Type definitions.  */\n", prefix);
	  befirst = 0;
	}
      如果 (!behdr)
        打印类型库选项 (fp,tl, &tl->typb[i],prefix, NULL);
      如果 (behdr)
        guard = 创建守卫名 (tl->typb[i].name, "_TYPEDEF_DEFINED");
      如果 (guard && *guard != 0)
        fprintf (fp, "#ifndef %s\n#define %s\n", guard, guard);
      fprintf (fp, "%stypedef %s %s;\n", prefix,
	(tl->typb[i].dataType ? tl->typb[i].dataType : "<unknown>"),
	tl->typb[i].name);
      如果 (guard)
        {
	  如果 (*guard != 0)
	    fprintf (fp,"#endif /* %s */\n\n", guard);
	  free (guard);
	  guard = NULL;
        }
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
类型库枚举 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix, 整数 behdr)
{
  字符 *guard = NULL;
  size_t i;
  整数 befirst;
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_ENUM)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "%s/* Enumeration declarations.  */\n", prefix);
	  befirst = 0;
	}
      如果 (!behdr)
        打印类型库选项 (fp,tl, &tl->typb[i],prefix, NULL);
      如果 (behdr)
        guard = 创建守卫名 (tl->typb[i].name, "_DEFINED");
      如果 (guard && *guard != 0)
        fprintf (fp, "#ifndef %s\n#define %s\n", guard, guard);
      fprintf (fp, "%s%s\n", prefix, tl->typb[i].name);
      fprintf (fp, "%s{\n", prefix);
      打印枚举 (fp, tl, &tl->typb[i], prefix);
      fprintf (fp, "%s};\n", prefix);
      如果 (guard)
      {
	如果 (*guard != 0)
	  fprintf (fp, "#endif /* %s */\n\n", guard);
	  free (guard);
	  guard = NULL;
      }
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
类型库调度接口头 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix)
{
  size_t i;
  整数 befirst;
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_DISPATCH)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "%s/* Dispatch interface declarations.  */\n", prefix);
	  befirst = 0;
	}
      //print_typb_options (fp,tl, &tl->typb[i],prefix, NULL);
      fprintf (fp, "%s%s", prefix, tl->typb[i].name);
      如果 (tl->typb[i].dataType != NULL)
      {
	字符 *h = tl->typb[i].dataType;
	如果 (strchr (h, ' ')!=NULL)
	  h = strchr (h, ' ') + 1;
	fprintf (fp, " : %s", h);
      }
      fprintf (fp, "\n");
      fprintf (fp, "%s{\n", prefix);
      打印接口函数变量 (fp, tl, &tl->typb[i], prefix);
      fprintf (fp, "%s};\n", prefix);
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
类型库调度接口 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix)
{
  size_t i;
  整数 befirst;
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_DISPATCH)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "%s/* Dispatch interface declarations.  */\n", prefix);
	  befirst = 0;
	}
      打印类型库选项 (fp,tl, &tl->typb[i],prefix, NULL);
      fprintf (fp, "%s%s", prefix, tl->typb[i].name);
      如果 (tl->typb[i].dataType != NULL)
      {
	字符 *h = tl->typb[i].dataType;
	如果 (strchr (h, ' ')!=NULL)
	  h = strchr (h, ' ') + 1;
	fprintf (fp, " : %s", h);
      }
      fprintf (fp, "\n");
      fprintf (fp, "%s{\n", prefix);
      打印接口函数变量 (fp, tl, &tl->typb[i], prefix);
      fprintf (fp, "%s};\n", prefix);
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
类型库组件类头 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix, uint32_t tkind)
{
  size_t i;
  整数 befirst;
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != tkind)
	继续;
      如果 (befirst)
	{
	  如果 (tkind == TKIND_COCLASS)
	    fprintf (fp, "%s/* CoClass declarations.  */\n", prefix);
	  befirst = 0;
	}
      //print_typb_options (fp,tl,&tl->typb[i],prefix, NULL);
      fprintf (fp, "%s%s\n", prefix, tl->typb[i].name);
      fprintf (fp, "%s{\n", prefix);
      如果 (tl->typb[i].tib->datatype1 != -1)
      {
	整数 offset_ref = tl->typb[i].tib->datatype1;
	字符 *ifname;
	sTITyp *rtyp;
	做 {
	  rtyp = 类型信息取类型 (&tl->ti2_typs, (uint32_t) offset_ref, TITYP_REF);
	  ifname = 类型信息取类型名 (&tl->ti2_typs, (uint32_t) offset_ref, TITYP_REF, "");
	  offset_ref = (rtyp == NULL ? -1 : (整数) rtyp->refmem);
	  如果 (ifname)
	    fprintf (fp, "%s  %s;\n",prefix,ifname);
	} 当 (offset_ref != -1);

      }
      打印接口函数变量 (fp, tl, &tl->typb[i], prefix);
      fprintf (fp, "%s};\n", prefix);
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
类型库组件类 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix)
{
  size_t i;
  整数 befirst;
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_COCLASS)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "%s/* CoClass declarations.  */\n", prefix);
	  befirst = 0;
	}
      打印类型库选项 (fp,tl,&tl->typb[i],prefix, NULL);
      fprintf (fp, "%s%s\n", prefix, tl->typb[i].name);
      fprintf (fp, "%s{\n", prefix);
      如果 (tl->typb[i].tib->datatype1 != -1)
      {
	整数 offset_ref = tl->typb[i].tib->datatype1;
	字符 *ifname;
	sTITyp *rtyp;
	做 {
	  rtyp = 类型信息取类型 (&tl->ti2_typs, (uint32_t) offset_ref, TITYP_REF);
	  ifname = 类型信息取类型名 (&tl->ti2_typs, (uint32_t) offset_ref, TITYP_REF, "");
	  offset_ref = (rtyp == NULL ? -1 : (整数) rtyp->refmem);
	  如果 (ifname)
	    fprintf (fp, "%s  %s;\n",prefix,ifname);
	} 当 (offset_ref != -1);

      }
      打印接口函数变量 (fp, tl, &tl->typb[i], prefix);
      fprintf (fp, "%s};\n", prefix);
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
类型库结构 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix, 整数 behdr)
{
  字符 *guard = NULL;
  size_t i;
  整数 befirst;
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_RECORD && tl->typb[i].kind != TKIND_UNION)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "%s/* Structure/union declarations.  */\n", prefix);
	  befirst = 0;
	}
      如果 (!behdr)
        打印类型库选项 (fp,tl, &tl->typb[i],prefix, NULL);
      如果 (behdr)
        guard = 创建守卫名 (tl->typb[i].name, "_DEFINED");
      如果 (guard && *guard != 0)
        fprintf (fp, "#ifndef %s\n#define %s\n", guard, guard);
      fprintf (fp, "%s%s\n", prefix, tl->typb[i].name);
      fprintf (fp, "%s{\n", prefix);
      打印接口函数变量 (fp, tl, &tl->typb[i], prefix);
      fprintf (fp, "%s};\n", prefix);
      如果 (guard)
      {
	如果 (*guard != 0)
	  fprintf (fp, "#endif /* %s */\n\n", guard);
	  free (guard);
	  guard = NULL;
      }
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
类型库模块 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix)
{
  size_t i;
  整数 befirst;
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_MODULE)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "%s/* Module declarations.  */\n", prefix);
	  befirst = 0;
	}
      打印类型库选项 (fp,tl, &tl->typb[i],prefix, tl->typb[i].dataType);
      fprintf (fp, "%s%s", prefix, tl->typb[i].name);
      fprintf (fp, "\n");
      fprintf (fp, "%s{\n", prefix);
      打印接口函数变量 (fp, tl, &tl->typb[i], prefix);
      fprintf (fp, "%s};\n", prefix);
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
打印枚举 (FILE *fp, sTI2TypLib *tl, sTI2TypeBase *tb, 常量 字符 *prefix_)
{
  字符 *prefix;
  size_t i;
  如果 (!tl || !tb || (tb->cFuncs == 0 && tb->cVars == 0))
    返回;
  prefix = (字符 *) malloc (strlen (prefix_) + 3);
  memset (prefix,' ',strlen (prefix_) + 2);
  prefix[strlen (prefix_) + 2] = 0;

  循环 (i = 0;i < tb->mem.count; i++)
  {
    字符 *name = NULL;
    sTI2TypeBaseMemItem *mi = &tb->mem.items[i];

    name = 类型信息取类型名 (&tl->ti2_typs, mi->extData[mi->max], TITYP_NAME, "");
    如果 (mi->beFunc)
    {
      abort ();
    }
    否则
    {
      fprintf (fp, "%s%s = ", prefix, name);
      打印值 (fp, &tl->ti2_typs,mi->var->oValue);
      fprintf (fp, "%s\n", ((i+1) != tb->mem.count ? "," : ""));
    }
    如果 (name)
      free (name);
  }
  free (prefix);
}

静态 空
打印接口函数变量 (FILE *fp, sTI2TypLib *tl, sTI2TypeBase *tb, 常量 字符 *prefix_)
{
  uint32_t defid;
  字符 *prefix;
  size_t i;
  如果 (!tl || !tb || (tb->cFuncs == 0 && tb->cVars == 0))
    返回;
  prefix = (字符 *) malloc (strlen (prefix_) + 3);
  memset (prefix,' ',strlen (prefix_) + 2);
  prefix[strlen (prefix_) + 2] = 0;

  开关 (tb->kind)
  {
  情况 TKIND_UNION: 情况 TKIND_RECORD:
    defid = (uint32_t) 1073741824; 中断;
  默认:
    defid = 0xfefefefe; 中断;
  }

  循环 (i = 0;i < tb->mem.count; i++)
  {
    字符 *name = NULL;
    字符 *rtyp = NULL;
    uint32_t id;
    sTI2TypeBaseMemItem *mi = &tb->mem.items[i];

    name = 类型信息取类型名 (&tl->ti2_typs, mi->extData[mi->max], TITYP_NAME, "");
    id = mi->extData[0];
    如果 (mi->beFunc)
    {
      常量 字符 *val = "";
      printFuncOption (fp, mi->func->flags, id, defid, mi->func->f.funcKind, &val, prefix,
	mi->func->f.invokeKind);
      rtyp = 类型信息取VT或D引用 (&tl->ti2_typs, mi->func->datatype, "", 0);
      fprintf (fp, "%s%s%s %s %s (",
	prefix, val, rtyp, 取调用约定名(mi->func->f.callconv),
	name);
      如果 (mi->func->nrArgs == 0)
	fprintf (fp, "void);\n");
      否则
	{
	  uint16_t a;
	  fprintf (fp, "\n");
	  循环 (a = 0; a < mi->func->nrArgs;a++)
	  {
	    字符 *aname = NULL;
	    字符 *atyp = NULL;
	    如果 (mi->funcParam[a].oName != -1)
	      aname = 类型信息取类型名 (&tl->ti2_typs, mi->funcParam[a].oName, TITYP_NAME, "");
	    否则
	      {
	        /* We have to generate an name for this argument. */
	        aname = (字符 *) malloc (128);
	        sprintf (aname, "argNo%u", (uint32_t) a + 1);
	      }
	    atyp = 类型信息取VT或D引用 (&tl->ti2_typs, mi->funcParam[a].dataType, aname, 0);
	    fprintf (fp, "%s  ", prefix);
	    打印参数标志 (fp, mi->funcParam[a].flags);
	    fprintf (fp, "%s", atyp);
	    free (atyp);
	    free (aname);
	    如果 (mi->customData && (mi->funcParam[a].flags & PARAMFLAG_FHASDEFAULT) != 0)
	    {
	      fprintf (fp," = ");
	      打印值 (fp, &tl->ti2_typs,mi->customData[a]);
	    }
	    如果 ((a + 1) != mi->func->nrArgs)
	      fprintf (fp, ",");
	    fprintf (fp, "\n");
	  }
	  fprintf (fp, "%s);\n", prefix);
	}
    }
    否则
    {
      常量 字符 *val = "";
      printVarOption (fp, mi->var->flags, id, defid, mi->var->varKind, &val, prefix);
      rtyp = 类型信息取VT或D引用 (&tl->ti2_typs, mi->var->datatype, name, 0);
      fprintf (fp, "%s%s%s", prefix, val, rtyp);
      如果 ((tb->kind == TKIND_DISPATCH || tb->kind == TKIND_INTERFACE) && mi->var->oValue != 0)
      {
	fprintf (fp," = %d", mi->var->oValue);
      }
      否则 如果 (tb->kind != TKIND_RECORD && tb->kind != TKIND_UNION
        && !(tb->kind == TKIND_DISPATCH || tb->kind == TKIND_INTERFACE)
	&& (uint32_t) mi->var->oValue != (uint32_t) -1)
        {
	  fprintf (fp," = ");
	  打印值 (fp, &tl->ti2_typs,mi->var->oValue);
        }
      fprintf (fp, ";\n");
    }
    如果 (rtyp)
      free (rtyp);
    如果 (name)
      free (name);
    defid = id + 1;
  }
  free (prefix);
}

静态 空
类型库接口 (FILE *fp, sTI2TypLib *tl, 常量 字符 *prefix)
{
  size_t i;
  整数 befirst;
  befirst = 1;
  循环 (i=0;i<tl->nr_typinfos;i++)
    {
      如果 (tl->typb[i].kind != TKIND_INTERFACE)
	继续;
      如果 (befirst)
	{
	  fprintf (fp, "%s/* Interface declarations.  */\n", prefix);
	  befirst = 0;
	}
      打印类型库选项 (fp,tl, &tl->typb[i],prefix, NULL);
      fprintf (fp, "%s%s", prefix, tl->typb[i].name);
      如果 (tl->typb[i].dataType != NULL)
      {
	字符 *h = tl->typb[i].dataType;
	如果 (strchr (h, ' ')!=NULL)
	  h = strchr (h, ' ') + 1;
	fprintf (fp, " : %s", h);
      }
      fprintf (fp, "\n");
      fprintf (fp, "%s{\n", prefix);
      打印接口函数变量 (fp, tl, &tl->typb[i], prefix);
      fprintf (fp, "%s};\n", prefix);
    }
  如果 (!befirst)
    fprintf (fp, "\n");
}

静态 空
printVarOption (FILE *fp, uint32_t flags, uint32_t id, uint32_t defid,
		uint32_t varKind, 常量 字符 **varPrefix,
		常量 字符 *prefix)
{
  整数 befirst = 1,idx = 0;

  开关 (varKind) {
  情况 VARKIND_PERINSTANCE: 中断;
  情况 VARKIND_STATIC: *varPrefix = "static "; 中断;
  情况 VARKIND_CONST: *varPrefix = "CONST "; 中断;
  情况 VARKIND_DISPATCH: 中断;
  }
  如果 (id == defid && flags == 0)
    返回;
  fprintf (fp, "%s[", prefix);
  如果 (id != defid)
  {
    如果 (id < 0x100)
      fprintf (fp, "id(%u)", id);
    否则
      fprintf (fp, "id(0x%x)", id);
    befirst=0;
  }
  当 (flags != 0)
  {
    如果 ((flags & 1)!=0 && varflags[idx][0]!=0)
    {
      如果 (!befirst) fprintf (fp, ", ");
      befirst = 0;
      fprintf (fp, "%s", varflags[idx]);
    }
    flags >>=1; idx++;
  }
  fprintf (fp, "]\n");
}

静态 空
printFuncOption (FILE *fp, uint32_t flags, uint32_t id, uint32_t defid,
		 uint32_t funcKind, 常量 字符 **fctPrefix, 常量 字符 *prefix,
		 uint32_t invokeKind)
{
  整数 befirst = 1, idx = 0;
  常量 字符 *invoke = "";
  开关 (funcKind)
  {
  情况 FUNCTKIND_VIRTUAL: *fctPrefix = "virtual "; 中断;
  情况 FUNCTKIND_PUREVIRTUAL: 中断;
  情况 FUNCTKIND_NONVIRTUAL: 中断;
  情况 FUNCTKIND_STATIC: *fctPrefix = "static "; 中断;
  情况 FUNCTKIND_DISPATCH:
    中断;
  }
  开关 ((invokeKind & ~1))
  {
  情况 INVOKIND_FUNC: 中断;
  情况 INVOKIND_PROPERTYGET: invoke = "propget"; 中断;
  情况 INVOKIND_PROPERTYPUT: invoke = "propput"; 中断;
  情况 INVOKIND_PROPERTYGET | INVOKIND_PROPERTYPUT:
    invoke = "propgetput"; 中断;
  情况 INVOKIND_PROPERTYPUTREF:
    invoke = "propputref"; 中断;
  情况 INVOKIND_PROPERTYPUT | INVOKIND_PROPERTYPUTREF:
    invoke = "propputputref"; 中断;
  情况 INVOKIND_PROPERTYGET | INVOKIND_PROPERTYPUTREF:
    invoke = "propgetputref"; 中断;
  情况 INVOKIND_PROPERTYGET | INVOKIND_PROPERTYPUT | INVOKIND_PROPERTYPUTREF:
    invoke = "propgetputputref"; 中断;
  }
  如果 (id == defid && flags == 0 && invoke[0]==0)
    返回;
  fprintf (fp, "%s[", prefix);
  如果 (id != defid)
  {
    如果 (id < 0x100)
      fprintf (fp, "id(%u)", id);
    否则
      fprintf (fp, "id(0x%x)", id);
    befirst = 0;
  }
  如果 (invoke[0]!=0)
  {
    如果 (!befirst)
      fprintf (fp, ", ");
    fprintf (fp, "%s", invoke);
    befirst = 0;
  }
  当 (flags != 0)
  {
    如果 ((flags & 1) != 0 && funcflags[idx][0]!=0)
      {
	如果 (!befirst)
	  fprintf (fp, ", ");
	fprintf (fp, "%s", funcflags[idx]);
	befirst = 0;
      }
    flags >>=1; idx++;
  }
  fprintf (fp, "]\n");
}

空
类型库输出头 (FILE *fp, sTI2TypLib *tl, 常量 字符 *orgfname)
{
  //int befirst;
  如果 (!tl)
    返回;
  fprintf (fp, "/* Automated generated header file <%s>.\n"
    " * Generated by genidl tool (c) 2009-2016 Mingw-w64 project.\n"
    " */\n\n", (tl->name ? tl->name : "unknown"));
  更新配置 (tl, orgfname);
  类型库前置声明 (fp, tl, 1);
  类型库枚举 (fp, tl, "", 1);
  类型库结构 (fp, tl, "",1);
  类型库类型定义 (fp, tl, "", 1);
  如果 (0) 类型库组件类头 (fp, tl, "", TKIND_COCLASS);
  类型库调度接口头 (fp, tl, "");
}

空
类型库输出IDL (FILE *fp, sTI2TypLib *tl, 常量 字符 *orgfname)
{
  整数 befirst;
  如果 (!tl)
    返回;
  fprintf (fp, "/* Automated generated idl file <%s>.\n"
    " * Generated by genidl tool (c) 2009-2016 Mingw-w64 project.\n"
    " */\n\n", (tl->name ? tl->name : "unknown"));

  更新配置 (tl, orgfname);
  类型库前置声明 (fp, tl, 0);
  类型库枚举 (fp, tl, "", 0);
  类型库结构 (fp, tl, "", 0);
  类型库类型定义 (fp, tl, "", 0);
  fprintf (fp, "[\n");
  befirst = 1;
  如果 (tl->guid)
    befirst = 打印UUID (fp, tl->guid, befirst, 0, "");
  如果 (tl->version != 0)
    befirst = 打印版本 (fp, tl->version, befirst, 0, "");
  如果 (tl->helpstring)
    befirst = 打印字符串 (fp, "helpstring", tl->helpstring, befirst, 0, "");
  如果 (tl->helpfile)
    befirst = 打印字符串 (fp, "helpfile", tl->helpfile, befirst, 0, "");
  如果 (befirst != 1)
    fprintf (fp, "\n");
  fprintf (fp, "]\n");
  fprintf (fp, "library %s\n{\n", tl->name);
  类型库导入 (fp, tl, "  ");
  // coclass
  类型库组件类 (fp, tl, "   ");
  // dispinterface
  类型库调度接口 (fp, tl, "   ");
  fprintf (fp, "};\n\n");
  类型库接口 (fp, tl, "");
  类型库模块 (fp, tl, "");
}
