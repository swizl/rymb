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
#include <malloc.h>
#include <string.h>
#include <memory.h>

int32_t
类型信息初始化 (sTITyps *ptyp)
{
  如果 (!ptyp)
    返回 -1;
  memset (ptyp, 0, 大小 (sTITyps));
  返回 0;
}

int32_t
类型信息销毁全部 (sTITyps *ptyp)
{
  size_t i;
  int32_t j;
  如果 (!ptyp)
    返回 -1;
  循环 (j=0;j<TITYP_MAX;j++)
    {
      如果 (ptyp->buc[j].arr != NULL)
	{
	  循环 (i = 0; i < ptyp->buc[j].count; i++)
	    {
	      如果 (ptyp->buc[j].arr[i]->refstr)
		free (ptyp->buc[j].arr[i]->refstr);
	      如果 (ptyp->buc[j].arr[i]->poststr)
		free (ptyp->buc[j].arr[i]->poststr);
	      free (ptyp->buc[j].arr[i]);
	    }
	  free (ptyp->buc[j].arr);
	}
    }
  memset (ptyp, 0, 大小 (sTITyps));
  返回 0;
}

int32_t 类型信息添加 (sTITyps *ptyp, uint32_t memid, int32_t kind, int32_t refkind, uint32_t refmem,
		常量 字符 *refstr, 常量 字符 *name, 常量 字符 *poststr)
{
  sTITyp *t, **h;
  如果 (类型信息取类型 (ptyp, memid, kind) != NULL || kind >= TITYP_MAX)
    返回 -1;
  如果 (!name)
    name = "";
  如果 (!refstr)
    refstr="";
  如果 (!poststr)
    poststr = "";
  如果 (ptyp->buc[kind].count >= ptyp->buc[kind].max)
    {
      h = (sTITyp **) malloc (大小 (sTITyp *) * (ptyp->buc[kind].count + 32));
      如果 (ptyp->buc[kind].arr)
	{
	  memcpy (h, ptyp->buc[kind].arr, 大小 (sTITyp*) * ptyp->buc[kind].count);
	  free (ptyp->buc[kind].arr);
	}
      ptyp->buc[kind].arr = h;
      ptyp->buc[kind].max += 32;
    }
  t = (sTITyp *) malloc (大小 (sTITyp) + strlen (name));
  t->memid = memid;
  t->kind = kind;
  t->refkind = refkind;
  t->refmem = refmem;
  t->refstr = strdup (refstr);
  t->poststr = strdup (poststr);
  strcpy (t->name, name);
  ptyp->buc[kind].arr[ptyp->buc[kind].count] = t;
  ptyp->buc[kind].count += 1;
  返回 0;
}

sTITyp *
类型信息取类型 (sTITyps *ptyp, uint32_t memid, int32_t kind)
{
  size_t i;
  如果 (!ptyp || kind < 0 || kind >= TITYP_MAX)
    返回 NULL;
  循环 (i = 0; i < ptyp->buc[kind].count; i++)
    {
      如果 (ptyp->buc[kind].arr[i]->kind == kind && ptyp->buc[kind].arr[i]->memid == memid)
	返回 ptyp->buc[kind].arr[i];
    }
  返回 NULL;
}

静态 字符 *
类型信息连接 (常量 字符 *t, 常量 字符 *r)
{
  字符 *ret;
  size_t l;
  如果 (!t)
    t = "";
  如果 (!r)
    r = "";
  l = strlen (t) + strlen (r) +1;
  ret = (字符 *) malloc (l);
  strcpy (ret, t);
  strcat (ret, r);
  返回 ret;
}

静态 字符 *
类型信息连接并释放 (字符 *t, 常量 字符 *r)
{
  字符 *ret = 类型信息连接 (t, r);
  如果 (t)
    free (t);
  返回 ret;
}

静态 int32_t
结束引用 (常量 字符 *ret)
{
  如果 (!ret || *ret == 0)
    返回 1;
  ret += strlen (ret);
  如果 (ret[-1] == '&' || ret[-1] == '*' || ret[-1] == ']')
    返回 1;
  返回 0;
}


