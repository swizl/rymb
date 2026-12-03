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
#include <inttypes.h>
#include "genidl_cfg.h"
#include "genidl_typeinfo.h"
#include "genidl_typinfo.h"

空 转储十六进制浮点 (FILE *fp,size_t off, 常量 无符号 字符 *dta, size_t len);
空 转储十进制浮点 (FILE *fp, 常量 无符号 字符 *dta, size_t len, 常量 字符 *prefix);
空 打印前缀 (FILE *fp, 常量 字符 *name, int32_t val);
空 打印前缀2 (FILE *fp, 常量 字符 *name, int32_t val);

uint32_t 打印VT (FILE *fp, uint32_t vt, 无符号 字符 *dta);
空 打印VT数据 (FILE * fp,uint32_t vt,无符号 字符 *dta, uint32_t sz);
常量 字符 *取函数种类名 (int32_t fkind);
常量 字符 *取调用种类名 (int32_t ikind);
常量 字符 *取参数标志名 (uint32_t pflag);
常量 字符 *取类型种类名 (uint32_t tkind);
空 打印变量标志 (FILE *fp, uint32_t flags);
空 打印函数标志 (FILE *fp, uint32_t flags);
空 打印类型标志 (FILE *fp, uint32_t flags);

静态 空
转储内存信息 (FILE *fp, 无符号 字符 *dta,uint32_t cVar, uint32_t cFunc,uint32_t tkind);

静态 常量 字符 *取VT类型名 (uint32_t vt, uint32_t *dataSize);
静态 空 转储内存 (FILE *fp, 无符号 字符 *dta,无符号 字符 *umap, uint32_t cVar, uint32_t cFunc);
静态 空 转储导入文件 (FILE *fp, 无符号 字符 *segImp, uint32_t length, int32_t importinfos);
静态 空 dumpTypeInfo (FILE *fp, 无符号 字符 *segImp, uint32_t length, int32_t nr, 无符号 字符 *umap, 无符号 字符 *dta, size_t size, uint32_t *typinfo);
静态 空
转储字符串 (FILE *fp, 无符号 字符 *segString, uint32_t length);
静态 空
转储名称 (FILE *fp, 无符号 字符 *segName, uint32_t len);
静态 空
转储GUID (FILE *fp, 无符号 字符 *d, uint32_t length);
静态 空
转储引用表 (FILE *fp, 无符号 字符 *d, uint32_t len);
静态 空
转储类型描述 (FILE *fp, 无符号 字符 *d,uint32_t len);
静态 空
转储导入文件列表 (FILE *fp, 无符号 字符 *d, uint32_t len);
静态 空
转储数组描述 (FILE *fp, 无符号 字符 *d, uint32_t len);
静态 空
转储自定义数据 (FILE *fp, 无符号 字符 *d, uint32_t len);
静态 空
转储自定义数据GUID (FILE *fp, 无符号 字符 *d, uint32_t len);

sTITyps ti2_typs;

空 转储信息 (FILE *fp, 无符号 字符 *dta, size_t size)
{
  字符 *umap;
  sTypeLibMSFT *t = (sTypeLibMSFT *) dta;
  无符号 字符 *d;
  sSegMSFT *segs;
  int32_t *typeinfos;
  整数 i;

  类型信息初始化 (&ti2_typs);

  如果 (!t || !size)
    返回;
  如果 (t->magic1 != TYPELIB_MSFT_MAGIC)
  {
    size_t k,j;
    fprintf (fp, "Unknown magic 0x%x (%"PRIxMAX")\n", t->magic1, (uintmax_t) size);
    循环 (k = 0; k < size && k < (16 * 32);)
    {
      fprintf (fp, "0x%08"PRIxMAX": ", (uintmax_t)k);
      循环 (j=0; j < 16 && k < size && k < (16 * 32); j++, k++)
      {
	fprintf (fp, " %02X", dta[k]);
      }
      fprintf (fp,"\n");
    }
    返回;
  }
  umap = (字符 *) malloc (size + 1);
  memset (umap, 0, size);
  umap[size]=1;
  i = 0;
  如果 (t->var_flags & 0x100)
    i++;
  typeinfos= (int32_t *) &t->dta[i];
  d = (无符号 字符 *) &typeinfos[t->nr_typeinfos];

  segs = (sSegMSFT *) d;
  d = (无符号 字符 *) &segs[eSegMSFT_MAX];
  memset (umap, 1, (size_t) (d-dta));

  循环 (i=0;i<eSegMSFT_MAX;i++)
    {
      如果 (segs[i].length != 0)
	memset (umap + segs[i].offset, 1, segs[i].length);
    }

  /* Initialize constants pools.  */
  导入名称 (&ti2_typs,dta + segs[eSegMSFT_NAME].offset, segs[eSegMSFT_NAME].length);
  导入字符串 (&ti2_typs,dta + segs[eSegMSFT_STRING].offset, segs[eSegMSFT_STRING].length);
  导入GUID (&ti2_typs,dta + segs[eSegMSFT_GUID].offset, segs[eSegMSFT_GUID].length);
  导入库列表 (&ti2_typs, dta + segs[eSegMSFT_IMPORTFILES].offset, segs[eSegMSFT_IMPORTFILES].length);
  导入引用项 (&ti2_typs, dta + segs[eSegMSFT_IMPORTINFO].offset, segs[eSegMSFT_IMPORTINFO].length);
  导入类型信息名 (&ti2_typs,
    dta + segs[eSegMSFT_TYPEINFO].offset, segs[eSegMSFT_TYPEINFO].length);
  导入类型描述 (&ti2_typs,dta + segs[eSegMSFT_TYPEDESC].offset, segs[eSegMSFT_TYPEDESC].length);
  导入自定义数据 (&ti2_typs, dta + segs[eSegMSFT_CUSTDATA].offset, segs[eSegMSFT_CUSTDATA].length);
  导入自定义数据GUID (&ti2_typs, dta + segs[eSegMSFT_CUSTDATAGUID].offset, segs[eSegMSFT_CUSTDATAGUID].length);
  导入数组 (&ti2_typs, dta + segs[eSegMSFT_ARRAYDESC].offset, segs[eSegMSFT_ARRAYDESC].length);
  导入引用 (&ti2_typs, dta + segs[eSegMSFT_REFERENCES].offset, segs[eSegMSFT_REFERENCES].length);
  fprintf (fp, "/* TypeLib V%u.%u Version:%d, SetFlags:0x%x */\n", t->ver_major,t->ver_minor,t->version,
    t->flags);
  fprintf (fp, " Guid at ");
  打印前缀 (fp, "Guid_", t->pos_guid);
  fprintf (fp, ", Lcid1: %d Lcide2: %d\n", t->lcid,t->lcid2);
  fprintf (fp, " var flags: 0x%x\n", t->var_flags);
  fprintf (fp, " # of typeinfos: %d, # of import infos: %d\n",
    t->nr_typeinfos, t->nr_impinfos);
  fprintf (fp, " helpstring: ");
  打印前缀 (fp, "Str_", t->helpstring);
  fprintf (fp, ", helpfile: ");
  打印前缀 (fp, "Str_", t->helpfile);
  fprintf (fp, ", helpstring-context:%d, help-context:%d\n",
    t->helpstringcontext, t->helpcontext);
  fprintf (fp, " Nametable strings:%d with %u # of characters. Name is ",
    t->nametable_count,t->nametable_size);
  打印前缀 (fp, "Name_", t->name_offset);
  fprintf (fp, "\n");
  fprintf (fp," Custom data offset: %d, Res44(Hash):0x%x, Res48(name hash):0x%x\n",
    t->custom_data_offset, t->res44, t->res48);
  fprintf (fp, " Dispatch: %d\n", t->dispatchpos);
  如果 (t->var_flags & 0x100)
  {
    fprintf (fp, " HelpstringDll: ");
    打印前缀 (fp, "Str_", t->dta[0]);
    fprintf (fp, "\n");
  }

  循环 (i=0;i<eSegMSFT_MAX;i++)
  {
    fprintf (fp," Seg %d: offset=", i);
    如果 (((整数) segs[i].offset) < 0)
      fprintf (fp, "%d", segs[i].offset);
    否则
      fprintf (fp, "0x%x length=0x%x", segs[i].offset, segs[i].length);
    fprintf (fp, ", res08=%d, res0c=%d\n",
      segs[i].res08,segs[i].res0c);
  }
  循环 (i=0;i<eSegMSFT_MAX;i++)
  {
    开关 (i) {
    情况 eSegMSFT_TYPEINFO:
      dumpTypeInfo (fp, dta + segs[eSegMSFT_TYPEINFO].offset, segs[eSegMSFT_TYPEINFO].length,
	t->nr_typeinfos, (无符号 字符 *) umap, dta, size, (uint32_t *) typeinfos);
      中断;
    情况 eSegMSFT_IMPORTINFO:
      转储导入文件 (fp, dta + segs[eSegMSFT_IMPORTINFO].offset, segs[eSegMSFT_IMPORTINFO].length,
	t->nr_impinfos);
      中断;
    情况 eSegMSFT_TYPEDESC:
      转储类型描述 (fp ,dta + segs[eSegMSFT_TYPEDESC].offset, segs[eSegMSFT_TYPEDESC].length);
      中断;
    情况 eSegMSFT_IMPORTFILES:
      转储导入文件列表 (fp ,dta + segs[i].offset, segs[i].length);
      中断;
    情况 eSegMSFT_ARRAYDESC:
      转储数组描述 (fp ,dta + segs[i].offset, segs[i].length);
      中断;
    情况 eSegMSFT_CUSTDATA:
      转储自定义数据 (fp ,dta + segs[i].offset, segs[i].length);
      中断;
    情况 eSegMSFT_CUSTDATAGUID:
      转储自定义数据GUID (fp ,dta + segs[i].offset, segs[i].length);
      中断;
    情况 eSegMSFT_REFERENCES:
      转储引用表 (fp ,dta + segs[i].offset, segs[i].length);
      中断;
    情况 eSegMSFT_STRING:
      转储字符串 (fp, dta + segs[i].offset, segs[i].length);
      中断;
    情况 eSegMSFT_NAME:
      转储名称 (fp ,dta + segs[i].offset, segs[i].length);
      中断;
    情况 eSegMSFT_GUID:
      转储GUID (fp ,dta + segs[i].offset, segs[i].length);
      中断;
    情况 eSegMSFT_GUIDHASH:
      fprintf (fp,"GUIDHASH:\n");
      转储十进制浮点(fp, dta + segs[i].offset, segs[i].length,"Guid_");
      中断;
    情况 eSegMSFT_NAMEHASH:
      fprintf (fp,"NAMEHASH:\n");
      转储十进制浮点(fp, dta + segs[i].offset, segs[i].length,"Name_");
      中断;
    默认:
      如果(segs[i].length == 0)
	中断;
      fprintf (fp,"Segment %d\n", i);
      转储十六进制浮点 (fp, 0, dta + segs[i].offset, segs[i].length);
      中断;
    }
  }
  {
    size_t lr, off = 0;
    size_t li = 0;
    当 (li < size)
      {
	如果 (umap[li] == 1)
	{
	  做 { li++; } 当 (li < size && umap[li] == 1);
	  off = 0;
	  继续;
	}
	lr = li + 1;
	当 (lr < size && umap[lr] == 0)
	  lr++;
	如果 (umap[li] == 3)
	  fprintf (fp, "\n");
	否则
	{
	  off = 0;
	  fprintf (fp," mem:0x%x\n", (int32_t) li);
	}
	转储十六进制浮点 (fp,off, &dta[li], (lr-li));
	off += (lr-li);
	li = lr;
      }
  }
  类型信息销毁全部 (&ti2_typs);
}

