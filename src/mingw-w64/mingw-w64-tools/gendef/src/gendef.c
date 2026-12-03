/*
    gendef - Generate list of exported symbols from a Portable Executable.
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
#ifdef HAVE_CONFIG_H
#include "config.h"
#endif
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>
#include "compat_string.h"
#include "gendef.h"
#include "fsredir.h"
#ifdef HAVE_LIBMANGLE
#include <libmangle.h>
#endif

#define ENABLE_DEBUG 0

#if ENABLE_DEBUG == 1
#define PRDEBUG(ARG...)  fprintf(stderr,ARG)
#else
#define PRDEBUG(ARG...) do { } while(0)
#endif

静态 空 解码修饰 (FILE *fp, 常量 字符 *n);
静态 整数 加载PE (空);
静态 空 生成PE定义 (空);
静态 空 生成PE加定义 (空);
静态 空 读取导入表32 (uint32_t va_imp, uint32_t sz_imp);
静态 空 读取导出表 (uint32_t va_exp,uint32_t sz_exp,整数 be64);
静态 空 添加导出项 (uint32_t ord,uint32_t func,常量 字符 *name, 常量 字符 *forward,整数 be64,整数 beData);
静态 空 输出定义 (空);
静态 整数 反汇编返回 (uint32_t func,uint32_t *retpop,常量 字符 *name, sImportname **ppimpname, 整数 *seen_ret);
静态 size_t 取助记符 (整数 *aCode,uint32_t pc,易变 uint32_t *jmp_pc,常量 字符 *name, sImportname **ppimpname);

静态 sImportname *导入32添加 (常量 字符 *dll, 常量 字符 *name, uint32_t addr, uint16_t hint, uint16_t ord);
静态 空 导入32释放 (空);
静态 sImportname *导入32按地址查找 (uint32_t addr);

静态 sImportname *theImports = NULL;

静态 空 *映射虚拟地址 (uint32_t va);
静态 整数 是数据 (uint32_t va);
静态 整数 是重定位 (uint32_t va);
静态 整数 有修饰符 (空);

静态 整数 反汇编返回内部 (uint32_t pc, uint32_t *retpop, sAddresses *seen, sAddresses *stack,
				 整数 *hasret, 整数 *atleast_one, 常量 字符 *name, sImportname **ppimpname);
静态 sAddresses*初始化地址集 (空);
静态 空 销毁地址集 (sAddresses *ad);
静态 整数 压入地址 (sAddresses *ad,uint32_t val);
静态 整数 弹出地址 (sAddresses *ad,uint32_t *val);

静态 sExportName *gExp = NULL;
静态 sExportName *gExpTail = NULL;
字符 *fninput;
字符 *fnoutput;
字符 *fndllname;

size_t gDta_size;
无符号 字符 *gDta;
PIMAGE_DOS_HEADER gMZDta;
PIMAGE_NT_HEADERS32 gPEDta;
PIMAGE_NT_HEADERS64 gPEPDta;

#ifdef REDIRECTOR
静态 整数 use_redirector = 0; /* Use/Disable FS redirector */
#endif

静态 整数 std_output = 0;
静态 整数 assume_stdcall = 0; /* Set to one, if function symbols should be assumed to have stdcall.  */
静态 整数 no_forward_output = 0; /* Set to one, if in .def files forwarders shouldn't be displayed.  */

静态 Gendefopts *chain_ptr = NULL;
 __attribute__((noreturn)) 静态 空 显示用法 (空);
静态 整数 解析选项 (常量 字符 *, 常量 字符 *);

静态 整数
解析选项 (常量 字符 *opts, 常量 字符 *next)
{
  静态 Gendefopts *prev, *current;
  字符 *r1, *r2;
  
  如果 (!strncmp (opts, "-", 2))
    {
      std_output = 1;
      返回 0;
    }
  如果 (!strcmp (opts, "--help") || !strcmp (opts, "-h"))
    {
      显示用法();
      返回 0;
    }
  如果 (!strcmp (opts, "--assume-stdcall") || !strcmp (opts, "-a"))
    {
      assume_stdcall = 1;
      返回 0;
    }
  如果 (!strcmp (opts, "--include-def-path") || !strcmp (opts, "-I"))
    {
      如果 (!next)
        {
	  fprintf (stderr, "Error: %s expects path as next arguement.", opts);
	  返回 0;
        }
      添加符号定义路径 (next);
      返回 1;
    }
  如果 (!strcmp (opts, "--no-include-current-dir"))
    {
      禁用当前目录查找 ();
      返回 0;
    }
  如果 (!strcmp (opts, "--no-forward-output") || !strcmp (opts, "-f"))
    {
      no_forward_output = 1;
      返回 0;
    }

#ifdef REDIRECTOR
  如果 (!strcmp (opts, "--disable-fs-redirector") || !strcmp (opts, "-r"))
    {
      use_redirector = 1;
      返回 0;
    }
#endif

  current = malloc (大小(Gendefopts));
  如果 (current)
    {
      memset (current, 0, 大小 (Gendefopts));
      current->next = NULL;

      如果 (!prev)
        chain_ptr = current;
      否则
        prev->next = current;
      r1 = strrchr (opts,'/');
      r2 = strrchr (opts,'\\');
      current->fninput = strdup (opts);
      
      如果 (!r1 && r2 != NULL)
        r1 = r2 + 1;
      否则 如果(r1 == NULL && r2 == NULL)
        r1 = current->fninput;
      否则 如果 (r2 != NULL && r1 != NULL && r1 < r2)
        r1 = r2 + 1;
      否则
        r1++;
      current->fnoutput = (字符 *) malloc (strlen (current->fninput) + 5);
      strcpy (current->fnoutput,r1);

      r1 = strrchr (current->fnoutput,'.');
      如果 (r1)
        strcpy (r1,".def");
      否则
        strcat (current->fnoutput,".def");
      prev = current;
   }
  返回 0;
}