字符 *
类型信息取类型名 (sTITyps *ptyp, uint32_t memid, int32_t kind, 常量 字符 *varName)
{
  静态 常量 字符 *szKind[TITYP_MAX] = {
    "Name_", "Str_", "Guid_", "TypeB_", "TypeD_", "Arr_", "Ref_", "Imp_",
    "Unknown_", "CD_", "CDGuid_", "ImpR_"
  };
  sTITyp *t = 类型信息取类型 (ptyp, memid, kind);
  字符 s[128];
  字符 *ret;

  如果 (!t)
    {
      sprintf (s, "%s%x",szKind[kind],memid);
      ret = strdup (s);
    }
  否则 如果 (t->name[0] == 0)
    {
      ret = 类型信息取类型名 (ptyp, t->refmem, t->refkind, "");
    }
  否则
    ret = strdup (t->name);
  如果 (t && t->refstr != NULL && t->refstr[0] != 0)
    {
      如果 (!结束引用 (ret))
	ret = 类型信息连接并释放 (ret, " ");
      ret = 类型信息连接并释放 (ret, t->refstr);
    }
  如果 (varName != NULL && varName[0] != 0)
    {
      字符 *hl = strchr (ret, '[');
      字符 *ar = NULL;
      如果 (hl)
      {
	ar = strdup (hl);
	*hl = 0;
      }
      如果 (!结束引用 (ret))
	ret = 类型信息连接并释放 (ret, " ");
      ret = 类型信息连接并释放 (ret, varName);
      如果 (ar)
	{
	  ret = 类型信息连接并释放 (ret, ar);
	  free (ar);
	}
    }
  如果 (t && t->poststr != NULL && t->poststr[0] != 0)
    {
      如果 (!结束引用 (ret) && t->poststr[0] != '[')
	ret = 类型信息连接并释放 (ret, " ");
      ret = 类型信息连接并释放 (ret, t->poststr);
    }
  返回 ret;
}

int32_t
导入名称 (sTITyps *nptr, 无符号 字符 *dta, uint32_t len)
{
  结构体 sMSFTNamePrologue {
    int32_t res1;
    int32_t res2;
#ifdef __GNUC__
    __extension__
#endif
    联合体 {
      无符号 字符 v[4];
      uint16_t us[2];
    };
  };
#ifdef __GNUC__
  __extension__
#endif
  联合体 {
    无符号 字符 *dta;
    结构体 sMSFTNamePrologue *p;
  } v;
  uint32_t off = 0;

  如果 (!len)
    返回 0;
  当 ((off + 12) <= len)
    {
      uint32_t memid = off;
      无符号 字符 l;
      字符 *name;
      v.dta = &dta[off];
      l = v.p->v[0];

      name = (字符 *) malloc (l + 1);
      如果 (!name)
	返回 -1;
      如果 (l != 0)
	memcpy (name, &dta[off + 12], l);
      name[l] = 0;

      如果 (类型信息添加 (nptr,memid,TITYP_NAME, 0,0,"", name, "") < 0)
	返回 -1;
      free (name);
      off = (12 + off + (uint32_t) l + 3) & ~3;
    }
  返回 0;
}

int32_t
导入字符串 (sTITyps *sptr, 无符号 字符 *dta, uint32_t len)
{
  uint32_t off = 0;
  联合体 {
    无符号 字符 *dta;
    无符号 短整型 *len;
  } v;

  如果 (!len)
    返回 0;

  当 ((off + 2) <= len)
  {
    字符 *h;
    v.dta = &dta[off];
    h = (字符 *) malloc (v.len[0] + 1);
    memcpy (h, &dta[off + 2], v.len[0]);
    h[v.len[0]]=0;
    如果 (类型信息添加 (sptr, off, TITYP_STR, 0, 0, "", h, "") < 0)
      返回 -1;
    free (h);
    off += 2 + (uint32_t) v.len[0];
    off = (off + 3) & ~3;
  }
  返回 0;
}

