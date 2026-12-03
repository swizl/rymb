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

#include "genidl_cfg.h"

#define TOK_NAME  256
#define TOK_DIGIT 257
#define TOK_STRING 258

静态 sCfgLib *生成配置库 (常量 字符 *);
静态 sCfgLib *有配置库 (常量 字符 *, 整数);
静态 sCfgAlias *生成配置库别名 (sCfgLib *, 常量 字符 *);
静态 sCfgAlias *有配置库别名 (sCfgLib *, 常量 字符 *);
静态 sCfgItem *有配置库条目 (sCfgLib *, 常量 字符 *);
静态 sCfgItem *生成配置库条目 (sCfgLib *, 常量 字符 *, 常量 字符 *);

静态 整数 读字符 (空);
静态 空 取字符缓冲 (整数 r);
静态 整数 取字符位置 (空);
静态 整数 添加字符 (整数 r);
#if 0
静态 空 删除字符 (空);
#endif
静态 空 清空字符缓冲 (空);
静态 空 打印错误 (常量 字符 *fmt, ...);
静态 整数 词法分析 (空);

静态 FILE *conf_fp = NULL;
静态 整数 last_ch = -1;
静态 整数 line_no = 1;
静态 整数 seen_eof = 0;
静态 字符 *l_buffer = NULL;
静态 size_t l_max, l_cur;

静态 sCfgLib *cfg_head = NULL;
静态 整数 is_modified = 0;

静态 sCfgItem *
有配置库条目 (sCfgLib *c, 常量 字符 *name)
{
  sCfgItem *h;
  如果 (!c || c->item == NULL)
    返回 NULL;
  h = c->item;
  做 {
    如果 (!strcmp (h->name, name))
      返回 h;
    h = h->next;
  } 当 (h != NULL);
  返回 NULL;
}

静态 sCfgItem *
生成配置库条目 (sCfgLib *c, 常量 字符 *name, 常量 字符 *type)
{
  sCfgItem *a, *p = NULL, *e = c->item;
  整数 is_new = 0;
  a = 有配置库条目 (c, name);
  如果 (!a)
    {
      a = (sCfgItem *) malloc (大小 (sCfgItem) + strlen (name) + 1);
      memset (a, 0, 大小 (sCfgItem));
      strcpy (a->name, name);
      is_new = 1;
    }
  is_modified = 1;
  如果 (a->type != NULL)
    free (a->type);
  a->type = strdup (type);
  如果 (!is_new)
    返回 a;
  当 (e != NULL)
    {
      p = e;
      e = e->next;
    }
  如果 (!p)
    c->item = a;
  否则
    p->next = a;
  返回 a;
}

静态 sCfgAlias *
生成配置库别名 (sCfgLib *c, 常量 字符 *name)
{
  sCfgAlias *p, *e;
  sCfgAlias *a = 有配置库别名 (c, name);
  如果 (a)
    返回 a;
  a = (sCfgAlias *) malloc (大小 (sCfgAlias) + strlen (name) + 1);
  memset (a, 0, 大小 (sCfgAlias));
  strcpy (a->name, name);
  p = NULL; e = c->alias;
  当 (e != NULL)
    {
      p = e;
      e = e->next;
    }
  如果 (!p)
    c->alias = a;
  否则
    p->next = a;
  is_modified = 1;
  返回 a;
}

静态 sCfgAlias *
有配置库别名 (sCfgLib *c, 常量 字符 *name)
{
  sCfgAlias *a = (c ? c->alias : NULL);
  当 (a != NULL)
    {
      如果 (!strcmp (a->name, name))
        返回 a;
      a = a->next;
    }
  返回 NULL;
}

静态 sCfgLib *
有配置库 (常量 字符 *name, 整数 withAlias)
{
  sCfgLib *r = cfg_head;
  当 (r != NULL)
    {
      如果 (!strcmp (r->name, name))
        返回 r;
      如果 (withAlias && 有配置库别名 (r, name) != NULL)
        返回 r;
      r = r->next;
    }
  返回 NULL;
}

静态 sCfgLib *
生成配置库 (常量 字符 *name)
{
  sCfgLib *r, *p, *e;
  如果 ((r = 有配置库 (name, 0)) != NULL)
    返回 r;
  r = (sCfgLib *) malloc (大小 (sCfgLib) + strlen (name) + 1);
  memset (r, 0, 大小 (sCfgLib));
  strcpy (r->name, name);
  p = NULL; e = cfg_head;
  当 (e != NULL)
    {
      p = e; e = e->next;
    }
  如果 (!p) cfg_head = r;
  否则 p->next = r;
  is_modified = 1;
  返回 r;
}

