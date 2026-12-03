/*
    genidl - Generate interface listing from a Portable Executable.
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
#include "genidl_readpe.h"
#include "genidl_typeinfo.h"
#include "genidl_typinfo.h"
#include "fsredir.h"

/* Configure globals.  */
整数 show_dump_too = 0;
整数 generate_header = 0;
整数 is_verbose = 0;

/* Process files.  */
size_t file_args_cnt = 0;
字符 **file_args = NULL;
常量 字符 *basedumpname = "";

静态 字符 *取IDL基名 (常量 字符 *file);

#ifdef REDIRECTOR
静态 整数 use_redirector = 0; /* Use/Disable FS redirector */
#endif

静态 空
显示用法 (空)
{
  fprintf (stderr, "Usage: genidl [OPTION]... [FILE]...\n");
  fprintf (stderr, "Dumps IDL information from typelib data found in PE32/PE32+ executables and\n"
                   "TLB files.\n");
  fprintf (stderr, "\n");
  fprintf (stderr, "Options:\n"
    "  -b ARG, --basedumpname=ARG\n"
    "                           Specify ARG as prefix of generated idl files.\n"
    "  -H, --header				Generate header\n"
    "  -d, --dump               Dump additional internal debugging information.\n"
    "  -v, --verbose            Show additional status prints.\n"
    "  -h, --help               Show this help.\n"
#ifdef REDIRECTOR
    "  -r, --disable-fs-redirector\n"
    "                           Disable Win64 FS redirection, for 32-bit\n"
    "                           gendef on 64-bit Windows\n"
#endif
  );
  fprintf (stderr, "\nReport bugs to <mingw-w64-public@lists.sourceforge.net>\n");
  exit (1);
}

静态 整数
解析参数 (整数 argc, 字符 **argv)
{
  整数 seen_error = 0;
  如果 (!argc)
    返回 -1;
  file_args = (字符 **) malloc (大小 (字符 *) * argc);
  当 (argc > 0)
    {
      字符 *h = *argv;
      如果 (h[0]  == '-')
	{
	  h++;
	  开关 (*h) {
      情况 '-': /* Long arguments section */
        h++;
        开关 (*h) {
		情况 'H':
		  generate_header = 1;
		  中断;
        情况 'd':
            如果(! strcmp (h, "dump"))
                {
                    show_dump_too = 1;
                    中断;
                }
            否则
                跳转 unknown_fail;
        情况 'h':
        	如果 (!strcmp (h, "header"))
        	  {
				  generate_header = 1;
				  中断;
			  }
            如果 (!strcmp (h, "help")) 返回 -2;
            跳转 unknown_fail;
        情况 'v':
	    如果 (! strcmp (h, "verbose"))
	       is_verbose++;
	    否则
	      跳转 unknown_fail;
	    中断;
        情况 'b':
            如果 (! strncmp(h, "basedumpname=", 13))
                {
                    basedumpname = &(h[13]);
                    中断;
                }
            否则
                跳转 unknown_fail;
#ifdef REDIRECTOR
        情况 'r':
            如果(! strcmp (h, "disable-fs-redirector"))
                {
                    use_redirector = 1;
                    中断;
                }
            否则
                跳转 unknown_fail;
#endif
        默认: 跳转 unknown_fail;
        }
        中断;
        /* Short arguments section */
	  情况 'd':
	    如果 (h[1] == 0)
	      show_dump_too = 1;
	    否则
	      跳转 unknown_fail;
	    中断;
	  情况 'h':
	    如果 (h[1] == 0)
	      返回 -2;
	       跳转 unknown_fail;
	  情况 'b':
	    如果 (h[1] == 0)
	      {
		basedumpname = *(++argv);
		--argc;
		中断;
	      }
	    跳转 unknown_fail;
	  情况 'v':
	    如果 (h[1] != 0)
	      跳转 unknown_fail;
	    is_verbose++;
	    中断;
#ifdef REDIRECTOR
	  情况 'r':
	    如果 (h[1] != 0)
	      跳转 unknown_fail;
	    use_redirector = 1;
	    中断;
#endif
	  默认:
unknown_fail:
	    fprintf (stderr, "Option %s' is unknown.\n", *argv);
	    seen_error = 1;
	    中断;
	  }
	}
      否则
	{
	  file_args[file_args_cnt++] = *argv;
	}
      --argc;
      ++argv;
    }
  如果 (seen_error || file_args_cnt == 0)
    返回 -2;
  返回 0;
}