int32_t
导入GUID (sTITyps *gptr, 无符号 字符 *dta, uint32_t length)
{
  结构体 sGuidTab {
    uint32_t data1;
    uint16_t data2[2];
    无符号 字符 data3[8];
    int32_t res1;
    int32_t res2; /* Forwarder GUID */
  };

  字符 str[260];
  uint32_t off = 0;
  联合体 {
    无符号 字符 *d;
    结构体 sGuidTab *g;
  } v;
  如果 (!length)
    返回 -1;
  当 ((off + 24) <= length)
    {
      v.d = &dta[off];
      sprintf (str ,"\"%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X\"",
	v.g->data1, v.g->data2[0], v.g->data2[1],
	v.g->data3[0],v.g->data3[1],v.g->data3[2],v.g->data3[3],
	v.g->data3[4],v.g->data3[5],v.g->data3[6],v.g->data3[7]);
      类型信息添加 (gptr, (uint32_t) off, TITYP_GUIDS, 0, 0, "", str, "");
      off += 24;
    }
  返回 0;
}

int32_t
导入类型信息名 (sTITyps *tptr, 无符号 字符 *dta, uint32_t length)
{
  字符 name_unk[32];
  字符 prefix_unk[32];
  字符 *h;
  字符 *name;
  常量 字符 *prefix;
  sMSFT_TypeInfoBase *t = (sMSFT_TypeInfoBase *) dta;
  int32_t i;
  int32_t free_name;
  uint32_t off = 0;

  如果 (!length)
    返回 0;
  i = 0;
  当 ((off + 大小 (sMSFT_TypeInfoBase)) <= length)
  {
    free_name = 1;
    name = 类型信息取类型名 (tptr, (uint32_t) t[i].NameOffset, TITYP_NAME,"");
    prefix = "";
    如果 (!name)
    {
      free_name = 0;
      sprintf (name_unk,"Name_%0x", t[i].NameOffset);
      name = &name_unk[0];
    }
    开关 (t[i].typekind & 0xf)
    {
    情况 TKIND_ENUM: prefix = "enum "; 中断;
    情况 TKIND_RECORD: prefix = "struct "; 中断;
    情况 TKIND_MODULE: prefix = "module "; 中断;
    情况 TKIND_INTERFACE: prefix = "interface "; 中断;
    情况 TKIND_DISPATCH: prefix = "dispinterface "; 中断;
    情况 TKIND_COCLASS: prefix = "coclass "; 中断;
    情况 TKIND_ALIAS: 中断;
    情况 TKIND_UNION: prefix = "union "; 中断;
    默认:
      prefix = &prefix_unk[0];
      sprintf (prefix_unk, "TK_%u ", t[i].typekind&0xf);
      中断;
    }
    h = (字符 *) malloc (strlen (prefix) + strlen (name) + 1);
    sprintf (h, "%s%s", prefix, name);
    类型信息添加 (tptr, (uint32_t) off, TITYP_TYPINFO_NAMES, 0,0, "", h, "");
    free (h);
    如果 (free_name)
      free (name);
    off += 大小 (sMSFT_TypeInfoBase);
    i++;
  }
  返回 0;
}

字符 *
取类型引用 (sTITyps *dptr, uint32_t off, 常量 字符 *var)
{
  如果 (off == (uint32_t) -1)
    返回 NULL;
  如果 ((off&1) != 0)
    返回 类型信息取类型名 (dptr, off & ~1U,TITYP_IMPREF, var);
  返回 类型信息取类型名 (dptr, off, TITYP_TYPINFO_NAMES, var);
}