静态 空
dumpTypeInfo (FILE *fp, 无符号 字符 *segImp, uint32_t length, int32_t nr, 无符号 字符 *umap,
	      无符号 字符 *dta, size_t size, uint32_t*typinfo)
{
  sMSFT_TypeInfoBase *t = (sMSFT_TypeInfoBase *) segImp;
  int32_t i;
  uint32_t off = 0;

  如果 (!length)
    返回;
  fprintf (fp,"Has %d typeinfo blocks\n", nr);
  循环 (i=0;i<nr;i++) {
    如果 (t[i].memoffset > 0 && umap[t[i].memoffset]!=1)
      umap[t[i].memoffset]=2;
    fprintf (fp, " ");
    打印前缀2 (fp, "TypeB_", (int32_t) off);
    fprintf (fp, ": #%d, TypInfoId:%d",i, typinfo[i]);
    如果 (t[i].cElement != 0)
      fprintf (fp, "(mem:0x%x) ", t[i].memoffset);
    off += 大小 (sMSFT_TypeInfoBase);
    fprintf (fp, ", typekind:#%u, %s:0x%x, res2:%u, res3:%d, res4:%d\n",
      (t[i].typekind >> 16) % 0xffff,
      取类型种类名 (t[i].typekind & 0xf),
      (t[i].typekind >> 4) & 0xfff,t[i].res2, t[i].res3, t[i].res4);
    fprintf (fp, "\t");
    如果 (t[i].res5 != 0)
      fprintf (fp, "res5:%d!=0,", t[i].res5);
    如果 (t[i].res7 != 0)
      fprintf (fp, "res7:%d!=0,", t[i].res7);
    如果 (t[i].res8 != 0)
      fprintf (fp, "res8:%d!=0,", t[i].res8);
    如果 (t[i].res9 != 0)
      fprintf (fp, "res9:%d!=0,", t[i].res9);
    fprintf (fp, "cVar:0x%x,cFunc:0x%x\n", (t[i].cElement>>16)&0xffff,t[i].cElement&0xffff);
    如果 (t[i].resA != 0)
      fprintf (fp, "\tresA:%d!=0,GUID:",t[i].resA);
    否则
      fprintf (fp, "\tGUID:");
    打印前缀 (fp, "Guid_", t[i].posguid);
    fprintf (fp, "\n\tName:");
    打印前缀 (fp, "Name_", t[i].NameOffset);

    fprintf (fp, "\n\tVersion:%d\n\t", t[i].version);
    打印类型标志 (fp, t[i].flags);
    如果 (t[i].docstringoffs != -1)
      {
	fprintf (fp, " Doc:");
	打印前缀 (fp, "Str_", t[i].docstringoffs);
	fprintf (fp, "\n");
      }
    fprintf (fp, "\tHelpStringCtx:%d,HelpCtx:%d,ImplTypes:%d\n",
      t[i].helpstringcontext,t[i].helpcontext,t[i].cImplTypes);
    如果 (t[i].oCustData != -1)
      {
	fprintf (fp, "\tCustomData:");
	打印前缀 (fp, "CD_", t[i].oCustData);
	fprintf (fp, "\n");
      }
    fprintf (fp,"\t");
    如果 (t[i].res18 != 0)
      fprintf (fp, "res18:%d != 0, ",t[i].res18);
    如果 (t[i].res19 != -1)
      fprintf (fp, "res19:%d != -1, ",t[i].res19);
    fprintf (fp, "VirtualTableSize+Inherits:%d,TypeSize:%d,OffsetTDT|BI|COC|INTF:0x%x\n"
      "\t#InheritFuncts:%d,unkown:%d\n",
      t[i].cbSizeVft,t[i].size,t[i].datatype1,
      (t[i].datatype2 >> 16)&0xffff, t[i].datatype2 & 0xffff);
    如果 (t[i].memoffset > 0 && t[i].memoffset < size)
      转储内存 (fp, dta + t[i].memoffset,&umap[t[i].memoffset],
	       (t[i].cElement>>16)&0xfff,t[i].cElement&0xfff);
    转储内存信息 (fp, dta + t[i].memoffset,(t[i].cElement>>16)&0xfff,t[i].cElement&0xfff,
      t[i].typekind & 0xf);
  }
}