空
显示用法 (空)
{
  fprintf (stderr, "Usage: gendef [OPTION]... [DLL]...\n");
  fprintf (stderr, "Dumps DLL exports information from PE32/PE32+ executables\n");
  fprintf (stderr, "\n");
  fprintf (stderr, "Options:\n"
    "  -                        Dump to stdout\n"
    "  -h, --help               Show this help.\n"
    "  -a, --assume-stdcall     Assume functions with ambiguous call\n"
    "                           convention as stdcall.\n"
    "  -I, --include-def-path <path>\n"
    "                           Add additional search paths to find\n"
    "                           hint .def files.\n"
    "  --no-include-current-dir Don't search current directory to find\n"
    "                           hint .def files.\n"
    "  -f, --no-forward-output  Don't output forwarders in .def file\n"
#ifdef REDIRECTOR
    "  -r, --disable-fs-redirector\n"
    "                           Disable Win64 FS redirection, for 32-bit\n"
    "                           gendef on 64-bit Windows\n"
#endif
  );
  fprintf (stderr, "\n");
  fprintf (stderr, "Usage example: \n"
                   "  By default, the output files are named after their DLL counterparts\n"
                   "  gendef MYDLL.DLL     Produces MYDLL.def\n"
                   "  gendef - MYDLL.DLL   Prints the exports to stdout\n");
  fprintf (stderr, "\nVersion %s\n", VERSION);
  fprintf (stderr, "\nReport bugs to <mingw-w64-public@lists.sourceforge.net>\n");
  exit (0);
}

整数 主函数(整数 argc,字符 **argv)
{
  整数 i;
  Gendefopts *opt, *next;

  如果 (argc < 2)
  {
    显示用法 ();
    返回 0;
  }

  循环 (i = 1; i < argc; i++)
    i += 解析选项 (argv[i], ((i+1) < argc ? argv[i+1] : NULL));
#ifdef REDIRECTOR
  执行重定向(use_redirector);
#endif
  opt = chain_ptr;
  当 (opt)
    {
      fninput = opt->fninput;
      fnoutput = opt->fnoutput;

      如果 (加载PE ())
        {
	  如果 (gPEDta || gPEPDta)
	    {
	      如果 (gPEDta)
		生成PE定义 ();
	      否则
		生成PE加定义 ();
	      输出定义 ();
	    }
	}
      如果 (fndllname)
	free (fndllname);
      fndllname = NULL;
      如果 (gDta)
	{
	  free (gDta);
	  gDta = NULL;
	}
      next = opt->next;
      free(opt->fninput);
      free(opt->fnoutput);
      free(opt);
      opt = next;
    }
  导入32释放 ();
  返回 0;
}

静态 整数
加载PE (空)
{
  FILE *fp = fopen (fninput, "rb");

  如果 (!fp)
    {
      fprintf (stderr, "*** [%s] failed to open()\n", fninput);
      返回 0;
    }
  fseek (fp, 0, SEEK_END);
  gDta_size = (size_t) ftell (fp);
  如果 (gDta_size > 0) {
    fseek (fp,0,SEEK_SET);
    gDta = (无符号 字符 *) malloc (gDta_size + 1);
    如果 (gDta)
      {
        如果 (fread (gDta, gDta_size, 1, fp) != 1)
	  {
	    free (gDta);
	    gDta = NULL;
	  }
	否则
          gDta[gDta_size] = 0;
    }
  }
  fclose (fp);
  如果 (!gDta)
    {
      fprintf (stderr, "*** [%s] unable to allocate %lu bytes\n", fninput,
	       (无符号 长整型) gDta_size);
      返回 0;
    }
  gMZDta = (PIMAGE_DOS_HEADER) gDta;
  如果 (gDta_size < 大小(IMAGE_DOS_HEADER) || gDta[0]!='M' || gDta[1]!='Z'
      || gMZDta->e_lfanew <= 0
      || gMZDta->e_lfanew >= (int32_t) gDta_size)
  {
    fprintf(stderr,"*** [%s] not a PE(+) file\n", fninput);
    free(gDta);
    gDta = NULL;
    返回 0;
  }
  gPEDta = (PIMAGE_NT_HEADERS32) &gDta[gMZDta->e_lfanew];
  gPEPDta = (PIMAGE_NT_HEADERS64) gPEDta;
  如果 (gPEDta->Signature != IMAGE_NT_SIGNATURE)
    {
      fprintf (stderr, "*** [%s] no PE(+) signature\n", fninput);
      free (gDta);
      gDta = NULL;
      gPEPDta = NULL;
      gPEDta = NULL;
      返回 0;
    }
  如果 (gPEDta->FileHeader.SizeOfOptionalHeader >= offsetof(IMAGE_OPTIONAL_HEADER32, DataDirectory)
      && gPEDta->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC)
    {
      gPEPDta = NULL;
      fprintf (stderr, " * [%s] Found PE image\n", fninput);
    }
  否则 如果 (gPEDta->FileHeader.SizeOfOptionalHeader >= offsetof(IMAGE_OPTIONAL_HEADER32, DataDirectory)
      && gPEDta->OptionalHeader.Magic == 0 && gPEDta->FileHeader.Machine == 0x014c /* IMAGE_FILE_MACHINE_I386 */)
    {
      gPEPDta = NULL;
      fprintf (stderr, " * [%s] Found PE image for I386 with zeroed NT magic\n", fninput);
    }
  否则 如果 (gPEPDta->FileHeader.SizeOfOptionalHeader >= offsetof(IMAGE_OPTIONAL_HEADER64, DataDirectory)
    && gPEPDta->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC)
    {
      gPEDta = NULL;
      fprintf (stderr, " * [%s] Found PE+ image\n", fninput);
    }
  否则
    {
      free (gDta);
      gDta = NULL;
      fprintf (stderr, "*** [%s] no PE(+) optional header\n", fninput);
      gPEPDta = NULL;
      gPEDta = NULL;
      返回 0;
    }
  返回 1;
}

静态 整数
是保留名 (常量 字符 *name)
{
  静态 常量 字符 * 常量 reserved_names[] = {
    /* PRIVATE symbols triggering LNK4104 error:
     * https://learn.microsoft.com/en-us/cpp/error-messages/tool-errors/linker-tools-warning-lnk4104
     */
    "DllCanUnloadNow",
    "DllGetClassObject",
    "DllGetClassFactoryFromClassString",
    "DllGetDocumentation",
    "DllInitialize",
    "DllInstall",
    "DllRegisterServer",
    "DllRegisterServerEx",
    "DllRegisterServerExW",
    "DllUnload",
    "DllUnregisterServer",
    "RasCustomDeleteEntryNotify",
    "RasCustomDial",
    "RasCustomDialDlg",
    "RasCustomEntryDlg",

    /* Symbols commonly used as entry points */
    "DllEntryPoint",
    "DllMain",
  };
  size_t i;

  循环 (i = 0; i < 大小(reserved_names)/大小(*reserved_names); i++)
    如果 (strcmp(name, reserved_names[i]) == 0)
      返回 1;

  返回 0;
}