整数 主函数(整数 argc,字符 **argv)
{
  FILE *fp,*gp;
  长整型 p;
  int32_t be64;
  size_t len;
  size_t i;
  无符号 字符 *dta = NULL;
  读取配置 ("./genidl.conf");
  如果 (解析参数 (--argc, ++argv) < 0)
    {
       显示用法 ();
    }
#ifdef REDIRECTOR
  doredirect(use_redirector);
#endif
  循环 (i = 0; i < file_args_cnt; i++)
    {
      字符 s[1024], *idl_basename,*org_basename;
      整数 start, end;
      gp = fopen (file_args[i], "rb");
      如果 (!gp)
	{
	  fprintf (stderr, "Failed to open file ,%s'.\n", file_args[i]);
	  继续;
	}
      p = 是PE文件 (gp, &be64);

      如果 (is_verbose)
        fprintf (stderr, "Found PE at %ld (%s bits)\n", p, !be64 ? "32" : "64");

      end = PE类型库资源数 (gp);

      如果 (is_verbose)
	fprintf (stderr, "Contains %d typelib resource(s)\n", end);
      org_basename = 取IDL基名 (file_args[i]);
      idl_basename = strdup (org_basename);
      如果 (strrchr (idl_basename, '.') != NULL)
	*strrchr (idl_basename, '.') = 0;

      循环 (start = 0; start < end; start++)
	{
	  读取PE类型库资源 (gp, start, &dta, &len);
	  如果 (generate_header == 0)
	  {
	    如果 (end != 1)
	      sprintf (s, "%s%s_%d.idl", idl_basename, basedumpname, start);
	    否则
	      sprintf (s, "%s%s.idl", idl_basename, basedumpname);
	    fp = fopen (s, "wb");
	    如果 (fp)
	      {
		sTI2TypLib *tl = 类型库初始化 (dta, (size_t) len);
		如果 (tl)
	      {
		类型库输出IDL (fp, tl, org_basename);
		类型库销毁 (tl);
	      }
	      如果 (show_dump_too)
		转储信息 (fp, dta, len);
	      fclose (fp);
	    }
	}
	否则 如果 (generate_header == 1)
	{
	    如果 (end != 1)
	      sprintf (s, "%s%s_%d.h", idl_basename, basedumpname, start);
	    否则
	      sprintf (s, "%s%s.h", idl_basename, basedumpname);
	    fp = fopen (s, "wb");
	    如果 (fp)
		  {
		    sTI2TypLib *tl = 类型库初始化 (dta, (size_t) len);
		    如果 (tl)
		  {
		    类型库输出头 (fp, tl, org_basename);
		    类型库销毁 (tl);
		  }
		  fclose (fp);
		}
	    }
	}
	free (idl_basename);
	free (org_basename);
	fclose (gp);
      }
  /* genidl_save_config_fp (stderr); */
  保存配置 ("./genidl.conf");
  返回 0;
}

静态 字符 *
取IDL基名 (常量 字符 *file)
{
  字符 *h, *p;
  如果 (!file || *file == 0)
    返回 strdup ("");
  h = strrchr (file, '\\');
  p = strrchr (file, '/');
  如果 (!h && !p)
    h = strdup (file);
  否则 如果 (!h)
    h = strdup (p + 1);
  否则 如果 (!p)
    h = strdup (h + 1);
  否则 如果 (p < h)
    h = strdup (h + 1);
  否则
    h = strdup (p + 1);
  字符串转小写 (h);
  返回 h;
}

字符 *
字符串转小写 (字符 *s)
{
  字符 *h = s;
  如果 (!h)
    返回 NULL;
  当 (*h != 0)
    {
      如果 (h[0] >= 'A' && h[0] <= 'Z')
        h[0] = (h[0] - 'A') + 'a';
      ++h;
    }

  返回 s;
}

/* 入口符号 main 保留为中文函数 主函数 的链接别名。  */
整数 main (整数 argc, 字符 **argv) 属性((别名("主函数")));