int32_t
导入类型描述 (sTITyps *dptr, 无符号 字符 *dta, uint32_t len)
{
  sMSFT_TypeDesc *p;
  uint32_t off = 0;
  如果 (!len)
    返回 -1;
  当 ((off + 7) < len)
  {
    p = (sMSFT_TypeDesc *) &dta[off];
    
    开关 ((p->kind))
    {
    情况 26: /* VT_PTR */
      如果 ((p->vt & 0x80000000) != 0)
        {
	  常量 字符 *name;
	  name = 解码VT名称 (((uint32_t) (p->vt)) & 0xffff);
	  类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF, TITYP_UNKNOWN,
	      (uint32_t) p->oArrayD & 0xffff,
	      ((p->flag & 0x7fff) != 0x7ffe ? "*" : ""), &name[0], "");
        }
      否则
        {
	  如果 ((p->oTypeB & 1) != 0)
	    类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF,
	      TITYP_IMPREF, (uint32_t) p->oTypeB & 0xfffffffe,
	      ((p->flag & 0x7fff) != 0x7ffe ? "*" : ""), "", "");
	  否则
	    类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF,
	      TITYP_DEREF, (uint32_t) p->oTypeB,
	      ((p->flag & 0x7fff) != 0x7ffe ? "*" : ""), "", "");
        }
      中断;
    情况 27: /* SAFEARRAY */
      如果 ((p->vt & 0x80000000) != 0)
        {
	  常量 字符 *name;
	  name = 解码VT名称 (((uint32_t) (p->vt)) & 0xffff);
	  类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF, TITYP_UNKNOWN,
	      (uint32_t) p->oArrayD  & 0xffff,
	      "", &name[0], ((p->flag & 0x7fff) != 0x7ffe ? "[]" : ""));
        }
      否则
        {
	  如果 ((p->oTypeB & 1) != 0)
	    类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF,
	      TITYP_IMPREF, (uint32_t) p->oTypeB & 0xfffffffe,
	      "", "", ((p->flag & 0x7fff) != 0x7ffe ? "[]" : ""));
	  否则
	    类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF,
	      TITYP_DEREF, (uint32_t) p->oTypeB,
	      "", "", ((p->flag & 0x7fff) != 0x7ffe ? "[]" : ""));
        }
      中断;
    情况 28: /* VT_CARRAY */
	类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF, TITYP_ARRAY,
	  (uint32_t) p->oArrayD & 0xffff, "", "", "");
	中断;
    情况 29: /* VT_USERDEFINED */
      如果 ((p->vt & 0x80000000) != 0)
        {
	  常量 字符 *name;
	  name = 解码VT名称 (((uint32_t) (p->vt)) & 0xffff);
	  类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF, TITYP_UNKNOWN,
	      (uint32_t) p->oArrayD  & 0xffff,
	      "", &name[0], "");
        }
      否则
        {
	  如果 ((p->oTypeB & 1) != 0)
	    类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF,
	      TITYP_IMPREF, (uint32_t) p->oTypeB & 0xfffffffe,
	      "", "", "");
	  否则
	    类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF,
	      TITYP_TYPINFO_NAMES, (uint32_t) p->oTypeB,
	      "", "", "");
        }
      中断;
    默认:
      {
	常量 字符 *name;
	常量 字符 *prefix = "";
	name = 解码VT名称 (((uint32_t) (p->vt)) & 0xffff);
	如果 ((p->flag & 0xf000) == 0x4000)
	  prefix = "*";
	类型信息添加 (dptr, (uint32_t) off, TITYP_DEREF, TITYP_UNKNOWN,
	    (uint32_t) p->oArrayD, prefix, &name[0], "");
      }
      中断;
    }
    off += 8;
  }
  返回 0;
}

int32_t
导入自定义数据 (sTITyps *dptr, 无符号 字符 *dta, uint32_t length)
{
  sMSFT_CustomData *p;
  uint32_t off = 0;
  如果 (!length)
    返回 0;
  当 (off < length)
  {
    uint32_t soff = off;
    字符 *s;
    s = NULL;
    p = (sMSFT_CustomData *) &dta[off];
    off += 取VT数据 (dptr, p->vt, p->dta, &s);
    类型信息添加 (dptr,soff,TITYP_CUSTOMDATA,0,0,"",s,"");
    如果(s) free (s);
    off = (off + 3) & ~3;
    //fprintf (fp, "\n");
  }
  返回 0;
}