静态 整数
是数据 (uint32_t va)
{
  PIMAGE_SECTION_HEADER sec;
  uint32_t sec_cnt,i;

  /* If export va is directly relocated, so it must be data.  */  
  如果 (是重定位 (va))
    返回 1;
  
  如果 (gPEDta)
    {
      sec_cnt = gPEDta->FileHeader.NumberOfSections;
      sec = IMAGE_FIRST_SECTION(gPEDta);
    }
  否则
    {
      sec_cnt = gPEPDta->FileHeader.NumberOfSections;
      sec = IMAGE_FIRST_SECTION(gPEPDta);
    }
  如果 (!sec)
    返回 0;
  循环 (i = 0;i < sec_cnt;i++)
    {
      如果 (va >= sec[i].VirtualAddress && va < (sec[i].VirtualAddress+sec[i].Misc.VirtualSize))
        中断;
    }
  如果 (i == sec_cnt)
    返回 0; 
  如果 ((sec[i].Characteristics & (IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_CNT_CODE)) != 0)
    返回 0;
  如果 ((sec[i].Characteristics & IMAGE_SCN_MEM_DISCARDABLE) != 0)
    返回 1;
  如果 ((sec[i].Characteristics & IMAGE_SCN_MEM_READ) ==0)
    返回 0;
  如果 ((sec[i].Characteristics & (IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_CNT_UNINITIALIZED_DATA | IMAGE_SCN_LNK_COMDAT)) != 0)
    返回 1;
  返回 1;
}

静态 整数
是重定位 (uint32_t va)
{
  uint32_t va_rel = 0;
  uint32_t sz_rel = 0;
  uint32_t pos;
  无符号 字符 *p;
  PIMAGE_BASE_RELOCATION brel;

  如果 (gPEDta)
    {
      如果 (gPEDta->OptionalHeader.NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_BASERELOC)
        {
          va_rel = gPEDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress;
          sz_rel = gPEDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].Size;
        }
    }
  否则
    {
      如果 (gPEPDta->OptionalHeader.NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_BASERELOC)
        {
          va_rel = gPEPDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress;
          sz_rel = gPEPDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].Size;
        }
    }
  如果 (va_rel == 0 || sz_rel < IMAGE_SIZEOF_BASE_RELOCATION)
    返回 0;
  p = (无符号 字符 *) 映射虚拟地址 (va_rel);
  循环 (pos = 0; pos < sz_rel;)
    {
      uint16_t *r;
      uint32_t nums, j;
      如果 ((sz_rel - pos) < IMAGE_SIZEOF_BASE_RELOCATION)
        中断;
      brel = (PIMAGE_BASE_RELOCATION) &p[pos];
      如果 (brel->SizeOfBlock == 0)
         中断;
      pos += IMAGE_SIZEOF_BASE_RELOCATION;
      nums = (brel->SizeOfBlock - IMAGE_SIZEOF_BASE_RELOCATION) / 2;
      r = (uint16_t *) &p[pos];
      如果 (va >= brel->VirtualAddress && va < (brel->VirtualAddress + 0x1008))
        {
          循环 (j = 0; j < nums; j++)
            {
              uint32_t relsz = 0;
              uint32_t offs = (uint32_t) (r[j] & 0xfff) + brel->VirtualAddress;
              uint16_t typ = (r[j] >> 12) & 0xf;
              如果 (typ == IMAGE_REL_BASED_HIGHADJ)
                j++;
              开关 (typ)
                {
                情况 IMAGE_REL_BASED_HIGHLOW:
                  relsz = 4;
                  中断;
                情况 IMAGE_REL_BASED_DIR64:
                  relsz = 8;
                  中断;
                }
              如果 (relsz != 0 && va >= offs && va < (offs + relsz))
                返回 1;
            }
        }
      pos += (brel->SizeOfBlock - IMAGE_SIZEOF_BASE_RELOCATION);
    }
  返回 0;
}

静态 空 *
映射虚拟地址 (uint32_t va)
{
  PIMAGE_SECTION_HEADER sec;
  uint32_t sec_cnt,sz,i;
  字符 *dptr;

  如果 (gPEDta)
    {
      sec_cnt = gPEDta->FileHeader.NumberOfSections;
      sec = IMAGE_FIRST_SECTION(gPEDta);
    }
  否则
    {
      sec_cnt = gPEPDta->FileHeader.NumberOfSections;
      sec = IMAGE_FIRST_SECTION(gPEPDta);
    }
  循环 (i = 0;i < sec_cnt;i++)
    {
      sz = sec[i].Misc.VirtualSize;
      如果 (!sz) sz = sec[i].SizeOfRawData;
      如果 (va >= sec[i].VirtualAddress && va < (sec[i].VirtualAddress+sz))
        {
          dptr = (字符 *) &gDta[va-sec[i].VirtualAddress+sec[i].PointerToRawData];
          返回 (空 *)dptr;
        }
    }
  返回 NULL;
}

/* For pep we can take the exports itself, there is no additional decoration necessary.  */
静态 空
生成PE加定义 (空)
{
  uint32_t va_exp = 0;
  uint32_t sz_exp = 0;

  如果 (gPEPDta->OptionalHeader.NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_EXPORT)
    {
      va_exp = gPEPDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
      sz_exp = gPEPDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;
    }

  读取导出表 (va_exp, sz_exp, 1);
}

静态 空
生成PE定义 (空)
{
  uint32_t va_exp = 0;
  uint32_t sz_exp = 0;
  uint32_t va_imp = 0;
  uint32_t sz_imp = 0;

  如果 (gPEDta->OptionalHeader.NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_EXPORT)
    {
      va_exp = gPEDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
      sz_exp = gPEDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;
    }

  如果 (gPEDta->OptionalHeader.NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_IMPORT)
    {
      va_imp = gPEDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress;
      sz_imp = gPEDta->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].Size;
    }

  导入32释放 ();
  读取导入表32 (va_imp, sz_imp);
  读取导出表 (va_exp, sz_exp, 0);
}