静态 空
打印错误 (常量 字符 *fmt, ...)
{
  va_list argp;
  va_start (argp, fmt);
  fprintf (stderr, "configfile at ");
  如果 (l_buffer[0] == 0 && seen_eof)
    fprintf (stderr, "end of file");
  否则 如果 (l_buffer[0] == 0)
    fprintf (stderr, "start of file");
  否则
    fprintf (stderr, "line %d near ,%s'", line_no, l_buffer);
  fprintf (stderr, ": ");
  vfprintf (stderr, fmt, argp);
  va_end (argp);
}

静态 整数
词法分析 (空)
{
  整数 r;

rescan:
  清空字符缓冲 ();
  做 {
   r = 读字符 ();
  } 当 (r >= 0 && r <= 0x20);

  如果 (r == -1)
    返回 -1;
  如果 (r == '/' && 取字符位置 () == '*')
    {
      读字符 ();
      当 ((r=读字符 ()) != -1)
        {
	  如果 (r == '*' && 取字符位置 () == '/')
            {
	      读字符 ();
	      中断;
	    }
        }
      跳转 rescan;
    }
  否则 如果 (r == '/' && 取字符位置 () == '/')
    {
      当 ((r=读字符 ()) != -1)
        {
          如果 (r == '\n')
	    中断;
        }
      跳转 rescan;
    }
  如果 (r == '_' || (r >= 'a' && r <= 'z') || (r >= 'A' && r <= 'Z'))
    {
      取字符缓冲 (r);
      做 {
	添加字符 (读字符 ());
	r = 取字符位置 ();
      } 当 (r == '_' || (r >= 'a' && r <= 'z') || (r >= 'A' && r <= 'Z')
	       || (r >= '0' && r <= '9') || r == '$' || r == '.');
      返回 TOK_NAME;
    }
  如果 (r >= '0' && r <= '9')
    {
      添加字符 (r);
      如果 (r == '0')
	{
	  开关 (取字符位置 ()) {
	    情况 'x': 情况 'X': 添加字符 (读字符 ()); 中断;
	    情况 'o': 情况 'O': 添加字符 (读字符 ()); 中断;
	    情况 'b': 情况 'B': 添加字符 (读字符 ()); 中断;
	    默认:
	      中断;
	  }
	}
      返回 TOK_DIGIT;
    }
  如果 (r == '"')
    {
      当 ((r = 取字符位置 ()) != -1 && r != '"' && r != '\n')
	添加字符 (读字符 ());
      如果 (r != '"')
	打印错误 ("Missing '\"' at end of string.\n");
      否则
	读字符 ();
      返回 TOK_STRING;
    }
  添加字符 (r);
  开关 (r)
  {
  情况 '=': 情况 '{': 情况 '}': 情况 ',':
  情况 ';':
    返回 r;
  默认:
    中断;
  }
  打印错误 ("Illegal character found.\n");
  跳转 rescan;
}
   
静态 空
清空字符缓冲 (空)
{
  l_cur = 0;
  l_buffer[0] = 0;
}

#if 0
静态 空
删除字符 (空)
{
  如果 (l_cur == 0)
    返回;
  --l_cur;
  l_buffer[l_cur] = 0;
}
#endif

静态 整数
添加字符 (整数 r)
{
  如果 (r == -1)
    返回 r;
  如果 (l_cur == l_max)
    {
      字符 *h = (字符 *) realloc (l_buffer, l_max + 129);
      如果 (!h)
        abort ();
      l_max += 128;
    }
  l_buffer[l_cur++] = (字符) r;
  l_buffer[l_cur] = 0;
  返回 r;
}

静态 整数
取字符位置 (空)
{
  整数 r = last_ch;
  如果 (r != -1)
    返回 r;
  r = 读字符 ();
  如果 (r != -1)
    取字符缓冲 (r);
  返回 r;
}

静态 空
取字符缓冲 (整数 r)
{
  如果 (r == '\n')
    line_no--;
  last_ch = r;
}

静态 整数
读字符 (空)
{
  整数 r;
  如果 ((r = last_ch) == -1)
    {
       字符 ch;
       如果 (seen_eof || feof (conf_fp))
         返回 -1;
       如果 (fread (&ch, 1, 1, conf_fp) != 1)
         返回 -1;
       r = ((整数) ch) & 0xff;
    }
  否则
    last_ch = -1;
  如果 (r == '\r')
    r = 读字符 ();
  如果 (r == '\n')
    line_no++;
  返回 r;
}

