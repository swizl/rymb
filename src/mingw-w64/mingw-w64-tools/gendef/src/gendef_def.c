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
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>
#include "compat_string.h"
#include "gendef.h"

类型定义 结构体 sImpDef {
  结构体 sImpDef *next;
  字符 *name;
  字符 *data;
  size_t length;
} sImpDef;

静态 sImpDef *theImpDef = NULL;

类型定义 结构体 sDefPaths {
  结构体 sDefPaths *next;
  字符 path[1];
} sDefPaths;

静态 sDefPaths *thePathDefs;
静态 整数 theIncludeCurrentDir = 1;

静态 整数 查找定义路径 (常量 字符 *path);
静态 整数 追加定义路径 (常量 字符 *path);

静态 sImpDef *已加载定义 (常量 字符 *);
静态 sImpDef *加载定义 (常量 字符 *);
静态 FILE *打开定义文件 (常量 字符 *name);
静态 uint32_t 按文本取32位无符号 (常量 字符 *txt);

整数
取符号信息 (常量 字符 *dllname, 常量 字符 *symbolname, 整数 *isData, uint32_t *at)
{
  字符 *r1 = NULL, *r2 = NULL, *def;
  sImpDef *id;
  size_t symlen;
  整数 ret = 0;

  如果 (!dllname)
    返回 0;
  如果 (!symbolname || *symbolname == 0)
    {
      字符 *h = strchr (dllname, '.');
      如果 (!h)
	返回 0;
      r1 = strdup (h + 1);
      如果 (*r1 == '#')
	{
	  r2 = (字符 *) malloc (strlen (r1) + 5);
	  sprintf (r2, "ord_%s", r1 + 1);
	  free (r1);
	  r1 = r2;
	}
      symbolname = r1;
      r2 = (字符 *) malloc (strlen (dllname) + 5);
      strcpy (r2, dllname);
      strcpy (strchr (r2, '.'), ".dll");
      dllname = r2;
    }
  def = (字符 *) malloc (strlen (dllname) + 5);
  strcpy (def, dllname);
  strlwr (def);
  如果 (strchr (def, '.') == NULL)
    strcat (def, ".def");
  否则
    strcpy (strchr (def, '.'), ".def");
  symlen = strlen (symbolname);
  id = 加载定义 (def);
  如果 (id)
    {
      字符 *t = id->data;
      当 (t != NULL && *t != 0)
	{
	  t = strchr (t, '\n');
	  如果 (t)
	    t++;
	  如果 (t && strncmp (t, symbolname, symlen) == 0)
	    {
	      如果 ((t[symlen] > 0 && t[symlen] <= 0x20) || t[symlen] == '@')
		{
		  t += symlen + 1;
		  *at = 按文本取32位无符号 (t);
		  当 (*t != 0 && *t != '\n')
		    {
		      如果 (!strncmp (t, "DATA", 4))
			{
			  *isData = 1;
			  中断;
			}
		      t++;
		    }
		  ret = 1;
		  中断;
		}

	    }
	}
    }
  如果 (def)
    free (def);
  如果 (r2 != NULL && r1 != r2)
    free (r2);
  如果 (r1 != NULL)
    free (r1);
  返回 ret;
}

静态 FILE *
打开定义文件 (常量 字符 *name)
{
  sDefPaths *l = thePathDefs;
  FILE *fp;
  如果 (theIncludeCurrentDir && (fp = fopen (name, "rb")) != NULL)
    返回 fp;
  当 (l != NULL)
    {
      字符 *h = (字符 *) malloc (strlen (name) + strlen (l->path) + 1);
      如果 (h)
	{
	  strcpy (h, l->path);
	  strcat (h, name);
	  fp = fopen (h, "rb");
	  free (h);
	  如果 (fp)
	    返回 fp;
	}
      l = l->next;
    }
  返回 NULL;
}

静态 sImpDef *
加载定义 (常量 字符 *name)
{
  sImpDef *n;
  FILE *fp;
  字符 *lname;
  size_t len;
  字符 *txt;
  如果 (!name || *name == 0)
    返回 NULL;
  lname = strdup (name);
  如果 (!lname)
    返回 NULL;
  strlwr (lname);
  n = 已加载定义 (lname);
  如果 (n)
    {
      free (lname);
      返回 n;
    }
  fp = 打开定义文件 (name);
  如果 (!fp)
    {
      free (lname);
      返回 NULL;
    }
  fseek (fp, 0, SEEK_END);
  len = (size_t) ftell (fp);
  fseek (fp, 0, SEEK_SET);
  txt = (字符 *) malloc (len + 1);
  如果 (!txt)
    {
      fclose (fp);
      free (lname);
      返回 NULL;
    }
  如果 ((size_t) fread (txt, 1, len, fp) != len)
    {
      fclose (fp);
      free (lname);
      free (txt);
      返回 NULL;
    }
  fclose (fp);
  txt[len] = 0;

  n = (sImpDef *) malloc (大小 (sImpDef));
  如果 (!n)
    {
      free (lname);
      free (txt);
      返回 NULL;
    }
  memset (n, 0, 大小 (sImpDef));
  n->name = lname;
  n->data = txt;
  n->length = len;
  n->next = theImpDef;
  theImpDef = n;
  返回 n;
}

静态 sImpDef *
已加载定义 (常量 字符 *dname)
{
  sImpDef *h = theImpDef;
  当 (h != NULL)
    {
      如果 (!strcasecmp (h->name, dname))
	中断;
      h = h->next;
    }
  返回 h;
}

静态 uint32_t
按文本取32位无符号 (常量 字符 *txt)
{
  uint32_t ret = 0;
  当 (*txt != 0 && *txt >= '0' && *txt <= '9')
    {
      ret *= 10;
      ret += (uint32_t) (txt[0] - '0');
      ++txt;
    }
  返回 ret;
}

整数
添加符号定义路径 (常量 字符 *path)
{
  如果 (查找定义路径 (path))
    返回 1;
  返回 追加定义路径 (path);
}

静态 整数
查找定义路径 (常量 字符 *path)
{
  字符 *h, *p;
  sDefPaths *l = thePathDefs;
  如果 (!l)
    返回 0;
  h = (字符 *) malloc (strlen (path) + 2);
  如果 (!h)
    返回 0;
  strcpy (h, path);
  循环 (p = h; *p != 0; p++)
    如果 (p[0] == '\\')
      p[0] = '/';
  如果 (p != h && p[-1] != '/')
    strcat (p, "/");
  当 (l != NULL)
    {
      如果 (!strcmp (l->path, h))
        {
	  free (h);
	  返回 1;
        }
      l = l->next;
    }
  free (h);
  返回 0;
}

静态 整数
追加定义路径 (常量 字符 *path)
{
  字符 *h, *p;
  sDefPaths *l;
  h = (字符 *) malloc (strlen (path) + 2);
  如果 (!h)
    返回 0;
  strcpy (h, path);
  循环 (p = h; *p != 0; p++)
    如果 (p[0] == '\\')
      p[0] = '/';
  如果 (p != h && p[-1] != '/')
    strcat (p, "/");
  l = (sDefPaths *) malloc (大小 (sDefPaths) + strlen (h) + 1);
  如果 (!l)
    {
      free (h);
      返回 0;
    }
  memset (l, 0, 大小 (sDefPaths));
  strcpy (l->path, h);
  free (h);
  l->next = thePathDefs;
  thePathDefs = l;
  返回 1;
}

空 禁用当前目录查找 (空)
{
  theIncludeCurrentDir = 0;
}