静态 空
读取导入表32 (uint32_t va_imp, uint32_t sz_imp)
{
  IMAGE_IMPORT_DESCRIPTOR *pid;
  如果 (!sz_imp || !va_imp)
    返回;
  pid = (IMAGE_IMPORT_DESCRIPTOR *) 映射虚拟地址 (va_imp);
  当 (pid != NULL && sz_imp >= 20 && pid->Name != 0 && pid->OriginalFirstThunk != 0)
    {
      uint32_t index = 0;
      PIMAGE_THUNK_DATA32 pIAT;
      PIMAGE_THUNK_DATA32 pFT;
      字符 *imp_name = (字符 *) 映射虚拟地址 (pid->Name);

      循环 (;;) {
	字符 *fctname;
	uint16_t hint;
	uint16_t ord;
	pIAT = (PIMAGE_THUNK_DATA32) 映射虚拟地址 (pid->OriginalFirstThunk + index);
	pFT = (PIMAGE_THUNK_DATA32) 映射虚拟地址 (pid->FirstThunk + index);
	如果 (pIAT->u1.Ordinal == 0 || pFT->u1.Ordinal == 0)
	  中断;
	如果 (IMAGE_SNAP_BY_ORDINAL32 (pIAT->u1.Ordinal))
	{
	  fctname = NULL;
	  hint = 0;
	  ord = IMAGE_ORDINAL32 (pIAT->u1.Ordinal);
	}
	否则
	{
	  fctname = (字符 *) 映射虚拟地址 (pIAT->u1.Function + 2);
	  hint = *((uint16_t *) 映射虚拟地址 (pIAT->u1.Function));
	  ord = 0;
	}
	导入32添加 (imp_name, fctname,
	  //pid->OriginalFirstThunk + index + gPEDta->OptionalHeader.ImageBase,
	  pid->FirstThunk + index + gPEDta->OptionalHeader.ImageBase,
	  hint, ord);
	index += 4;
      }
      sz_imp -= 20;
      va_imp += 20;
      如果 (sz_imp >= 20)
	pid = (IMAGE_IMPORT_DESCRIPTOR *) 映射虚拟地址 (va_imp);
    }
}

静态 sImportname *
导入32按地址查找 (uint32_t addr)
{
  sImportname *h = theImports;
  当 (h != NULL && h->addr_iat != addr)
    h = h->next;
  返回 h;
}

静态 空
导入32释放 (空)
{
  当 (theImports != NULL)
    {
      sImportname *h = theImports;
      theImports = theImports->next;
      如果 (h->dll)
	free (h->dll);
      如果 (h->name)
	free (h->name);
      free (h);
    }
}

静态 sImportname *
导入32添加 (常量 字符 *dll, 常量 字符 *name, uint32_t addr, uint16_t hint, uint16_t ord)
{
  sImportname *n = (sImportname *) malloc (大小 (sImportname));
  memset (n, 0, 大小 (sImportname));
  n->dll = strdup (dll);
  n->name = name ? strdup (name) : NULL;
  n->hint = hint;
  n->ord = ord;
  n->addr_iat = addr;
  n->next = theImports;
  theImports = n;
  返回 n;
}

静态 空
读取导出表 (uint32_t va_exp, uint32_t sz_exp, 整数 be64)
{
  uint32_t i;
  PIMAGE_EXPORT_DIRECTORY exp_dir;
  uint32_t *functions;
  uint16_t *ordinals;
  uint32_t *name;

  如果 (va_exp == 0 || sz_exp == 0)
    返回;
  exp_dir = (PIMAGE_EXPORT_DIRECTORY) 映射虚拟地址 (va_exp);
  PRDEBUG(" * export directory at VA = 0x%x size=0x%x\n", (无符号 整数) va_exp, (无符号 整数) sz_exp);
  fndllname = strdup ((字符 *) 映射虚拟地址 (exp_dir->Name));
  PRDEBUG(" * Name: %s\n * Base: %u\n", fndllname, (无符号 整数) exp_dir->Base);
  functions = (uint32_t *) 映射虚拟地址 (exp_dir->AddressOfFunctions);
  ordinals = (uint16_t *) 映射虚拟地址 (exp_dir->AddressOfNameOrdinals);
  name = (uint32_t *) 映射虚拟地址 (exp_dir->AddressOfNames);
  
  循环 (i = 0;i < exp_dir->NumberOfFunctions;i++)
    {
      uint32_t entryPointRVA = functions[i];
      uint32_t j;
      字符 *fname;
      uint32_t ord;
      fname = NULL;
      如果 (!entryPointRVA)
        继续;
      ord = i + exp_dir->Base;
      循环 (j = 0;j < exp_dir->NumberOfNames;j++)
        如果 (ordinals[j]==i)
          fname = (字符 *) 映射虚拟地址 (name[j]);
      如果 (entryPointRVA >= va_exp && entryPointRVA <= (va_exp + sz_exp))
        添加导出项 (ord, 0, fname,(字符 *) 映射虚拟地址 (entryPointRVA), be64, 0);
      否则
        添加导出项(ord, entryPointRVA, fname, NULL, be64, 是数据 (entryPointRVA));
    }
}

静态 空
添加导出项(uint32_t ord,uint32_t func,常量 字符 *name, 常量 字符 *forward,整数 be64,整数 beData)
{
  sExportName *exp = NULL;

  如果 (!name)
    name = "";
  如果 (!forward)
    forward = "";
  exp = (sExportName *) malloc (大小 (sExportName) + strlen (name) + strlen (forward) + 2);
  如果 (!exp)
    返回;
  exp->name = (字符 *) &exp[1];
  exp->forward = exp->name + strlen (name) + 1;
  strcpy (exp->name, name);
  strcpy (exp->forward, forward);
  exp->next = NULL;
  exp->ord = ord;
  exp->func = func;
  exp->be64 = be64;
  exp->beData = beData;
  exp->retpop = (uint32_t)-1;
  如果 (gExpTail)
    gExpTail->next = exp;
  否则
    gExp = exp;
  gExpTail = exp;
}