size_t
取VT数据 (sTITyps *dptr, uint32_t vt, 无符号 字符 *dta, 字符 **ret)
{
  字符 s[4096];
  size_t b, l, sz;
  如果 (dptr)
    sz = 0;
  l = 取VT大小 (vt, dta,&b);
  dta += b - 2;
  如果 (l == 0xffffffff)
    {
      如果 (vt == 8)
        sprintf (s, "L\"\"");
      否则 {
        fprintf (stderr, "vt: 0x%x with size of -1!!!\n", vt);
        sprintf (s, "vt:0x%x_zero", vt);
      }
      如果 (ret)
        *ret = strdup (s);
      返回 b;
    }
  sz = l;
  s[0] = 0;

  开关 (vt) {
  情况 16: /* VT_I1 */ sprintf (s,"(char) %d", *((字符 *) dta)); 中断;
  情况 17: /* VT_UI1 */ sprintf (s,"(unsigned char) %u", *((无符号 字符 *) dta)); 中断;
  情况 18: /* VT_UI2 */ sprintf (s,"(USHORT) %u", *((uint16_t *) dta)); 中断;
  情况 23: /* VT_UINT */
  情况 19: /* VT_UI4 */ sprintf (s,"(UINT) %uU", *((uint32_t *) dta)); 中断;
  情况 20: /* VT_I8 */
#ifdef _WIN32
    sprintf (s,"(LONGLONG) %I64dLL", *((int64_t *) dta)); 中断;
#else
    sprintf (s,"(LONGLONG) %lldLL", *((int64_t *) dta)); 中断;
#endif
  情况 21: /* VT_UI8 */
#ifdef _WIN32
  sprintf (s,"(ULONGLONG) %I64uULL", *((uint64_t *) dta)); 中断;
#else
  sprintf (s,"(ULONGLONG) %lluULL", *((uint64_t *) dta)); 中断;
#endif
  情况 10: /* VT_ERROR */ sprintf (s, " = (SCODE) %dL", *((int32_t *) dta)); 中断;
  情况 11: /* VT_BOOL */ sprintf (s,"(WINBOOL) %d", *((int16_t *) dta)); 中断;
  情况 2: /* VT_I2 */ sprintf (s,"(short) %d", *((int16_t *) dta)); 中断;
  情况 22: /* VT_INT */
  情况 3: /* VT_I4 */ sprintf (s,"(int) %d", *((int32_t *) dta)); 中断;
  情况 4: /* VT_R4 */ sprintf (s,"(float) %f", *((浮点 *) dta)); 中断;
  情况 5: /* VT_R8 */ sprintf (s,"(double) %g", *((双精度 *) dta)); 中断;
  情况 6: /* VT_CY */
#ifdef _WIN32
    sprintf (s,"(CY) %I64dLL", *((int64_t *) dta)); 中断;
#else
    sprintf (s,"(CY) %lldLL", *((int64_t *) dta)); 中断;
#endif
  情况 8: /* VT_BSTR */
    sprintf (s,"L\"");
    当 (sz>0 && sz < 4094)
    {
      如果 (strlen (s) >= 4080)
        {
          fprintf (stderr, "String too big (%lu)\n", (无符号 长整型) l);
          中断;
        }
      如果 (*dta >= 0x20 && *dta <= 0x7f)
	sprintf (&s[strlen(s)], "%c", *dta);
      否则
	sprintf (&s[strlen(s)],"\\%03o", *dta);
      dta++; --sz;
    }
    sprintf (&s[strlen(s)],"\"");
    中断;
  情况 25: /* VT_HRESULT */
  情况 26: /* VT_PTR */
     sprintf (s,"(HRESULT) 0x%x", *((int32_t *) dta)); 中断;
  默认:
    sprintf (s, "(%s) with %u size", 解码VT名称 (vt), (uint32_t) l);
    中断;
  }
  如果 (ret)
    *ret = strdup (s);
  返回 l + b;
}