静态 空
转储内存信息 (FILE *fp, 无符号 字符 *dta, uint32_t cVar, uint32_t cFunc, uint32_t tkind)
{
  uint32_t off = 0;
  int32_t max = cVar + cFunc;
  sMSFT_memblob *b;
  sMSFT_func *func;
  sMSFT_var *var;
  uint32_t *d;
  如果 (!cVar && !cFunc)
    返回;
  b = (sMSFT_memblob *) dta;
  d = (uint32_t *) &b->dta[b->size];
  当 (off < b->size)
    {
      如果 (cFunc)
      {
	sMSFT_FuncParam *params;
	uint32_t oVars, *pData , *pCustData;
	int32_t c,cc;
	字符 *rettyp = NULL;
	字符 *fctname = NULL;

	func = (sMSFT_func *) &b->dta[off];
	c = func->nrArgs;
	oVars = func->rlen;
	oVars -= (c * 12);
	params = (sMSFT_FuncParam *) &b->dta[off+oVars];
	pData = func->data;
	pCustData = NULL;
	如果 (func->f.hasParamDefValue)
	  pCustData = (uint32_t *) &b->dta[off+oVars-c*4];
	off += func->rlen;
	fprintf (fp, "   #%u:", func->id);
	fprintf (fp, " oVTable:0x%x FuncDescSize:0x%x #Args:%u,#OptArgs:%u\n",
	  func->vtableOffset,func->funcdescSize,func->nrArgs,func->nrOptArgs);
	fprintf (fp, "\t  invokekind:%s nextIndexWithSameID:%u",
	  取调用种类名(func->f.invokeKind),
	  func->f.nextIndexWithSameID
	  );
	fprintf (fp, ", Offset:0x%x\n", d[max*2]);
	rettyp = 类型信息取VT或D引用 (&ti2_typs, func->datatype, "", 0);
	fctname = 类型信息取类型名 (&ti2_typs, d[max], TITYP_NAME, "");
	如果 (d[0] < 0x100)
	  fprintf (fp, "\t[id(%u)", d[0]);
	否则
	  fprintf (fp, "\t[id(0x%x)", d[0]);
	打印函数标志 (fp, func->flags);
	当 ((字符*) pData < (字符 *) params
	       && (!pCustData || ((字符*) pData < (字符*) pCustData)))
	{
	  int32_t jj;
	  fprintf (fp, "\t");
	  循环 (jj=0;jj<8 && (字符*) pData < (字符 *) params
	       && (!pCustData || ((字符*)pData < (字符*) pCustData)); jj++,pData++)
	  {
	    fprintf (fp, "%s0x%x", (jj== 0 ? "" : ", "), *pData);
	  }
	  fprintf (fp,"\n");
	}
	fprintf (fp, "%s%s%s%s%s",
	  func->f.hasCustomData ? " customData" : "",
	  func->f.hasParamDefValue ? " paramDefValue" : "",
	  func->f.isOEntryNumeric ? " oEntryNumeric" : "",
	  func->f.hasRetvalParam ? " retvalParam" : "",
	  func->f.reserved1 ? " reserved1" : "");
	fprintf (fp, "]\n");
	fprintf (fp, "\t%s %s %s %s (",
	  rettyp,
	  取函数种类名 (func->f.funcKind),
	  取调用约定名 (func->f.callconv),
	  fctname);
	free (rettyp);
	free (fctname);
	循环 (cc=0;cc< c;cc++)
	{
	  字符 *x, *n;
	  如果 (params[cc].oName == -1)
	    n = strdup ("");
	  否则
	    n = 类型信息取类型名 (&ti2_typs, (uint32_t) params[cc].oName, TITYP_NAME, "");
	  x = 类型信息取VT或D引用 (&ti2_typs,params[cc].dataType, n, 0);
	  free (n);
	  fprintf(fp,"[%s] %s",取参数标志名(params[cc].flags), x);
	  free (x);
	  如果 (pCustData && (params[cc].flags & PARAMFLAG_FHASDEFAULT) != 0)
	  {
	    fprintf (fp," = ");
	    打印值(fp, &ti2_typs, pCustData[cc]);
	  }
	  如果 ((cc+1)!=c)
	  {
	    fprintf (fp, ",");
	    如果 ((cc&1)!=0)
	      fprintf(fp, "\n\t  ");
	  }
	}
	如果 (c == 0)
	  fprintf (fp, "void");
	fprintf (fp, ");\n");
	--cFunc;
      }
      否则 如果 (cVar)
      {
	字符 *varType,*varName;
	cVar--;
	var = (sMSFT_var *) &b->dta[off];
	off += var->rlen;
	fprintf (fp, "   #%u:", var->id);
	fprintf (fp, "\n\tvarKind:0x%x vardescSize:0x%x",var->varKind, var->vardescSize);
	fprintf (fp, ", Offset:0x%x\n", d[max*2]);
	varName = 类型信息取类型名 (&ti2_typs, d[max], TITYP_NAME, "");
	varType = 类型信息取VT或D引用 (&ti2_typs,var->datatype, varName, 0);
	free (varName);
        如果 (d[0] < 0x100)
          fprintf (fp, "\t[id(%u)", d[0]);
        否则
          fprintf (fp, "\t[id(0x%x)", d[0]);
	打印变量标志 (fp, var->flags);
	fprintf (fp, "] %s", varType);
	free (varType);
	如果 (var->varKind == tkind)
	  {
	    fprintf (fp, " = ");
	    打印值 (fp, &ti2_typs, var->oValue);
	  }
	fprintf (fp,";\n");
      }
      否则
	返回;
      d++;
    }
}

静态 空
转储内存 (FILE *fp, 无符号 字符 *dta, 无符号 字符 *umap, uint32_t cVar, uint32_t cFunc)
{
  uint32_t off;
  无符号 字符 *d = dta;
  uint32_t oData1, oData2;
  如果 (fp)
    oData1 = 0;
  如果 (!cVar && !cFunc)
    返回;
  oData1 = ((uint32_t *) d)[0];
  umap[4]=3;
  umap[4+(oData1&0xffff)]=3;
  off = 0;
  d += 4;
  当 (off < oData1)
  {
    oData2 = ((uint32_t *) d)[0];
    d+= (oData2 & 0xffff);
    off+=oData2 & 0xffff;
    umap[(d-dta)]=3;
  }
}