静态 空
输出定义 (空)
{
  sExportName *exp;
  FILE *fp;

  如果 (!fndllname || gExp == NULL)
    返回;
  如果 (!std_output)
    fp = fopen(fnoutput,"wt");
  否则
    fp = stdout;
  如果(!fp) {
    fprintf(stderr," * failed to create %s ...\n",fnoutput);
    返回;
  }
  fprintf (fp,";\n; Definition file of %s\n; Automatic generated by gendef %s\n; written by Kai Tietz 2008\n",
    fndllname, VERSION);
  如果 (有修饰符 ())
    fprintf (fp,"; The def file has to be processed by --kill-at (-k) option of dlltool or ld\n");
  fprintf (fp,";\n");
  fprintf (fp,"LIBRARY \"%s\"\nEXPORTS\n",fndllname);
  当 ((exp = gExp) != NULL)
    {
      sImportname *pimpname;
      整数 seen_ret;
      seen_ret = 1;
      gExp = exp->next;
      整数 name_has_at_suffix = 0;
      整数 name_has_fastcall = 0;
      如果 (exp->name[0] == '?' && exp->name[1] == '?')
        {
          如果 (!strncmp (exp->name, "??_7", 4))
	    exp->beData = 1;
        }
      pimpname = NULL;
      如果 (!exp->beData && !exp->be64 && exp->func != 0)
	{
	  seen_ret = 0;
	  exp->beData = 反汇编返回 (exp->func, &exp->retpop, exp->name, &pimpname, &seen_ret);
        }
      如果 (!exp->be64 && exp->retpop == (uint32_t) -1 && pimpname)
	{
	  整数 isD = 0;
	  uint32_t at = 0;
	  如果 (取符号信息 (pimpname->dll, pimpname->name, &isD, &at))
	    {
	      exp->beData = isD;
	      如果 (!isD)
		exp->retpop = at;
	    }
	}
      否则 如果 (exp->func == 0 && !exp->beData)
	{
	  整数 isD = 0;
	  uint32_t at = 0;
	  如果 (取符号信息 (exp->forward, NULL, &isD, &at))
	    {
	      exp->beData = isD;
	      如果 (!isD)
	        exp->retpop = at;
	    }
	}

      如果 (exp->be64)
        exp->retpop = 0;

      如果 (exp->name[0] == '?')
        {
          解码修饰 (fp, exp->name);
        }

      如果 ((exp->name[0] == '_' || exp->name[0] == '@') && !exp->be64 && 有修饰符())
        {
          字符 at_suffix[12];
          无符号 整数 retpop = exp->retpop != (uint32_t) -1 ? exp->retpop : 0;
          整数 name_len = strlen(exp->name);
          如果 (exp->name[0] == '_')
            {
              整数 at_suffix_len = sprintf(at_suffix, "@%u", retpop);
              如果 (name_len > at_suffix_len && memcmp(&exp->name[name_len-at_suffix_len], at_suffix, at_suffix_len) == 0)
                name_has_at_suffix = 1;
            }
          否则 如果 (exp->name[0] == '@')
            {
              如果 (retpop == 0)
                {
                  如果 (name_len > 2 && exp->name[name_len-2] == '@' && (exp->name[name_len-1] == '0' || exp->name[name_len-1] == '4' || exp->name[name_len-1] == '8'))
                    name_has_fastcall = 1;
                }
              否则
                {
                  整数 at_suffix_len = sprintf(at_suffix, "@%u", retpop+8);
                  如果 (name_len > at_suffix_len && memcmp(&exp->name[name_len-at_suffix_len], at_suffix, at_suffix_len) == 0)
                    name_has_fastcall = 1;
                }
            }
        }
      如果 (exp->name[0] == 0)
        fprintf (fp, "ord_%u", (无符号 整数) exp->ord);
      否则
        {
          常量 字符 *quote = strchr (exp->name, '.') ? "\"" : "";
          常量 字符 *import_name = exp->name;
          如果 (name_has_at_suffix)
            import_name++;
          fprintf (fp, "%s%s%s", quote, import_name, quote);
        }
      如果 (exp->retpop != (uint32_t) -1 && !exp->be64 && 有修饰符() && exp->name[0] != '?' && !name_has_at_suffix && !name_has_fastcall)
        fprintf(fp,"@%u", (无符号 整数) exp->retpop);

      如果 (exp->func == 0 && no_forward_output == 0)
	fprintf (fp, " = %s", exp->forward);
      如果 (exp->name[0] == 0)
        fprintf(fp," @%u NONAME", (无符号 整数) exp->ord);
      如果 (exp->beData)
        fprintf(fp," DATA");

      如果 (是保留名(exp->name))
        fprintf(fp, " PRIVATE");

      如果 (name_has_at_suffix || name_has_fastcall)
        {
          常量 字符 *quote = strchr (exp->name, '.') ? "\"" : "";
          fprintf(fp, " == %s%s%s", quote, exp->name, quote);
        }

      如果 (exp->retpop != (uint32_t) -1 && !exp->be64 && 有修饰符() && exp->name[0] == '?')
        fprintf(fp," ; has WINAPI (@%u)", (无符号 整数) exp->retpop);

      如果 (exp->name[0] != 0 && (exp->retpop != (uint32_t) -1 || (exp->retpop == 0 && exp->be64) || !有修饰符 ()))
	{
	}
      否则 如果 (pimpname)
        {
          如果 (pimpname->name)
            fprintf (fp, " ; Check!!! return value is from %s in %s",
              pimpname->name, pimpname->dll);
          否则
            fprintf (fp, " ; Check!!! return value is from ord %u in %s",
              (无符号 整数 )pimpname->ord, pimpname->dll);
        }
      否则 如果 (exp->func == 0 && !exp->beData)
	{
	  fprintf (fp, " ; Check!!! forwards to %s", exp->forward);
	}
      否则 如果 (seen_ret == 0 && !exp->beData)
        {
	  fprintf (fp, " ; Check!!! Couldn't determine function argument count. Function doesn't return.");
        }
      fprintf(fp,"\n");
      free (exp);
    }
  gExpTail=NULL;
  如果 (!std_output)
    fclose(fp);
}

静态 sAddresses *
初始化地址集 (空)
{
  sAddresses *r = (sAddresses*) malloc (大小 (sAddresses));
  r->max = 8;
  r->cnt = 0;
  r->ptrs = (uint32_t *) malloc (大小 (uint32_t) * 8);
  r->idx = 0;
  返回 r;
}

静态 空
销毁地址集 (sAddresses *ad)
{
  free (ad->ptrs);
  free (ad);
}

静态 整数
压入地址 (sAddresses *ad, uint32_t val)
{
  uint32_t i;

  循环 (i = 0;i < ad->cnt; i++)
    {
      如果 (ad->ptrs[i] == val)
        返回 0;
    }
  如果 (ad->max == ad->cnt)
    {
      uint32_t *p = (uint32_t *) malloc (大小 (uint32_t) * (ad->max + 8));

      memcpy (p, ad->ptrs, 大小 (uint32_t) * ad->max);
      ad->max += 8;
      free (ad->ptrs);
      ad->ptrs = p;
    }
  ad->ptrs[ad->cnt++] = val;
  返回 1;
}

静态 整数
弹出地址 (sAddresses *ad, uint32_t *val)
{
  如果 (!ad || ad->idx == ad->cnt)
    返回 0;
  ad->idx++;
  *val = ad->ptrs[ad->idx-1];
  返回 1;
}