size_t
取VT大小 (uint32_t vt, 无符号 字符 *dta, size_t *basesz)
{
  size_t ret = 0;
  size_t bsz = 2;

  开关 (vt&0xfff) {
  情况 0: /* VT_EMPTY */ 中断;
  情况 1: /* VT_NULL */ 中断;
  情况 2: /* VT_I2 */ ret = 2; 中断;
  情况 3: /* VT_I4 */ ret = 4; 中断;
  情况 4: /* VT_R4 */ ret = 4; 中断;
  情况 5: /* VT_R8 */ ret = 8; 中断;
  情况 6: /* VT_CY */ ret = 16; 中断;
  情况 7: /* VT_DATE */ ret = 16; 中断;
  情况 8: /* VT_BSTR */ ret = 0; bsz += 4; 中断;
  情况 9: /* VT_DISPATCH */ ret = 4; 中断;
  情况 10: /* VT_ERROR */ ret = 4; 中断;
  情况 11: /* VT_BOOL */ ret = 2; 中断;
  情况 12: /* VT_VARIANT */ ret = 0; 中断;
  情况 13: /* VT_UNKNOWN */ ret = 4; 中断;
  情况 14: /* VT_DECIMAL */ ret = 16; 中断;
  情况 16: /* VT_I1 */ ret = 1; 中断;
  情况 17: /* VT_UI1 */ ret = 1; 中断;
  情况 18: /* VT_UI2 */ ret = 2; 中断;
  情况 19: /* VT_UI4 */ ret = 4; 中断;
  情况 20: /* VT_I8 */ ret = 8; 中断;
  情况 21: /* VT_UI8 */ ret = 8; 中断;
  情况 22: /* VT_INT */ ret = 4; 中断;
  情况 23: /* VT_UINT */ ret = 4; 中断;
  情况 24: /* VT_VOID */ ret = 0; 中断;
  情况 25: /* VT_HRESULT */ ret = 4; 中断;
  情况 26: /* VT_PTR */ ret = 4; 中断;
  情况 27: /* VT_SAFEARRAY */ ret = 0; bsz+=4; 中断;
  情况 28: /* VT_CARRAY */ ret = 0; bsz+=4; 中断;
  情况 29: /* VT_USERDEFINED */ ret = 0; bsz+=4; 中断;
  情况 30: /* VT_LPSTR */ ret = 4; 中断;
  情况 31: /* VT_LPWSTR */ ret = 4; 中断;
  情况 36: /* VT_RECORD */  ret = 0; bsz+=4; 中断;
  情况 37: /* VT_INT_PTR */ ret = 4; 中断;
  情况 38: /* VT_UINT_PTR */ ret = 4; 中断;
  情况 64: /* VT_FILETIME */ ret = 8; 中断;
  情况 65: /* VT_BLOB */  ret = 0; bsz+=4; 中断;
  情况 66: /* VT_STREAM */  ret = 0; bsz+=4; 中断;
  情况 67: /* VT_STORAGE */  ret = 0; bsz+=4; 中断;
  情况 68: /* VT_STREAMED_OBJECT */  ret = 0; bsz+=4; 中断;
  情况 69: /* VT_STORED_OBJECT */  ret = 0; bsz+=4; 中断;
  情况 70: /* VT_BLOB_OBJECT */  ret = 0; bsz+=4; 中断;
  情况 71: /* VT_CF*/ ret = 0; bsz+=4; 中断;
  情况 72: /* VT_CLSID */ ret = 0; bsz+=4; 中断;
  情况 73: /* VT_VERSIONED_STREAM */ ret = 0; bsz+=4; 中断;
  情况  0xfff: /* VT_BSTR_BLOB */ ret = 0; bsz+=4; 中断;
  默认:
    ret = 0; 中断;
    中断;
  }
  如果 (bsz>2)
  {
    ret = *((uint32_t *) dta);
  }
  如果 (basesz)
    *basesz = bsz;
  返回 ret;
}

