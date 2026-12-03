/*
    genpeimg - Modify Portable Executable flags and properties.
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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "img.h"

静态 常量 结构体 SUBSYSTEM_MAPPING {
  常量 字符 * 常量 name;
  常量 无符号 短整型 value;
} SUBSYSTEMS[] = {
  { "BOOT_APPLICATION", 16 },
  { "CONSOLE", 3 },
  { "EFI_APPLICATION", 10 },
  { "EFI_BOOT_SERVICE_DRIVER", 11},
  { "EFI_ROM", 13 },
  { "EFI_RUNTIME_DRIVER", 12},
  { "NATIVE", 1 },
  { "POSIX", 7 },
  { "WINDOWS", 2 },
  /* not listed on MS doc page for /SUBSYSTEM option to LINK */
  { "OS2", 5 },
  { "NATIVE_WINDOWS9X", 8 },
  { "WINDOWS_CE", 9 },
  { "XBOX", 14 },
  { "UNKNOWN", 0 },
  { NULL, 0 }
};

无符号 短整型 set_pe_hdr_chara = 0;
无符号 短整型 mask_pe_hdr_chara = 0xffff;
无符号 短整型 set_pe_opt_hdr_dll_chara = 0;
无符号 短整型 mask_pe_opt_hdr_dll_chara = 0xffff;
无符号 短整型 set_subsystem = 0xffff;
整数 dump_information = 0;
静态 字符 *file_name = NULL;

静态 空 属性((不返回))
显示用法 (空)
{
  常量 结构体 SUBSYSTEM_MAPPING *p;

  fprintf (stderr, "genpeimg [options] files...\n");
  fprintf (stderr, "\nOptions:\n"
    " -p  Takes as addition argument one or more of the following\n"
    "     options:\n"
    "  +<flags> and/or -<flags>\n"
    "  flags are: l, r, n, s, u\n"
    "    l: large-address-aware (only valid for 32-bit)\n"
    "    r: removable-run-from-swap\n"
    "    n: new-run-from-swap\n"
    "    s: system\n"
    "    u: up-system-only\n");
  fprintf (stderr,
    " -d  Takes as addition argument one or more of the following\n"
    "     options:\n"
    "  +<flags> and/or -<flags>\n"
    "  flags are: e, d, f, n, i, s, b, a, w, c, t\n"
    "    e: high entropy va\n"
    "    d: dynamic base\n"
    "    f: force integrity\n"
    "    n: nx compatible\n"
    "    i: no-isolation\n"
    "    s: no-SEH\n"
    "    b: no-bind\n"
    "    a: app-container\n"
    "    w: WDM-driver\n"
    "    c: control-flow-guard\n"
    "    t: terminal-server-aware\n");
  fprintf (stderr,
    " -s  Sets the image subsystem to the specified value\n");
  循环 (p = &SUBSYSTEMS[0]; p->name; ++p)
    fprintf (stderr, "    %s\n", p->name);
  fprintf (stderr,
    "    or an integer value\n");
  fprintf (stderr,
    " -h: Show this page.\n"
    " -x: Dump image information to stdout\n");
  exit (0);
}