静态 整数
有修饰符 (空)
{
  返回 (gPEDta && gPEDta->FileHeader.Machine == 0x014c /* IMAGE_FILE_MACHINE_I386 */);
}

/* exp->beData */
静态 整数
反汇编返回 (uint32_t func, uint32_t *retpop, 常量 字符 *name, sImportname **ppimpname, 整数 *seen_ret)
{
  sAddresses *seen = 初始化地址集 ();
  sAddresses *stack = 初始化地址集 ();
  uint32_t pc;
  整数 hasret = 0;
  整数 atleast_one = 0;

  如果 (!有修饰符())
  {
    *retpop = 0;
    返回 0;
  }
  *retpop = (uint32_t) -1;
  压入地址 (stack, func);

  当 (!hasret && 弹出地址 (stack,&pc))
    {
      如果 (反汇编返回内部 (pc, retpop, seen, stack, &hasret, &atleast_one, name, ppimpname))
        中断;
    }
  *seen_ret = hasret;
  销毁地址集 (seen);
  销毁地址集 (stack);
  返回 (atleast_one ? 0 : 1);
}

静态 整数
反汇编返回内部 (uint32_t pc, uint32_t *retpop, sAddresses *seen, sAddresses *stack,
		      整数 *hasret, 整数 *atleast_one, 常量 字符 *name, sImportname **ppimpname)
{
  size_t sz = 0;
  整数 code = 0,break_it = 0;
  易变 uint32_t tojmp = 0;

  当(1)
    {
      如果 (!压入地址 (seen, pc))
        返回 0;
      sz = 取助记符 (&code, pc, &tojmp, name, ppimpname) & 0xffffffff;
      如果 (!sz || code == c_ill)
        {
          PRDEBUG(" %s = 0x08%x ILL (%u) at least one==%d\n",name,
		  (无符号 整数) pc, (无符号 整数) sz,atleast_one[0]);
#if ENABLE_DEBUG == 1
      {
        无符号 字符 *ppc = (无符号 字符 *) 映射虚拟地址 (pc);
        size_t i;

        fprintf (stderr, "%s(0x%x): ",name, (无符号 整数) pc);
        循环 (i = 0;i < sz; i++)
          {
            fprintf (stderr, "%s0x%x", (i == 0 ? " ":","), ppc[i]);
          }
        fprintf (stderr, "\n");
      }
      exit (0);
#endif
          中断;
        }
#if ENABLE_DEBUG == 1
      {
        无符号 字符 *ppc = (无符号 字符 *) 映射虚拟地址 (pc);
        size_t i;

        fprintf (stderr, "%s(0x%x): ",name, (无符号 整数) pc);
        循环 (i = 0;i < sz; i++)
          {
            fprintf (stderr, "%s0x%x", (i == 0 ? " ":","), ppc[i]);
          }
        fprintf (stderr, "\n");
      }
#endif
      atleast_one[0] += 1;
      break_it = 0;
      pc += sz;
      开关(code)
        {
        情况 c_jmpnjb: 情况 c_jmpnjv:
          pc = tojmp;
          中断;
        情况 c_jxx:
          压入地址 (stack, tojmp);
          中断;
        情况 c_jmpfap: 情况 c_int3:
          break_it = 1;
          中断;
        情况 c_iret: 情况 c_retf: 情况 c_retn:
          *hasret = 1;
          如果 (assume_stdcall)
            *retpop = 0;
          返回 1;
        情况 c_retflw: 情况 c_retnlw:
          *hasret = 1;
          *retpop = tojmp;
          返回 1;
        }
      如果 (break_it)
        中断;
    }

  返回 0;
}

静态 整数 opMap2[256] = {
  c_EG,c_EG,c_EG,c_EG,c_1,c_1,c_ill,c_ill, /* 0x00-0x07 */
  c_1,c_1,c_ill,c_ill,c_ill,c_ill,c_ill,c_ill, /* 0x08-0x0f */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x10-0x17 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x18-0x1f */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_ill,c_EG,c_ill, /* 0x20-0x27 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x28-0x2f */
  c_1,c_1,c_1,c_1,c_1,c_1,c_ill,c_1, /* 0x30-0x37 */
  c_ill,c_ill,c_ill,c_ill,c_ill,c_ill,c_ill,c_ill, /* 0x38-0x3f */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x40-0x47 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x48-0x4f */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x50-0x57 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x58-0x5f */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x60-0x67 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x68-0x6f */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x70-0x77 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x78-0x7f */
  c_jxxv,c_jxxv,c_jxxv,c_jxxv,c_jxxv,c_jxxv,c_jxxv,c_jxxv, /* 0x80-0x87 */
  c_jxxv,c_jxxv,c_jxxv,c_jxxv,c_jxxv,c_jxxv,c_jxxv,c_jxxv, /* 0x88-0x8f */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x90-0x97 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x98-0x9f */
  c_1,c_1,c_1,c_EG,c_EGlb,c_EG,c_ill,c_ill, /* 0xa0-0xa7 */
  c_1,c_1,c_1,c_EG,c_EGlb,c_EG,c_EG,c_EG, /* 0xa8-0xaf */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0xb0-0xb7 */
  c_EG,c_1,c_EGlb,c_EG, c_EG,c_EG,c_EG,c_EG, /* 0xb8-0xbf */
  c_EG,c_EG,c_EGlb,c_EG,c_EGlb,c_EGlb,c_EGlb,c_EG, /* 0xc0-0xc7 */
  c_1,c_1,c_1,c_1,c_1,c_1,c_1,c_1, /* 0xc8-0xcf */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0xd0-0xd7 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0xd8-0xdf */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0xe0-0xe7 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0xe8-0xef */
  c_ill,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0xf0-0xf7 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_ill /* 0xf8-0xff */
};