常量 字符 *
解码VT名称 (uint16_t vt)
{
  静态 字符 str[128];
  常量 字符 *name = "???";

  开关 ((vt&0xfff))
  {
  情况 0: /* VT_EMPTY */ name = "EMPTY"; 中断;
  情况 1: /* VT_NULL */ name = "NULL"; 中断;
  情况 2: /* VT_I2 */ name = "short"; 中断;
  情况 3: /* VT_I4 */ name = "long"; 中断;
  情况 4: /* VT_R4 */ name = "float"; 中断;
  情况 5: /* VT_R8 */ name = "double"; 中断;
  情况 6: /* VT_CY */ name = "CY"; 中断;
  情况 7: /* VT_DATE */ name = "DATE"; 中断;
  情况 8: /* VT_BSTR */ name = "BSTR"; 中断;
  情况 9: /* VT_DISPATCH */ name = "IDispatch *"; 中断;
  情况 10: /* VT_ERROR */ name = "SCODE"; 中断;
  情况 11: /* VT_BOOL */ name = "WINBOOL"; 中断;
  情况 12: /* VT_VARIANT */ name = "VARIANT"; 中断;
  情况 13: /* VT_UNKNOWN */ name = "IUnknown *"; 中断;
  情况 14: /* VT_DECIMAL */ name = "DECIMAL"; 中断;
  情况 16: /* VT_I1 */ name = "CHAR"; 中断;
  情况 17: /* VT_UI1 */ name = "UCHAR"; 中断;
  情况 18: /* VT_UI2 */ name = "USHORT"; 中断;
  情况 19: /* VT_UI4 */ name = "UINT"; 中断;
  情况 20: /* VT_I8 */ name = "LONGLONG"; 中断;
  情况 21: /* VT_UI8 */ name = "ULONGLONG"; 中断;
  情况 22: /* VT_INT */ name = "int"; 中断;
  情况 23: /* VT_UINT */ name = "unsigned int"; 中断;
  情况 24: /* VT_VOID */ name = "void"; 中断;
  情况 25: /* VT_HRESULT */ name = "HRESULT"; 中断;
  情况 26: /* VT_PTR */ name = "PTR"; 中断;
  情况 27: /* VT_SAFEARRAY */ name = "SAFEARRAY"; 中断;
  情况 28: /* VT_CARRAY */ name = "CARRAY"; 中断;
  情况 29: /* VT_USERDEFINED */ name = "USERDEFINED"; 中断;
  情况 30: /* VT_LPSTR */ name = "LPSTR"; 中断;
  情况 31: /* VT_LPWSTR */ name = "LPWSTR"; 中断;
  情况 36: /* VT_RECORD */ name = "RECORD"; 中断;
  情况 37: /* VT_INT_PTR */ name = "INT_PTR"; 中断;
  情况 38: /* VT_UINT_PTR */ name = "UINT_PTR"; 中断;
  情况 64: /* VT_FILETIME */ name = "FILETIME"; 中断;
  情况 65: /* VT_BLOB */ name = "BLOB"; 中断;
  情况 66: /* VT_STREAM */ name = "STREAM"; 中断;
  情况 67: /* VT_STORAGE */ name = "STORAGE"; 中断;
  情况 68: /* VT_STREAMED_OBJECT */ name = "STREAMED_OBJECT"; 中断;
  情况 69: /* VT_STORED_OBJECT */ name = "STORED_OBJECT"; 中断;
  情况 70: /* VT_BLOB_OBJECT */ name = "BLOB_OBJECT"; 中断;
  情况 71: /* VT_CF*/ name = "CF"; 中断;
  情况 72: /* VT_CLSID */ name = "CLSID"; 中断;
  情况 73: /* VT_VERSIONED_STREAM */ name = "VERSIONED_STREAM"; 中断;
  情况  0xfff: /* VT_BSTR_BLOB */ name = "BSTR_BLOB"; 中断;
  默认:
    sprintf (str, "VT_%08x", vt & 0xfff);
    name = &str[0];
    中断;
  }
  如果 ((vt & 0xf000) == 0x4000)
    strcat (str, " *");
  返回 name;
}

字符 *
类型信息取VT或D引用 (sTITyps *ptyp,uint32_t vt, 常量 字符 *varName, 整数 beBase)
{
  字符 *name;
  如果 ((vt & 0x80000000)!=0)
  {
    name = strdup (解码VT名称 (vt));
    如果 (varName != NULL && varName[0] != 0)
    {
      name = 类型信息连接并释放 (name, " ");
      name = 类型信息连接并释放 (name, varName);
    }
  }
  否则 如果 ((vt&1)!=0)
    name = 类型信息取类型名 (ptyp, vt & ~1, TITYP_IMPREF, varName);
  否则 如果 ((vt&3)!=0)
    name = 类型信息取类型名 (ptyp, vt, TITYP_UNKNOWN, varName);
  否则
  {
    如果 (!beBase)
      name = 类型信息取类型名 (ptyp, vt, TITYP_DEREF, varName);
    否则
      name = 类型信息取类型名 (ptyp, vt, TITYP_TYPINFO_NAMES, varName);
  }
  返回 name;
}

int32_t
导入库列表 (sTITyps *iptr, 无符号 字符 *dta, uint32_t len)
{
  sMSFT_ImpFiles *p;
  uint32_t off = 0;
  如果 (!len)
    返回 0;
  当 ((off + 13) < len)
  {
    字符 *h;
    无符号 短整型 l;
    p = (sMSFT_ImpFiles *) &dta[off];
    l = (p->flag >> 2);
    h = (字符 *) malloc (l + 1);
    memcpy (h, &dta[off + 14], l);
    h[l] = 0;
    字符串转小写 (h);
    类型信息添加 (iptr, (uint32_t) off, TITYP_IMP, 0,0,"",h,"");
    off = (off + 14 + l + 3) & ~3;
  }
  返回 0;
}