静态 字符 **
解析导出 (sCfgLib *cfg, 整数 *re, 常量 字符 *tname)
{
  字符 **ret = NULL;
  整数 r = 词法分析 ();
  如果 (r == '=')
    r = 词法分析 ();
  如果 (r != '{')
    {
      打印错误 ("Missing '{' for alias in ,%s'\n", tname);
      *re = r;
      返回 ret;
    }
  当 ((r = 词法分析 ()) != -1)
    {
      如果 (r == '}')
	中断;
      如果 (r == ',' || r == ';')
	继续;
      如果 (r == TOK_NAME || r == TOK_STRING)
	{
	  字符 *left = strdup (l_buffer);

	  r = 词法分析 ();
	  如果 (r == ',' || r == '=')
	    r = 词法分析 ();
	  如果 (r != TOK_NAME && r != TOK_STRING)
	    {
	      打印错误 ("Expected in export second string.\n");
	    }
	  否则
	    {
	      生成配置库条目 (cfg, left, l_buffer);
	    }
	  free (left);
	}
      否则
	打印错误 ("Ignore token in alias of ,%s'.\n", tname);
    }
  返回 ret;
}

静态 字符 **
解析别名 (sCfgLib *cfg, 整数 *re, 常量 字符 *tname)
{
  字符 **ret = NULL;
  整数 r = 词法分析 ();
  如果 (r == '=')
    r = 词法分析 ();
  如果 (r != '{')
    {
      打印错误 ("Missing '{' for alias in ,%s'\n", tname);
      *re = r;
      返回 ret;
    }
  当 ((r = 词法分析 ()) != -1)
    {
      如果 (r == '}')
	中断;
      如果 (r == ',' || r == ';')
	继续;
      如果 (r == TOK_NAME || r == TOK_STRING)
	{
	  生成配置库别名 (cfg, l_buffer);
	}
      否则
	打印错误 ("Ignore token in alias of ,%s'.\n", tname);
    }
  返回 ret;
}

静态 整数
解析子表 (常量 字符 *tname)
{
  字符 **alias = NULL;
  字符 **exps;
  整数 r = 词法分析 ();
  sCfgLib *cfg = 生成配置库 (tname);
  当 (r != '}')
    {
      如果 (r == ';')
	{
	  r = 词法分析 ();
	  继续;
	}
      如果 (r != TOK_NAME)
      {
	打印错误 ("Unknown content in ,%s'\n", tname);
	中断;
      }
      如果 (strcmp (l_buffer, "alias")  == 0)
        {
	  alias = 解析别名 (cfg, &r, tname);
	  如果 (r == -1)
	    中断;
        }
      否则 如果 (strcmp (l_buffer, "export") == 0)
        {
	  exps = 解析导出 (cfg, &r, tname);
	  如果 (r == -1)
	    中断;
        }
      否则
      {
	打印错误 ("Unknown command %s in ,%s'\n", l_buffer, tname);
	当 ((r = 词法分析 ()) != -1 && r != ';');
      }
      r = 词法分析 ();
    }
  如果 (r != '}')
    {
    }
  返回 r;
}

静态 整数
解析表 (空)
{
  字符 *table_name;
  整数 r = 词法分析 ();

  如果 (r == ';')
    返回 0;

  开关 (r)
    {
    情况 TOK_NAME:
    情况 TOK_STRING:
      table_name = strdup (l_buffer);
      中断;
    情况 -1:
      返回 -1;
    默认:
      打印错误 ("Unexpected token.\n");
      返回 0;
    }
  r = 词法分析 ();
  如果 (r == '=')
    r = 词法分析 ();
  如果 (r != '{')
    {
      打印错误 ("Missing '{' after ,%s'\n", table_name);
      free (table_name);
      返回 0;
    }
  r = 解析子表 (table_name);
  如果 (r != '}')
    打印错误 ("Missing '}' at end of ,%s'\n", table_name);
  free (table_name);
  返回 0;
}

静态 空
解析语句 (空)
{
  整数 r;

  当 ((r = 解析表 ()) != -1)
  {
  }
}