静态 整数 opMap1[256] = {
  c_EG,c_EG,c_EG,c_EG,c_lb,c_lv,c_1,c_1, /* 0x00-0x07 */
  c_EG,c_EG,c_EG,c_EG,c_lb,c_lv,c_1,c_0f, /* 0x08-0x0f */
  c_EG,c_EG,c_EG,c_EG,c_lb,c_lv,c_1,c_1, /* 0x10-0x17 */
  c_EG,c_EG,c_EG,c_EG,c_lb,c_lv,c_1,c_1, /* 0x18-0x1f */
  c_EG,c_EG,c_EG,c_EG,c_lb,c_lv,c_1,c_1, /* 0x20-0x27 */
  c_EG,c_EG,c_EG,c_EG,c_lb,c_lv,c_1,c_1, /* 0x28-0x2f */
  c_EG,c_EG,c_EG,c_EG,c_lb,c_lv,c_1,c_1, /* 0x30-0x37 */
  c_EG,c_EG,c_EG,c_EG,c_lb,c_lv,c_1,c_1, /* 0x38-0x3f */
  c_1,c_1,c_1,c_1,c_1,c_1,c_1,c_1, /* 0x40-0x47 */
  c_1,c_1,c_1,c_1,c_1,c_1,c_1,c_1, /* 0x48-0x4f */
  c_1,c_1,c_1,c_1,c_1,c_1,c_1,c_1, /* 0x50-0x57 */
  c_1,c_1,c_1,c_1,c_1,c_1,c_1,c_1, /* 0x58-0x5f */
  c_1,c_1,c_EG,c_EG,c_1,c_1,c_op,c_ad, /* 0x60-0x67 */
  c_lv,c_EGlv,c_lb,c_EGlb,c_1,c_1,c_1,c_1, /* 0x68-0x6f */
  c_jxx,c_jxx,c_jxx,c_jxx,c_jxx,c_jxx,c_jxx,c_jxx, /* 0x70-0x77 */
  c_jxx,c_jxx,c_jxx,c_jxx,c_jxx,c_jxx,c_jxx,c_jxx, /* 0x78-0x7f */
  c_EGlb,c_EGlv,c_EGlb,c_EGlb,c_EG,c_EG,c_EG,c_EG, /* 0x80-0x87 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0x88-0x8f */
  c_1,c_1,c_1,c_1,c_1,c_1,c_1,c_1, /* 0x90-0x97 */
  c_1,c_1,c_callfar,c_1,c_1,c_1,c_1,c_1, /* 0x98-0x9f */
  c_O,c_O,c_O,c_O,c_1,c_1,c_1,c_1, /* 0xa0-0xa7 */
  c_lb,c_lv,c_1,c_1,c_1,c_1,c_1,c_1, /* 0xa8- 0xaf */
  c_2,c_2,c_2,c_2,c_2,c_2,c_2,c_2, /* 0xb0-0xb7 */
  c_lv,c_lv,c_lv,c_lv,c_lv,c_lv,c_lv,c_lv, /* 0xb8-0xbf */
  c_EGlb,c_EGlb,c_retnlw,c_retn,c_EG,c_EG,c_EGlb,c_EGlv, /* 0xc0-0xc7 */
  c_4,c_1,c_retflw,c_retf,c_int3,c_2,c_1,c_iret, /* 0xc8-0xcf */
  c_EG,c_EG,c_EG,c_EG,c_2,c_2,c_1,c_1, /* 0xd0-0xd7 */
  c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG,c_EG, /* 0xd8-0xdf */
  c_jxx,c_jxx,c_jxx,c_jxx,c_2,c_2,c_2,c_2, /* 0xe0-0xe7 */
  c_calljv,c_jmpnjv,c_jmpfap,c_jmpnjb,c_1,c_1,c_1,c_1, /* 0xe8-0xef */
  c_1,c_1,c_1,c_1, c_1,c_1,c_EGg3b,c_EGg3v, /* 0xf0-0xf7 */
  c_1,c_1,c_1,c_1,c_1,c_1,c_g4,c_g4 /* 0xf8-0xff */
};

#if ENABLE_DEBUG == 1

#define MAX_INSN_SAVE	20

静态 空
进入保存指令 (无符号 字符 *s, 无符号 字符 b)
{
  整数 i;
  循环 (i=0;i<MAX_INSN_SAVE-1;i++)
    s[i]=s[i+1];
  s[MAX_INSN_SAVE-1]=b;
}

静态 空
打印保存指令 (常量 字符 *name, 无符号 字符 *s)
{
  整数 i;
  
  PRDEBUG("From %s: ",name);
  循环 (i=0;i<MAX_INSN_SAVE;i++)
  {
    PRDEBUG("%s0x%x",(i!=0 ? "," : ""), (无符号 整数) s[i]);
  }
}
#endif