/*
  default_type = 0x80000000 | (vt << 16) | vt;
    VT_LPSTR = 30,
    VT_LPWSTR = 31,
    case VT_LPSTR:
    case VT_LPWSTR:
        *encoded_type = 0xfffe0000 | vt;
  VT_BYREF VT_PTR
  VT_USERDEFINED
  VT_SAFEARRAY
  kind: 0x1a 26 == VT_PTR
    base-vt16: vt: if (0x80000000) -> vt + base-vt16
    base-vt16  if (!0x80000000) -> TypeD(vt&0xffff)
    0x7fff -> TypeD(vt&0xffff)
    0x7ffe -> vt&0xffff
  kind: 0x1b 27 == SAFEARRAY
  kind: 0x1c 28 == VT_CARRAY
    0x7ffe -> ArrayD(vt&0xffff)
  kind: 0x1d 29 == VT_USERDEFINED
    0x7fff -> (if !(vt&1) TypeB (vt&0xffff)
              if (vt&1) Imp (vt&0xfffe)
$$$$ */
静态 空
转储类型描述 (FILE *fp, 无符号 字符 *d, uint32_t len)
{
  sMSFT_TypeDesc *p;
  uint32_t off = 0;
  如果 (!len)
    返回;
  fprintf (fp, "Type Description\n");
  当 ((off + 7) < len)
  {
    p = (sMSFT_TypeDesc *) &d[off];
    fprintf (fp, " ");
    打印前缀2 (fp, "TypeD_", (int32_t) off);
    fprintf (fp, ": kind:0x%x, flags:0x%x, vt:0x%x, ",p->kind, p->flag, p->vt);
    
    开关 ((p->kind))
    {
    情况 26: /* VT_PTR */
      如果 ((p->vt & 0x80000000) != 0)
        {
          打印VT (fp, ((uint32_t) p->vt) & 0xffff, NULL);
          如果 ((p->flag & 0x7fff) != 0x7ffe)
            fprintf (fp, " *");
        }
      否则
        {
	  如果 ((p->oTypeB & 1) != 0)
	    打印前缀 (fp, "ImpI_", p->oTypeB & 0xfffffffe);
	  否则
	    打印前缀 (fp, "TypeD_", p->oTypeB);
	  如果 ((p->flag & 0x7fff) != 0x7ffe)
	    fprintf (fp, " *");
        }
      中断;
    情况 27: /* SAFEARRAY */
      如果 ((p->vt & 0x80000000) != 0)
        {
          打印VT (fp, ((uint32_t) p->vt) & 0xffff, NULL);
          如果 ((p->flag & 0x7fff) != 0x7ffe)
            fprintf (fp, " []");
        }
      否则
        {
	  如果 ((p->oTypeB & 1) != 0)
	    打印前缀 (fp, "ImpI_", p->oTypeB & 0xfffffffe);
	  否则
	    打印前缀 (fp, "TypeD_", p->oTypeB);
	  如果 ((p->flag & 0x7fff) != 0x7ffe)
	    fprintf (fp, " []");
        }
      中断;
    情况 28: /* VT_CARRAY */
      打印前缀 (fp, "ArrayD_", p->oArrayD & 0xffff);
      中断;
    情况 29: /* VT_USERDEFINED */
      如果 ((p->vt & 0x80000000) != 0)
        {
          打印VT (fp, ((uint32_t) p->vt) & 0xffff, NULL);
        }
      否则
        {
	  如果 ((p->oTypeB & 1) != 0)
	    打印前缀 (fp, "ImpI_", p->oTypeB & 0xfffffffe);
	  否则
	    打印前缀 (fp, "TypeB_", p->oTypeB);
        }
      中断;
    默认:
      fprintf (fp, " !!!");
      打印VT (fp, (((uint32_t) (p->vt)) & 0xffff), NULL);
      如果 ((p->flag & 0xf000) == 0x4000)
	fprintf (fp, " *");
      中断;
    }
    off += 8;
    fprintf (fp, "\n");
  }
}

静态 空
转储导入文件 (FILE *fp, 无符号 字符 *segImp, uint32_t length, int32_t importinfos)
{
  MSFT_ImpInfo *p;
  uint32_t off = 0;
  如果 (!length)
    返回;
  fprintf (fp, "ImportFile Information. Has %d Import Files\n", importinfos);
  当 ((off + 11) < length)
  {
    p=(MSFT_ImpInfo *) &segImp[off];
    fprintf (fp, " ");
    打印前缀 (fp, "ImpI_", (整数) off);
    fprintf (fp, ": count:%d, flags:0x%x, tkind:%s, ",
      p->count, p->flags, 取类型种类名(p->tkind));
    打印前缀2 (fp, "Imp_", p->oImpFile);
    fprintf(fp, ", ");
    打印前缀2 (fp, ((p->flags & 0x1) != 0 ? "Guid_" : "TypeB_"), p->oGuid);
    fprintf(fp, "\n");
    off += 12;
  }
}

静态 空
转储数组描述 (FILE *fp, 无符号 字符 *d, uint32_t len)
{
  uint32_t off = 0;
  sMSFT_ArrayDesc *p;
  如果 (!len)
    返回;
  fprintf (fp, "Array Description\n");
  当 ((off + 7) < len)
  {
    整数 i;
    p = (sMSFT_ArrayDesc *) &d[off];
    fprintf (fp, " ");
    打印前缀 (fp, "ArrayD_", (整数) off);
    fprintf (fp, ": vt:(0x%x)",p->vt);
    打印VT (fp, p->vt >> 16, NULL);
    off += 8;
    fprintf (fp,", %u (%d bytes)", p->count, p->size);
    循环 (i=0;i<p->count;i++)
      fprintf (fp, ",[%u]", p->vt_offset[i*2]);
    off += p->size;
    off +=3; off &= ~3;
    fprintf (fp,"\n");
  }
}

静态 空
转储导入文件列表 (FILE *fp, 无符号 字符 *d, uint32_t len)
{
  sMSFT_ImpFiles *p;
  uint32_t off = 0;
  如果 (!len)
    返回;
  fprintf (fp, "Import Files\n");
  当 ((off + 13) < len)
  {
    uint16_t l;
    p = (sMSFT_ImpFiles *) &d[off];
    fprintf (fp, " ");
    打印前缀 (fp, "Imp_", (整数) off);
    off+=14;
    l = (p->flag >> 2);
    fprintf (fp, ": %d,%d,%d, flag:%u, \"",
      p->res1,p->res2,p->res3, (p->flag & 3));
    当 (l > 0 && off < len)
    {
      如果 (d[off] >=0x20 && d[off] <= 0x7f)
	fprintf (fp,"%c", d[off++]);
      否则
	fprintf (fp,"\\%03o", d[off++]);
      --l;
    }
    fprintf (fp, "\"\n");
    off += 3;
    off &= ~3;
  }
}

静态 空
转储引用表 (FILE *fp, 无符号 字符 *d, uint32_t len)
{
  sMSFT_RefTab *p;
  uint32_t off = 0;
  如果 (!len)
    返回;
  fprintf (fp, "Reference Table\n");
  当 ((off + 15) < len)
    {
      p = (sMSFT_RefTab *) & d[off];
      fprintf (fp, " ");
      打印前缀 (fp, "Ref_", (整数) off);
      fprintf (fp,": ");
      打印前缀 (fp, "TypeB_", p->oData1);
      fprintf (fp,", %d, %d, ",p->no, p->data2);
      打印前缀 (fp, "Ref_", p->oNextRef);
      fprintf (fp, "\n");
      off += 大小 (sMSFT_RefTab);
    }
}

静态 空
转储名称 (FILE *fp, 无符号 字符 *segName, uint32_t len)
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
    返回;
  fprintf (fp,"NameTable\n");
  当 ((off + 12) < len)
  {
    无符号 字符 l;
    v.dta=&segName[off];
    fprintf (fp, " Name_%x", (int32_t) off);
    fprintf (fp, ": %d,",v.p->res1);
    打印前缀 (fp,"Name_", v.p->res2);
    fprintf (fp, ", 0x%02x,0x%04x, \"", v.p->v[1], v.p->us[1]);
    l = v.p->v[0];
    off += 12;
    当 (l > 0)
    {
      如果 (segName[off]>=0x20 && segName[off]<=0x7f)
	fprintf (fp, "%c", segName[off++]);
      否则
	fprintf (fp, "\\%03o", segName[off++]);

      --l;
    }
    off = (off + 3) & ~3;
    fprintf (fp,"\"\n");
  }
}