静态 整数
解析参数 (整数 argc, 字符 **argv)
{
  整数 has_file = 0;
  整数 has_error = 0;
  当 (argc-- > 0)
    {
      常量 结构体 SUBSYSTEM_MAPPING *p;
      整数 is_pos = 1;
      字符 *h = *argv++;
      如果 (h[0] != '-')
        {
	  has_file = 1;
	  file_name = h;
	  继续;
	}
      开关 (h[1])
        {
	情况 'p':
	  如果 (h[2] != 0)
	    跳转 error_point;
	  如果 (argc == 0)
	    {
	      fprintf (stderr, "Missing argument for -p\n");
	      显示用法 ();
	    }
	  h = *argv++; argc--;
	  当 (*h != 0)
	    {
	      如果 (*h == '-') is_pos = 0;
	      否则 如果 (*h == '+') is_pos = 1;
	      否则 如果 (*h == 'l')
		{
		  如果 (is_pos)
		    set_pe_hdr_chara |= 0x20;
		  否则
		    mask_pe_hdr_chara &= ~0x20;
		}
	      否则 如果 (*h == 'r')
		{
		  如果 (is_pos)
		    set_pe_hdr_chara |= 0x400;
		  否则
		    mask_pe_hdr_chara &= ~0x400;
		}
	      否则 如果 (*h == 'n')
		{
		  如果 (is_pos)
		    set_pe_hdr_chara |= 0x800;
		  否则
		    mask_pe_hdr_chara &= ~0x800;
		}
	      否则 如果 (*h == 's')
		{
		  如果 (is_pos)
		    set_pe_hdr_chara |= 0x1000;
		  否则
		    mask_pe_hdr_chara &= ~0x1000;
		}
	      否则 如果 (*h == 'u')
		{
		  如果 (is_pos)
		    set_pe_hdr_chara |= 0x4000;
		  否则
		    mask_pe_hdr_chara &= ~0x4000;
		}
	      否则
		{
		  fprintf (stderr, "Unknown flag-option '%c' for -p\n", *h);
		  has_error = 1;
		}
	      ++h;
	    }
	  中断;
	情况 'd':
	  如果 (h[2] != 0)
	    跳转 error_point;
	  如果 (argc == 0)
	    {
	      fprintf (stderr, "Missing argument for -d\n");
	      显示用法 ();
	    }
	  h = *argv++; argc--;
	  当 (*h != 0)
	    {
	      开关 (*h)
	        {
		情况 '-': is_pos = 0; 中断;
		情况 '+': is_pos = 1; 中断;
		情况 'e':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x20;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x20;
		  中断;
		情况 'd':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x40;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x40;
		  中断;
		情况 'f':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x80;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x80;
		  中断;
		情况 'n':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x100;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x100;
		  中断;
		情况 'i':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x200;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x200;
		  中断;
		情况 's':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x400;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x400;
		  中断;
		情况 'b':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x800;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x800;
		  中断;
		情况 'a':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x1000;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x1000;
		  中断;
		情况 'w':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x2000;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x2000;
		  中断;
		情况 'c':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x4000;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x4000;
		  中断;
		情况 't':
		  如果 (is_pos) set_pe_opt_hdr_dll_chara |= 0x8000;
		  否则 mask_pe_opt_hdr_dll_chara &= ~0x8000;
		  中断;
		默认:
		  fprintf (stderr, "Unknown flag-option '%c' for -d\n", *h);
		  has_error = 1;
		  中断;
		}
	      ++h;
	    }
	  中断;
	情况 's':
	  如果 (h[2] != 0)
	    跳转 error_point;
	  如果 (argc == 0)
	    {
	      fprintf (stderr, "Missing argument for -s\n");
	      显示用法 ();
	    }
	  h = *argv++; argc--;

	  循环 (p = &SUBSYSTEMS[0]; p->name; ++p)
	    {
	      如果 (0 == strcasecmp (h, p->name))
	        {
		  set_subsystem = p->value;
		  中断;
		}
	    }
	  如果 (p->name == NULL)
	    {
	      无符号 长整型 ulparam = strtoul (h, &h, 0);
	      /* TODO: support ",major.minor" suffix? */
	      如果 (*h != 0)
		{
		  fprintf (stderr, "Unknown subsystem '%s' for -s\n", *(argv-1));
		  has_error = 1;
		}
	      如果 (ulparam >= 0xffff)
		{
		  fprintf (stderr, "Subsystem '%s' out of range for -s\n", *(argv-1));
		  has_error = 1;
		}
	      set_subsystem = (无符号 短整型)ulparam;
	    }
	  中断;
	情况 'x':
	  如果 (h[2] == 0)
	    {
	      dump_information = 1;
	      中断;
	    }
	  跳转 error_point;
	情况 'h':
	  如果 (h[2] == 0)
	    显示用法 ();
	  /* fallthru */
	默认:
error_point:
	  fprintf (stderr, "Unknown option ,%s'\n", h);
	  has_error = 1;
	  中断;
	}
    }
  如果 (has_error)
    显示用法 ();
  如果 (!has_file)
    {
      fprintf (stderr, "File argument missing\n");
      显示用法 ();
    }
  返回 1;
}

整数 主函数 (整数 argc, 字符 **argv)
{
  pe_image *pe;
  --argc, ++argv;
  解析参数 (argc, argv);

  pe = PE映像加载 (file_name);
  如果 (!pe)
    {
      fprintf (stderr, "File not found, or no PE-image\n");
      返回 0;
    }

  如果 (dump_information)
    PE映像显示 (pe, stdout);
  /* First we need to do actions which aren't modifying image's size.  */
  PE映像设置头特征 (pe, set_pe_hdr_chara, mask_pe_hdr_chara);
  PE映像设置DLL特征 (pe, set_pe_opt_hdr_dll_chara, mask_pe_opt_hdr_dll_chara);
  如果 (set_subsystem != 0xffff)
    PE映像设置子系统 (pe, set_subsystem);
  如果 (pe->pimg->is_modified)
    pe->pimg->want_save = 1;
  PE映像释放 (pe);
  返回 0;
}

// 入口符号 main 保留为中文函数 主函数 的链接别名。
整数 main (整数 argc, 字符 **argv) 属性((别名("主函数")));