静态 size_t
取助记符(整数 *aCode,uint32_t pc,易变 uint32_t *jmp_pc, __attribute__((unused)) 常量 字符 *name, sImportname **ppimpname)
{
#if ENABLE_DEBUG == 1
  静态 无符号 字符 lw[MAX_INSN_SAVE];
#endif
  无符号 字符 *p;
  整数 addr_mode = 1;
  整数 oper_mode = 1;
  size_t sz = 0;
  无符号 字符 b;
  整数 tb1;

  循环(;;) {
    p = (无符号 字符 *) 映射虚拟地址 (pc + sz);
    如果 (!p) { *aCode=c_ill; 返回 0; }
    b = p[0];
    如果 (b==0x26 || b==0x2e || b==0x36 || b==0x3e || b==0x64 || b==0x65)
      ++sz;
    否则 如果 (b==0x66) { oper_mode^=1; sz++; }
    否则 如果 (b==0x67) { addr_mode^=1; sz++; }
    否则 如果 (b==0xf2 || b==0xf3 || b==0xf0) sz++;
    否则 中断;
  }
  sz++;
  tb1=opMap1[(无符号 整数) b];
  
redo_switch:
#if ENABLE_DEBUG == 1
  如果 (tb1!=c_ill) { 进入保存指令(lw,b); }
#endif
  开关 (tb1) {
  情况 c_ill:
#if ENABLE_DEBUG == 1
    打印保存指令 (name, lw);
    PRDEBUG(" 0x%x illegal ", (无符号 整数) b);
#endif
    *aCode=c_ill; 返回 0;
  情况 c_4: sz++;/* fallthru */
  情况 c_3: sz++;/* fallthru */
  情况 c_lb:
  情况 c_2: sz++;/* fallthru */
  情况 c_retn: 情况 c_retf:
  情况 c_iret: 情况 c_int3:
  情况 c_ad: 情况 c_op:
  情况 c_1: *aCode=tb1; 返回 sz;
  情况 c_lv:
    如果 (oper_mode) sz+=4;
    否则 sz+=2;
    *aCode=tb1; 返回 sz;
  情况 c_O: 情况 c_calljv:
    如果 (addr_mode) sz+=4;
    否则 sz+=2;
    *aCode=tb1; 返回 sz;
  情况 c_EG: 情况 c_EGlv: 情况 c_EGlb: 情况 c_g4: 情况 c_EGg3v: 情况 c_EGg3b:
    p = (无符号 字符 *) 映射虚拟地址 (pc + sz);
    sz++;
    如果 (!p) { *aCode=c_ill; 返回 0; }
    b = p[0];
#if ENABLE_DEBUG == 1
    进入保存指令(lw,b);
#endif
    如果 (addr_mode) {
      如果((b&0xc0)!=0xc0 && (b&0x7)==4)
        {
          p = (无符号 字符 *) 映射虚拟地址 (pc + sz);
          如果 (!p) { *aCode=c_ill; 返回 0; }
#if ENABLE_DEBUG == 1
	  进入保存指令(lw,p[0]);
#endif
          b&=~0x7; b|=(p[0]&7);
	  sz+=1;
	}
      如果((b&0xc0)==0 && (b&7)==5)
        {
	  /* Here we check if for jmp instruction it points to an IAT entry.  */
	  如果(tb1==c_g4 && ((b&0x38)==0x20 || (b&0x38)==0x28))
	    {
	      uint32_t vaddr;
	      sImportname *inss;
	      vaddr = *((uint32_t *) 映射虚拟地址 (pc + sz));
	      inss = 导入32按地址查找 (vaddr);
	      如果 (inss)
		*ppimpname = inss;
	    }
	  sz+=4;
        }
      否则 如果((b&0xc0)==0x40)
	sz+=1;
      否则 如果((b&0xc0)==0x80)
	sz+=4;
    } 否则 {
      如果((b&0xc0)==0) {
	如果((b&0x07)==6) sz+=2;
      } 否则 如果((b&0xc0)==0x40)
	sz+=1;
      否则 如果((b&0xc0)==0x80)
	sz+=2;
    }
    如果 (tb1==c_EGlv) sz+=(oper_mode ? 4 : 2);
    否则 如果(tb1==c_EGlb) sz++;
    否则 如果(tb1==c_g4) {
      如果 ((b&0x38)==0x20 || (b&0x38)==0x28)
	tb1=c_int3;
      否则 如果((b&0x38)==0x38)
        tb1=c_ill;
    } 否则 如果 (tb1==c_EGg3v || tb1==c_EGg3b) {
      开关 (((b&0x38)>>3)) {
      情况 1:
      情况 0: sz+= (tb1==c_EGg3v ? (oper_mode ? 4 : 2) : 1); 中断;
      默认: 中断;
      }
    }
    *aCode=tb1; 返回 sz;
  情况 c_jxx: 情况 c_jmpnjb:
    p = (无符号 字符 *) 映射虚拟地址 (pc + sz);
    如果 (!p) { *aCode=c_ill; 返回 0; }
    b = p[0];
    sz++;
    jmp_pc[0]=(uint32_t) pc + (uint32_t) sz;
    如果 ((b&0x80)!=0)
      jmp_pc[0] = jmp_pc[0] + (((uint32_t) b) | 0xffffff00);
    否则
      jmp_pc[0] = jmp_pc[0] + (uint32_t) b;
    *aCode=tb1; 返回 sz;
  情况 c_jmpnjv:
  情况 c_jxxv: 
    p = (无符号 字符 *) 映射虚拟地址 (pc + sz);
    如果 (!p) { *aCode=c_ill; 返回 0; }
    如果 (oper_mode) { jmp_pc[0]=*((uint32_t *)p); sz+=4; }
    否则 {
      jmp_pc[0]=(uint32_t) *((uint16_t *)p);
      如果 ((jmp_pc[0]&0x8000)!=0) jmp_pc[0]|=0xffff0000;
      sz+=2;
    }
    jmp_pc[0]+=(uint32_t) pc+(uint32_t) sz;
#if ENABLE_DEBUG == 1
    如果 ((jmp_pc[0]&0xff000000)!=0) {
      打印保存指令 (name, lw);
      PRDEBUG(" 0x%x illegal ", (无符号 整数) b);
      PRDEBUG("jmp(cond) 0x%x (sz=%x,pc=%x,off=%x) ",
	      jmp_pc[0], (无符号 整数) sz,(无符号 整数) pc,
              (无符号 整数) (jmp_pc[0]-(sz+pc)));
    }
#endif
    *aCode=(tb1==c_jxxv ? c_jxx : tb1);
    返回 sz;
  情况 c_0f:
    p = (无符号 字符 *) 映射虚拟地址 (pc + sz);
    如果 (!p) { *aCode=c_ill; 返回 0; }
    b = p[0];
    sz++;
    tb1=opMap2[b];
    跳转 redo_switch;
  情况 c_jmpfap:
    sz+=4; 如果(oper_mode) sz+=2;
    *aCode=tb1; 返回 sz;
  情况 c_callfar:
    sz+=4; 如果(oper_mode) sz+=2;
    *aCode=tb1; 返回 sz;
  情况 c_retflw: 情况 c_retnlw:
    p = (无符号 字符 *) 映射虚拟地址 (pc + sz);
    如果 (!p) { *aCode=c_ill; 返回 0; }
    jmp_pc[0]=*((uint16_t*) p);
    sz+=2;
    *aCode=tb1;
#if ENABLE_DEBUG == 1
    如果 (jmp_pc[0]>0x100 || jmp_pc[0]&3) {
      打印保存指令 (name, lw);
      PRDEBUG(" 0x%x illegal ", (无符号 整数) b);
      PRDEBUG("ret dw 0x%x (sz=%x) ", (无符号 整数) jmp_pc[0], (无符号 整数) sz);
    }
#endif
    返回 sz;
  默认:
    PRDEBUG(" * opcode 0x%x (tbl=%d) unknown\n", (无符号 整数) b, tb1);
    sz=0; *aCode=c_ill; 中断;
  }
  返回 sz;
}

静态 空
解码修饰 (FILE *fp, 常量 字符 *n)
{
#ifdef HAVE_LIBMANGLE
  libmangle_gc_context_t *gc = libmangle_generate_gc ();
  libmangle_tokens_t ptok;
#endif
  如果 (!fp || !n || *n == 0)
    返回;
#ifdef HAVE_LIBMANGLE
  ptok = libmangle_decode_ms_name (gc, n);
  如果 (ptok)
    {
      字符 *h = libmangle_sprint_decl (ptok);
      如果 (h)
	{
	  fprintf (fp, "; %s\n", h);
	  free (h);
	}
    }
  libmangle_release_gc (gc);
#endif
}

// 入口符号 main 保留为中文函数 主函数 的链接别名。
整数 main(整数 argc, 字符 **argv) __attribute__((alias("主函数")));