静态 空
转储GUID (FILE *fp, 无符号 字符 *d, uint32_t length)
{
  uint32_t off = 0;
  结构体 sGuidTab {
    uint32_t data1;
    uint16_t data2[2];
    无符号 字符 data3[8];
    int32_t res1;
    int32_t res2; /* Forwarder GUID */
  };
  联合体 {
    无符号 字符 *d;
    结构体 sGuidTab *g;
  } v;
  如果 (length==0)
    返回;
  fprintf (fp,"GuidTab:\n");
  当 ((off + 24) <= length)
    {
      fprintf (fp," ");
      打印前缀2 (fp, "Guid_", (int32_t) off);
      fprintf (fp,": ");
      v.d = &d[off];
      fprintf (fp,"%d,",v.g->res1);
      打印前缀2 (fp, "Guid_", v.g->res2);
      fprintf (fp,", \"%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X\"\n",
	v.g->data1, v.g->data2[0], v.g->data2[1],
	v.g->data3[0],v.g->data3[1],v.g->data3[2],v.g->data3[3],
	v.g->data3[4],v.g->data3[5],v.g->data3[6],v.g->data3[7]);
      off += 24;
    }
  如果 (length != off)
    fprintf (fp," Junk at end of %u bytes\n", (length-off));
}

静态 空
转储自定义数据GUID (FILE *fp, 无符号 字符 *d, uint32_t len)
{
  uint32_t off = 0;
  sMSFT_CDGuid *p;

  如果(!len)
    返回;
  fprintf (fp, "CustomData GUIDs\n");
  当 ((off + 11) < len)
  {
    p = (sMSFT_CDGuid *) &d[off];
    fprintf(fp," ");
    打印前缀2 (fp, "CDGuid_", (整数) off);
    fprintf (fp, ": ");
    打印前缀 (fp, "Guid_", p->oGuid);
    fprintf (fp,", ");
    打印值 (fp, &ti2_typs, p->oData);
    fprintf (fp,", ");
    打印前缀 (fp, "CDGuid_", p->next);
    fprintf (fp,"\n");
    off += 12;
  }
}

静态 空
转储自定义数据 (FILE *fp, 无符号 字符 *d, uint32_t len)
{
  sMSFT_CustomData *p;
  uint32_t off = 0;
  如果 (!len)
    返回;
  fprintf (fp, "CustomData\n");
  当 (off < len)
  {
    p = (sMSFT_CustomData *) &d[off];
    fprintf (fp, " ");
    打印前缀2 (fp, "CD_", (int32_t) off);
    fprintf (fp, ": ");
    off += 打印VT (fp,p->vt,p->dta) - 2;
    off = (off + 3) & ~3;
    fprintf (fp, "\n");
  }
}

静态 空
转储字符串 (FILE *fp, 无符号 字符 *segString, uint32_t length)
{
  uint32_t off = 0;
  uint16_t len;
  联合体 {
    无符号 字符 *dta;
    uint16_t *len;
  } v;
  如果 (!length)
    返回;
  fprintf (fp,"StringTable\n");
  当 ((off + 2) < length)
  {
    v.dta=&segString[off];
    len = v.len[0];
    fprintf (fp," ");
    打印前缀2 (fp, "Str_", (整数) off);
    fprintf (fp,": \"");
    off+=2;
    当 (len > 0)
    {
      如果 (segString[off]>=0x20 && segString[off]<=0x7f)
	fprintf (fp, "%c", segString[off++]);
      否则
	fprintf (fp, "\\%03o", segString[off++]);

      --len;
    }
    fprintf(fp,"\"\n");
    off = (off + 3)&~3;
  }
}

空
转储十六进制浮点 (FILE *fp, size_t off, 常量 无符号 字符 *dta, size_t len)
{
  size_t i,k;
  字符 s[17];
  如果 (!len || !fp)
    返回;
  循环 (i = 0; i < len;)
    {
      fprintf (fp, "0x%08x:", (uint32_t) (off + i));
      循环 (k=0; i < len && k < 16;k++,i++)
	{
	  fprintf (fp, " %02X", dta[i]);
	  如果 (dta[i] >= 0x20 && dta[i]<=0x7f)
	    s[k]=(字符) dta[i];
	  否则
	    s[k]='.';
	  s[k+1]=0;
	}
      fprintf (fp, " ; %s\n",s);
    }
}

空
转储十进制浮点 (FILE *fp, 常量 无符号 字符 *dta, size_t len, 常量 字符 *prefix)
{
  size_t i,j;
  如果 (!len)
    返回;
  如果 ((len&3)!=0)
    fprintf (fp, "Has not 4 byte alignment!\n");
  len = (len & ~3);
  循环 (i = 0; i < len;)
  {
    fprintf (fp,"0x%x:", (uint32_t) (i/4));
    循环 (j=0;j< 4 && i < len;j++,i+=4)
    {
      fprintf (fp, "%s", (j == 0 ? " " : ","));
      打印前缀2 (fp, prefix ? prefix : "0x", *((常量 int32_t *) &dta[i]));
    }
    fprintf (fp,"\n");
  }
}

空
打印前缀2 (FILE *fp, 常量 字符 *name, int32_t val)
{
  如果 (!name)
    name = "";
  如果 (val <= -1)
    fprintf (fp, "%d", val);
  否则
    fprintf (fp, "%s%x", name, val);
}

空
打印前缀 (FILE *fp, 常量 字符 *name, int32_t val)
{
  如果 (!name)
    name = "";
  如果 (val <= -1)
    fprintf (fp, "%d", val);
  否则
  {
    字符 *nam = NULL;
    如果 (!strcmp (name, "Name_"))
      nam = 类型信息取类型名 (&ti2_typs, (uint32_t) val, TITYP_NAME, "");
    否则 如果 (!strcmp (name, "Str_"))
    {
      nam = 类型信息取类型名 (&ti2_typs, (uint32_t) val, TITYP_STR, "");
      如果 (nam)
      {
	fprintf (fp, "\"%s\"", nam);
	free (nam);
	返回;
      }
    }
    否则 如果 (!strcmp (name, "Guid_"))
    {
      nam = 类型信息取类型名 (&ti2_typs, (uint32_t) val, TITYP_GUIDS, "");
    }
    否则 如果 (!strcmp (name, "TypeB_"))
      nam = 类型信息取类型名 (&ti2_typs, (uint32_t) val, TITYP_TYPINFO_NAMES, "");
    否则 如果 (!strcmp (name, "TypeD_"))
      nam = 类型信息取类型名 (&ti2_typs, (uint32_t) val, TITYP_DEREF, "");
    否则 如果 (!strcmp (name, "CD_"))
      nam = 类型信息取类型名 (&ti2_typs, (uint32_t) val, TITYP_CUSTOMDATA, "");
    如果 (nam)
    {
      fprintf (fp,"%s",nam);
      free (nam);
    }
    否则
      打印前缀2 (fp, name, val);
  }
}