整数
读取配置 (常量 字符 *fname)
{
  如果 (!fname)
    返回 -1;
  conf_fp = fopen (fname, "rb");
  如果 (!conf_fp)
    返回 -1;
  l_buffer = (字符 *) malloc (129);
  如果 (!l_buffer)
    {
      fclose (conf_fp);
      返回 -1;
    }
  l_max = 128;
  l_cur = 0;
  l_buffer[0] = 0;
  line_no = 1;
  seen_eof = 0;
  解析语句 ();
  is_modified = 0;
  free (l_buffer);
  fclose (conf_fp);
  返回 0;
}

整数
保存配置 (常量 字符 *file)
{
  FILE *fp;
  整数 ret;

  如果 (!配置已修改 ())
    返回 1;
  如果 (!file)
    返回 0;
  fp = fopen (file, "wb");
  ret = !保存配置到文件 (fp);
  如果 (fp)
    fclose (fp);
  is_modified = 0;
  返回 ret;
}

整数
保存配置到文件 (FILE *fp)
{
  sCfgLib *h = cfg_head;
  sCfgAlias *alias;
  sCfgItem *item;

  如果 (!fp)
    返回 1;
  fprintf (fp, "/* Configuration of genidl tool.  */\n");
  如果 (!h)
    返回 0;
  做 {
    alias = h->alias;
    item = h->item;
    fprintf (fp, "\"%s\" = {\n", h->name);
    如果 (alias)
      {
        fprintf (fp,"  alias = {\n");
        做 {
          fprintf (fp, "    \"%s\"%s\n", alias->name, (alias->next != NULL ? "," : ""));
          alias = alias->next;
        } 当 (alias);
        fprintf (fp, "  };\n");
      }
    如果 (item)
      {
        fprintf (fp, "  export = {\n");
        做 {
          fprintf (fp, "    \"%s\" = \"%s\";\n", item->name, item->type);
          item = item->next;
        } 当 (item);
        fprintf (fp, "  };\n");
      }
    fprintf (fp, "};\n\n");
    h = h->next;
  } 当 (h != NULL);
  返回 0;
}

整数
配置已修改 (空)
{
  返回 is_modified;
}

整数
添加库 (常量 字符 *lib)
{
  如果 (!lib || *lib == 0)
    返回 0;
  如果 (生成配置库 (lib))
    返回 1;
  返回 0;
}

整数
添加库别名 (常量 字符 *lib, 常量 字符 *alias)
{
  sCfgLib *l;
  如果 (!lib || *lib == 0 || !alias || *alias == 0)
    返回 0;
  l = 生成配置库 (lib);
  如果 (!l)
    返回 0;
  如果 (生成配置库别名 (l, alias))
    返回 1;
  返回 0;
}

整数
添加库条目 (常量 字符 *lib, 常量 字符 *name, 常量 字符 *typ)
{
  sCfgLib *l;
  如果 (!lib || *lib == 0 || !name || *name == 0 || !typ || *typ == 0)
    返回 0;
  l = 生成配置库 (lib);
  如果 (!l)
    返回 0;
  如果 (生成配置库条目 (l, name, typ))
    返回 1;
  返回 0;
}

常量 字符 *
查找类型 (常量 字符 *lib, 常量 字符 *name)
{
  sCfgLib *l;
  sCfgItem *h;
  字符 *is_tlb;

  如果 (!lib || *lib == 0)
    返回 NULL;
  is_tlb = strstr (lib, ".tlb");
  如果 (is_tlb)
    {
      sCfgLib *r = cfg_head;
      当 (r != NULL)
	{
	  如果 (!strcmp (r->name, lib))
	    {
	      sCfgAlias *a = r->alias;
	      当 (a != NULL)
		{
		  常量 字符 *rs = 查找类型 (a->name, name);
		  如果 (rs != NULL)
		    返回 rs;
		  a = a->next;
		}
	    }
	  r = r->next;
	}
      返回 NULL;
    }
  l = 有配置库 (lib, 1);
  如果 (!l)
    返回 NULL;
  h = 有配置库条目 (l, name);
  如果 (!h)
    返回 NULL;
  返回 h->type;
}

整数
删除库条目 (常量 字符 *lib)
{
  sCfgLib *l;
  sCfgItem *h;
  如果 (!lib || *lib == 0)
    返回 0;
  l = 生成配置库 (lib);
  如果 (!l)
    返回 1;
  如果 (l->item == NULL)
    返回 1;
  当 ((h = l->item) != NULL)
    {
      l->item = h->next;
      如果 (h->type)
        free (h->type);
      free (h);
    }
  返回 1;
}