int32_t
导入引用 (sTITyps *gptr, 无符号 字符 *dta, uint32_t len)
{
  sMSFT_RefTab *p;
  uint32_t off = 0;
  如果 (!len)
    返回 0;
  当 ((off + 15) < len)
    {
      字符 *h;
      p = (sMSFT_RefTab *) & dta[off];
      h = 取类型引用 (gptr, (uint32_t) p->oData1, "");
      类型信息添加 (gptr, (uint32_t) off, TITYP_REF, p->data2, p->oNextRef,"",h,"");
      free (h);
      off += 大小 (sMSFT_RefTab);
    }
  返回 0;
}

int32_t
导入数组 (sTITyps *gptr, 无符号 字符 *dta, uint32_t len)
{
  字符 postfix[256];
  uint32_t off = 0;
  sMSFT_ArrayDesc *p;
  如果 (!len)
    返回 0;
  当 ((off + 7) < len)
  {
    uint32_t num_dims;
    uint32_t size;
    字符 *name = NULL;
    uint32_t i;
    p = (sMSFT_ArrayDesc *) &dta[off];
    如果 ((p->vt & 0x80000000) != 0)
      name = strdup (解码VT名称 (p->vt));
    num_dims = p->count;
    size = p->size;
    如果 (!size)
      size = (num_dims * 2 * 4);
    postfix[0] = 0;
    循环 (i=0;i < num_dims; i++)
    {
      sprintf (&postfix[strlen (postfix)], "[%u]", p->vt_offset[i*2]);
    }
    类型信息添加 (gptr, (uint32_t) off, TITYP_ARRAY, TITYP_DEREF, (uint32_t) p->vt,"",
      (name ? name : ""), postfix);
    off += 8 + size;
    off +=3; off &= ~3;
  }
  返回 0;
}

int32_t
导入引用项 (sTITyps *gptr, 无符号 字符 *dta, uint32_t length)
{
  MSFT_ImpInfo *p;
  uint32_t off = 0;
  字符 *idstr;
  字符 *iname;
  如果 (!length)
    返回 0;
  当 ((off + 11) < length)
  {
    常量 字符 *str;
    字符 s[128];
    p = (MSFT_ImpInfo *) &dta[off];
    iname = 类型信息取类型名 (gptr, (uint32_t) p->oImpFile, TITYP_IMP, "");
    
    如果 ((p->flags & 1) == 0)
      {
	sprintf (s, "TypeB_%x", p->oGuid);
      }
    否则
      {
	字符 *ni = 类型信息取类型名 (gptr, (uint32_t) p->oGuid & ~1, TITYP_GUIDS, "");
	如果 (ni)
	  {
	    strcpy (s, ni + 1);
	    如果 (strrchr (s, '\"') != NULL)
	      *strrchr (s, '\"')=0;
	    free (ni);
	  }
	否则
	 sprintf (s, "Guid_%x", p->oGuid);
      }
    str = 查找类型 (iname, &s[0]);
    /*if (!str)
      {
	 sprintf (s, "Name_%x", p->oGuid);
	 str = genidl_find_type (iname, &s[0]);
      }*/
    如果 (str)
      {
	类型信息添加 (gptr, (uint32_t) off, TITYP_IMPREF, 0,0, "", str, "");
      }
    否则
      {
        idstr = (字符 *) malloc (strlen (s) + strlen (iname) + 2 + 10);
        sprintf (idstr, "%s_%s_%02x_%x", iname, s, p->flags, p->tkind);
	fprintf (stderr, "Type %s count: 0x%x tkind:0x%x not found\n", idstr, p->count, p->tkind);
        类型信息添加 (gptr, (uint32_t) off, TITYP_IMPREF, 0,0, "", idstr, "");  
        free (idstr);
      }
    如果 (iname)
      free (iname);
    off += 12;
  }
  返回 0;
}

int32_t
导入自定义数据GUID (sTITyps *gptr, 无符号 字符 *dta, uint32_t len)
{
  如果 (gptr || dta || len)
    返回 0;
  返回 0;
}