静态 常量 字符 *
取VT类型名 (uint32_t vt, uint32_t *dataSize)
{
  静态 字符 str[128];
  常量 字符 *name = "";
  uint32_t sz = 0;
  开关 ((vt&0xfff))
  {
  情况 0: /* VT_EMPTY */ name = "EMPTY"; 中断;
  情况 1: /* VT_NULL */ name = "NULL"; 中断;
  情况 2: /* VT_I2 */ name = "short"; sz=2; 中断;
  情况 3: /* VT_I4 */ name = "long"; sz=4; 中断;
  情况 4: /* VT_R4 */ name = "FLOAT"; sz=4; 中断;
  情况 5: /* VT_R8 */ name = "DOUBLE"; sz=8; 中断;
  情况 6: /* VT_CY */ name = "CY"; sz=8; 中断;
  情况 7: /* VT_DATE */ name = "DATE"; sz = 0xffffffff; 中断;
  情况 8: /* VT_BSTR */ name = "BSTR"; sz = 0xfffffffe; 中断;
  情况 9: /* VT_DISPATCH */ name = "IDispatch *"; sz = 0xffffffff; 中断;
  情况 10: /* VT_ERROR */ name = "SCODE"; sz = 4; 中断;
  情况 11: /* VT_BOOL */ name = "WINBOOL"; sz = 2; 中断;
  情况 12: /* VT_VARIANT */ name = "VARIANT"; sz = 0xffffffff; 中断;
  情况 13: /* VT_UNKNOWN */ name = "IUnknown *"; sz = 0xffffffff; 中断;
  情况 14: /* VT_DECIMAL */ name = "DECIMAL"; sz = 16; 中断;
  情况 16: /* VT_I1 */ name = "CHAR"; sz=1; 中断;
  情况 17: /* VT_UI1 */ name = "UCHAR"; sz=1; 中断;
  情况 18: /* VT_UI2 */ name = "USHORT"; sz=2; 中断;
  情况 19: /* VT_UI4 */ name = "UINT"; sz=4; 中断;
  情况 20: /* VT_I8 */ name = "LONGLONG"; sz=8; 中断;
  情况 21: /* VT_UI8 */ name = "ULONGLONG"; sz=8; 中断;
  情况 22: /* VT_INT */ name = "int"; sz=4; 中断;
  情况 23: /* VT_UINT */ name = "unsigned int"; sz=4; 中断;
  情况 24: /* VT_VOID */ name = "VOID"; sz=0; 中断;
  情况 25: /* VT_HRESULT */ name = "HRESULT"; sz = 4; 中断;
  情况 26: /* VT_PTR */ name = "PTR"; sz = 4; 中断;
  情况 27: /* VT_SAFEARRAY */ name = "SAFEARRAY"; sz = 0xfffffffe; 中断;
  情况 28: /* VT_CARRAY */ name = "CARRAY"; sz = 0xfffffffe; 中断;
  情况 29: /* VT_USERDEFINED */ name = "USERDEFINED"; sz = 0xfffffffe; 中断;
  情况 30: /* VT_LPSTR */ name = "LPSTR"; sz = 4; 中断;
  情况 31: /* VT_LPWSTR */ name = "LPWSTR"; sz = 4; 中断;
  情况 36: /* VT_RECORD */ name = "RECORD"; sz = 0xfffffffe; 中断;
  情况 37: /* VT_INT_PTR */ name = "INT_PTR"; sz=4; 中断;
  情况 38: /* VT_UINT_PTR */ name = "UINT_PTR"; sz = 4; 中断;
  情况 64: /* VT_FILETIME */ name = "FILETIME"; sz = 8; 中断;
  情况 65: /* VT_BLOB */ name = "BLOB"; sz = 0xfffffffe; /* Has 4 bytes size */ 中断;
  情况 66: /* VT_STREAM */ name = "STREAM"; sz = 0xffffffff; 中断;
  情况 67: /* VT_STORAGE */ name = "STORAGE";  sz = 0xffffffff; 中断;
  情况 68: /* VT_STREAMED_OBJECT */ name = "STREAMED_OBJECT"; sz = 0xfffffffe; 中断;
  情况 69: /* VT_STORED_OBJECT */ name = "STORED_OBJECT"; sz = 0xffffffff; 中断;
  情况 70: /* VT_BLOB_OBJECT */ name = "BLOB_OBJECT"; sz = 0xfffffffe; 中断;
  情况 71: /* VT_CF*/ name = "CF"; sz = 0xfffffffe; 中断;
  情况 72: /* VT_CLSID */ name = "CLSID";sz = 0xfffffffe; 中断;
  情况 73: /* VT_VERSIONED_STREAM */ name = "VERSIONED_STREAM";sz = 0xfffffffe; 中断;
  情况  0xfff: /* VT_BSTR_BLOB */ name = "BSTR_BLOB"; sz = 0xfffffffe; 中断;
  默认:
    sprintf (str, "VT_%08x", vt & 0xfff);
    name = &str[0]; sz = 0xffffffff;
    中断;
  }
  如果 ((vt &0xf000) == 0x4000)
    sprintf (str, " *");
  如果 (dataSize)
    *dataSize = sz;
  返回 name;
}

uint32_t
打印VT (FILE *fp, uint32_t vt, 无符号 字符 *dta)
{
  uint32_t sz = 0;
  fprintf (fp, "%s", 取VT类型名 (vt, &sz));
  如果 ((vt & 0x1000)!=0)
    fprintf (fp, " vector");
  如果 ((vt & 0x2000)!=0)
    fprintf (fp, " array");
  如果 ((vt & 0x4000)!=0)
    fprintf (fp, " byref");
  如果 ((vt & 0xf000)!=0)
    返回 4;
  如果 (!dta)
    返回 sz + 4;
  如果 (sz == 0xfffffffe)
  {
    sz = *((uint32_t *) dta);
    打印VT数据 (fp, vt & 0x7ff, &dta[4], sz);
    sz += 4;
  }
  否则
    打印VT数据 (fp, vt & 0x7ff, dta, sz);
  sz += 4;
  返回 sz;
}

空
打印VT数据 (FILE * fp,uint32_t vt, 无符号 字符 *dta, uint32_t sz)
{
  如果 (!sz && vt != 8)
    返回;
  开关 (vt) {
  情况 16: /* VT_I1 */ fprintf (fp," = %d", *((字符 *) dta)); 中断;
  情况 17: /* VT_UI1 */ fprintf (fp," = %u", *((无符号 字符 *) dta)); 中断;
  情况 18: /* VT_UI2 */ fprintf (fp," = %u", *((uint16_t *) dta)); 中断;
  情况 23: /* VT_UINT */
  情况 19: /* VT_UI4 */ fprintf (fp," = %uU", *((uint32_t *) dta)); 中断;
  情况 20: /* VT_I8 */
#ifdef _WIN32
    fprintf (fp," = %I64dLL", *((int64_t *) dta)); 中断;
#else
    fprintf (fp," = %lldLL", *((int64_t *) dta)); 中断;
#endif
  情况 21: /* VT_UI8 */
#ifdef _WIN32
  fprintf (fp," = %I64uULL", *((uint64_t *) dta)); 中断;
#else
  fprintf (fp," = %lluULL", *((uint64_t *) dta)); 中断;
#endif
  情况 10: /* VT_ERROR */
          fprintf (fp, " = (SCODE) %dL", *((int32_t *) dta)); 中断;
  情况 11: /* VT_BOOL */
  情况 2: /* VT_I2 */ fprintf (fp," = %d", *((int16_t *) dta)); 中断;
  情况 22: /* VT_INT */
  情况 3: /* VT_I4 */ fprintf (fp," = %d", *((int32_t *) dta)); 中断;
  情况 4: /* VT_R4 */ fprintf (fp," = %f", *((浮点 *) dta)); 中断;
  情况 5: /* VT_R8 */ fprintf (fp," = %g", *((双精度 *) dta)); 中断;
  情况 6: /* VT_CY */
#ifdef _WIN32
    fprintf (fp," = %I64dLL", *((int64_t *) dta)); 中断;
#else
    fprintf (fp," = %lldLL", *((int64_t *) dta)); 中断;
#endif
  情况 8: /* VT_BSTR */
    fprintf (fp," = \"");
    当 (sz>0)
    {
      如果 (*dta >= 0x20 && *dta <= 0x7f)
	fprintf (fp, "%c", *dta);
      否则
	fprintf (fp,"\\%03o", *dta);
      dta++; --sz;
    }
    fprintf (fp,"\"");
    中断;
  情况 25: /* VT_HRESULT */
  情况 26: /* VT_PTR */
     fprintf (fp," = 0x%x", *((整数 *) dta)); 中断;
  默认:
    中断;
  }
}

常量 字符 *
取调用种类名 (int32_t ikind)
{
  静态 字符 name[260];
  常量 字符 *ret;
  name[0] = 0;
  如果 ((ikind & INVOKIND_FUNC) != 0)
    strcat (name," function");
  如果 ((ikind & INVOKIND_PROPERTYGET) != 0)
    strcat (name," propertyget");
  如果 ((ikind & INVOKIND_PROPERTYPUT)!=0)
    strcat (name, " propertyput");
  如果 ((ikind & INVOKIND_PROPERTYPUTREF)!=0)
    strcat (name, " propertyputref");
  如果 ((ikind & ~0xf)!=0)
    sprintf (name + strlen (name)," | 0x%x",ikind & ~0xf);
  ret = &name[0];
  如果 (*ret == ' ')
    ret++;
  返回 ret;
}

常量 字符 *
取函数种类名 (int32_t fkind)
{
  静态 字符 name[260];
  常量 字符 *ret;
  开关 (fkind)
  {
  情况 FUNCTKIND_VIRTUAL: ret = "virtual"; 中断;
  情况 FUNCTKIND_PUREVIRTUAL: ret = "pure virtual"; 中断;
  情况 FUNCTKIND_NONVIRTUAL: ret = ""; 中断;
  情况 FUNCTKIND_STATIC: ret = "static"; 中断;
  情况 FUNCTKIND_DISPATCH: ret = "dispatch"; 中断;
  默认:
    sprintf (name, "FunkKind_%d", fkind);
    ret = &name[0];
    中断;
  }
  返回 ret;
}

常量 字符 *
取调用约定名 (int32_t cc)
{
  静态 字符 name[260];
  常量 字符 *ret = &name[0];
  开关 (cc) {
  情况 CALLCONV_FASTCALL: ret = "__fastcall"; 中断;
  情况 CALLCONV_CDECL: ret = "__cdecl"; 中断;
  情况 CALLCONV_PASCAL: ret = "__pascal"; 中断;
  情况 CALLCONV_MACPASCAL: ret = "__macpascal"; 中断;
  情况 CALLCONV_STDCALL: ret = "__stdcall"; 中断;
  情况 CALLCONV_FPFASTCALL: ret = "__fpfastcall"; 中断;
  情况 CALLCONV_SYSCALL: ret = "__syscall"; 中断;
  情况 CALLCONV_MPWCDECL: ret = "__mpwcdecl"; 中断;
  情况 CALLCONV_MPWPASCAL: ret = "__mpwpascal"; 中断;
  默认:
    sprintf (name, "CC_%d", cc);
    中断;
  }
  返回 ret;
}

常量 字符 *
取参数标志名 (uint32_t pflag)
{
  静态 字符 name[260];
  常量 字符 *ret = &name[0];
  name[0]=0;
  如果 ((pflag&PARAMFLAG_FIN)!=0)
    strcat (name, " IN");
  如果 ((pflag&PARAMFLAG_FOUT)!=0)
    strcat (name, " OUT");
  如果 ((pflag&4)!=0)
    strcat (name, " | 4");
  如果 ((pflag &PARAMFLAG_FRETVAL)!=0)
    strcat (name," RETVAL");
  如果 ((pflag & PARAMFLAG_FOPT)!=0)
    strcat (name, " OPT");
  如果 ((pflag & PARAMFLAG_FHASDEFAULT)!=0)
    strcat (name, " DEFAULT");
  如果 ((pflag & ~0x3f)!=0)
    sprintf (name + strlen(name)," | 0x%x", pflag & ~0x3f);
  返回 ret;
}

空
打印值 (FILE *fp, sTITyps *typs, uint32_t val)
{
  如果 ((val & 0x80000000) != 0)
    {
      联合体 {
        长整型 长整型 i8;
        无符号 长整型 长整型 ui8;
        uint32_t ui4;
        int32_t i4;
        int16_t i2;
        uint16_t ui2;
        字符 i1;
        无符号 字符 ui1;
        浮点 f4;
        双精度 f8;
      } u;
      uint32_t vt = (val >> 26) & 0x1f;
      u.ui4 = val & 0x3fffffff;
      开关 (vt)
        {
        情况 0: 情况 1:
          中断;
        情况 2: /* VT_I2 */
	  如果 (abs ((整数) u.i2) < 0x100)
            fprintf (fp, "(short) %d", u.i2);
	  否则 如果 (u.i2 < 0)
	    fprintf (fp, "(short) -0x%x", -u.i2);
	  否则
	    fprintf (fp, "(short) 0x%x", u.i2);
          中断;
	情况 22: /* VT_INT */
        情况 3: /* VT_I4 */
	  如果 (abs (u.i4) < 0x100)
            fprintf (fp, "(int) %d", u.i4);
	  否则 如果 (u.i4 < 0)
	    fprintf (fp, "(int) -0x%x", -u.i4);
          否则
	    fprintf (fp, "(int) 0x%x", u.i4);
          中断;
        情况 4: /* VT_R4 */
          fprintf (fp, "(float) %g", u.f4); 中断;
        情况 5: /* VT_R8 */
          fprintf (fp, "(double) %g", u.f8); 中断;
        情况 6: /* VT_CY */
          fprintf (fp, "(CY) 0x%x", u.ui4); 中断;
	情况 7: /* VT_DATE */
          fprintf (fp, "(DATE) 0x%x", u.ui4); 中断;
	情况 8: /* VT_BSTR */
          fprintf (fp, "(BSTR) 0x%x", u.ui4); 中断;
	情况 9: /* VT_DISPATCH */
          fprintf (fp, "(IDispatch *) 0x%x", u.ui4); 中断;
	情况 10: /* VT_ERROR */
          fprintf (fp, "(SCODE) %d", u.i4); 中断;
	情况 11: /* VT_BOOL */
          fprintf (fp, "(WINBOOL) %d", u.i2); 中断;
	情况 12: /* VT_VARIANT */
          fprintf (fp, "(VARIANT) 0x%x", u.ui4); 中断;
	情况 13: /* VT_UNKNOWN */
          fprintf (fp, "(IUnknown *) 0x%x", u.ui4); 中断;
	情况 14: /* VT_DECIMAL */
          fprintf (fp, "(DECIMAL) 0x%x", u.ui4); 中断;
	情况 16: /* VT_I1 */
          fprintf (fp, "(CHAR) %d", u.i1); 中断;
	情况 17: /* VT_UI1 */
          fprintf (fp, "(UCHAR) 0x%x", u.ui1); 中断;
	情况 18: /* VT_UI2 */
          fprintf (fp, "(USHORT) 0x%x", u.ui2); 中断;
	情况 19: /* VT_UI4 */
          fprintf (fp, "(UINT) 0x%xU", u.ui4); 中断;
	情况 20: /* VT_I8 */
#ifdef _WIN32
          fprintf (fp, "(LONGLONG) %I64dLL", u.i8); 中断;
#else
          fprintf (fp, "(LONGLONG) %lldLL", u.i8); 中断;
#endif
	情况 21: /* VT_UI8 */
#ifdef _WIN32
          fprintf (fp, "(ULONGLONG) 0x%I64xULL", u.ui8); 中断;
#else
          fprintf (fp, "(ULONGLONG) 0x%llxULL", u.ui8); 中断;
#endif
	情况 23: /* VT_UINT */
          fprintf (fp, "(unsigned int) 0x%xU", u.ui4); 中断;
	情况 24: /* VT_VOID */
	  中断;
	情况 25: /* VT_HRESULT */
          fprintf (fp, "(HRESULT) %dL", u.i4); 中断;
	情况 26: /* VT_PTR */
          fprintf (fp, "(void *) %u", u.ui4); 中断;
	情况 27: /* VT_SAFEARRAY */
          fprintf (fp, "(SAFEARRAY) %u", u.ui4); 中断;
	情况 28: /* VT_CARRAY */
          fprintf (fp, "(CARRAY) %u", u.ui4); 中断;
	情况 29: /* VT_USERDEFINED */
          fprintf (fp, "%u", u.ui4); 中断;
	情况 30: /* VT_LPSTR */
          fprintf (fp, "(LPSTR) %u", u.ui4); 中断;
	情况 31: /* VT_LPWSTR */
          fprintf (fp, "(LPWSTR) %u", u.ui4); 中断;
        }
    }
  否则
    {
      字符 *h = NULL;
      h = 类型信息取类型名 (typs, (uint32_t) val, TITYP_CUSTOMDATA,"");
      如果 (h)
	{
	  fprintf (fp, "%s", h);
	  free (h);
	}
      否则
	fprintf (fp, "CD_%x", val);
    }
}

常量 字符 *
取类型种类名 (uint32_t tkind)
{
  静态 字符 name[260];
  常量 字符 *ret = &name[0];

  开关 (tkind)
  {
  情况 TKIND_ENUM: ret = "enum"; 中断;
  情况 TKIND_RECORD: 返回 "struct"; 中断;
  情况 TKIND_MODULE: 返回 "module"; 中断;
  情况 TKIND_INTERFACE: 返回 "interface"; 中断;
  情况 TKIND_DISPATCH: 返回 "dispatch"; 中断;
  情况 TKIND_COCLASS: 返回 "coclass"; 中断;
  情况 TKIND_ALIAS: 返回 "alias"; 中断;
  情况 TKIND_UNION: 返回 "union"; 中断;
  默认:
    sprintf (name,"TKIND_%u", tkind);
    中断;
  }
  返回 ret;
}

空
打印变量标志 (FILE *fp, uint32_t flags)
{
  如果 (!flags)
    返回;
  如果 ((flags & VARFLAG_FREADONLY)!=0)
    fprintf (fp, " readonly");
  如果 ((flags & VARFLAG_FSOURCE) != 0)
    fprintf (fp, " source");
  如果 ((flags & VARFLAG_FBINDABLE) != 0)
    fprintf (fp, " bindable");
  如果 ((flags & VARFLAG_FREQUESTEDIT)!=0)
    fprintf (fp, " requestedit");
  如果 ((flags & VARFLAG_FDISPLAYBIND)!=0)
    fprintf (fp, " displaybind");
  如果 ((flags & VARFLAG_FDEFAULTBIND)!=0)
    fprintf (fp, " defaultbind");
  如果 ((flags & VARFLAG_FHIDDEN)!=0)
    fprintf (fp, " hidden");
  如果 ((flags & VARFLAG_FRESTRICTED)!=0)
    fprintf (fp, " restricted");
  如果 ((flags & VARFLAG_FDEFAULTCOLLELEM)!=0)
    fprintf (fp, " defaultcollelem");
  如果 ((flags & VARFLAG_FUIDEFAULT)!=0)
    fprintf (fp, " uidefault");
  如果 ((flags & VARFLAG_FNONBROWSABLE)!=0)
    fprintf (fp, " nonbrowsable");
  如果 ((flags & VARFLAG_FREPLACEABLE)!=0)
    fprintf (fp, " replaceable");
  如果 ((flags & VARFLAG_FIMMEDIATEBIND)!=0)
    fprintf (fp, "immediatebind");
  如果 ((flags & ~0x1fff)!=0)
    fprintf (fp, " /* flags:0x%x */", (flags & ~0x1fff));
}

空
打印函数标志 (FILE *fp, uint32_t flags)
{
  如果 ((flags & FUNCFLAG_FRESTRICTED) != 0)
    fprintf (fp, " restricted");
  如果 ((flags & FUNCFLAG_FSOURCE) != 0)
    fprintf (fp, " source");
  如果 ((flags & FUNCFLAG_FBINDABLE) != 0)
    fprintf (fp, " bindable");
  如果 ((flags & FUNCFLAG_FREQUESTEDIT) != 0)
    fprintf (fp, " requestedit");
  如果 ((flags & FUNCFLAG_FDISPLAYBIND) != 0)
    fprintf (fp, " displaybind");
  如果 ((flags & FUNCFLAG_FDEFAULTBIND) != 0)
    fprintf (fp, " defaultbind");
  如果 ((flags & FUNCFLAG_FHIDDEN) != 0)
    fprintf (fp, " hidden");
  如果 ((flags & FUNCFLAG_FUSESGETLASTERROR) != 0)
    fprintf (fp, " usegetlasterror");
  如果 ((flags & FUNCFLAG_FDEFAULTCOLLELEM) != 0)
    fprintf (fp, " defaultcollelem");
  如果 ((flags & FUNCFLAG_FUIDEFAULT) != 0)
    fprintf (fp, " uidefault");
  如果 ((flags & FUNCFLAG_FNONBROWSABLE) != 0)
    fprintf (fp, " nobrowsable");
  如果 ((flags & FUNCFLAG_FREPLACEABLE) != 0)
    fprintf (fp, " replaceable");
  如果 ((flags & FUNCFLAG_FIMMEDIATEBIND) != 0)
    fprintf (fp, " immediatebind");
  如果 ((flags & ~0x1fff)!=0)
    fprintf (fp, " /* flags:0x%x */", (flags & ~0x1fff));
}

空
打印类型标志 (FILE *fp, uint32_t flags)
{
  常量 字符 *first = "";
  如果 (flags!=0)
    fprintf (fp,"[");
  如果 ((flags & TYPEFLAG_FAPPOBJECT) != 0)
  { fprintf (fp, "%sappobject", first); first=" "; }
  如果 ((flags & TYPEFLAG_FCANCREATE) != 0)
    { fprintf (fp, "%scancreate", first); first=" "; }
  如果 ((flags & TYPEFLAG_FLICENSED) != 0)
    { fprintf (fp, "%slicensed", first); first=" "; }
  如果 ((flags & TYPEFLAG_FPREDECLID) != 0)
    { fprintf (fp, "%spredclid", first); first=" "; }
  如果 ((flags & TYPEFLAG_FHIDDEN) != 0)
    { fprintf (fp, "%shidden", first); first=" "; }
  如果 ((flags & TYPEFLAG_FCONTROL) != 0)
    { fprintf (fp, "%scontrol", first); first=" "; }
  如果 ((flags & TYPEFLAG_FDUAL) != 0)
    { fprintf (fp, "%sdual", first); first=" "; }
  如果 ((flags & TYPEFLAG_FNONEXTENSIBLE) != 0)
    { fprintf (fp, "%snonextensible", first); first=" "; }
  如果 ((flags & TYPEFLAG_FOLEAUTOMATION) != 0)
    { fprintf (fp, "%soleautomation", first); first=" "; }
  如果 ((flags & TYPEFLAG_FRESTRICTED) != 0)
    { fprintf (fp, "%srestricted", first); first=" "; }
  如果 ((flags & TYPEFLAG_FAGGREGATABLE) != 0)
    { fprintf (fp, "%saggregatable", first); first=" "; }
  如果 ((flags & TYPEFLAG_FREPLACEABLE) != 0)
    { fprintf (fp, "%sreplaceable", first); first=" "; }
  如果 ((flags & TYPEFLAG_FDISPATCHABLE) != 0)
    { fprintf (fp, "%sdispatchable", first); first=" "; }
  如果 ((flags & TYPEFLAG_FREVERSEBIND) != 0)
    { fprintf (fp, "%sreversbind", first); first=" "; }
  如果 ((flags & TYPEFLAG_FPROXY) != 0)
    { fprintf (fp, "%sproxy", first); first=" "; }
  如果 ((flags & ~0x7fff)!=0)
    fprintf (fp, " /* TYPFLAG:0x%x */", flags & ~0x7fff);
  如果 (flags!=0)
    fprintf (fp,"] ");
}
