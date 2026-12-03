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
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "img.h"

file_image *
文件映像创建 (空)
{
  file_image *r = (file_image *) malloc (大小 (file_image));
  如果 (r)
    memset (r, 0, 大小 (file_image));
  返回 r;
}

静态 空
文件映像释放内容 (file_image *pimg)
{
  如果 (!pimg)
    返回;
  如果 (pimg->data)
    free (pimg->data);
  如果 (pimg->filename)
    free (pimg->filename);
  memset (pimg, 0, 大小 (file_image));
}

空
文件映像释放 (file_image *pimg)
{
  如果 (!pimg)
    返回;
  如果 (pimg->want_save && pimg->is_modified)
    文件映像另存为 (pimg, pimg->filename, pimg->data_len);
  文件映像释放内容 (pimg);
  free (pimg);
}

整数 文件映像加载 (file_image *pimg, 常量 字符 *fname)
{
  FILE *fp;
  size_t r;

  fp = fopen (fname, "rb");
  如果 (!pimg || !fp)
    返回 0;
  文件映像释放内容 (pimg);
  pimg->filename = strdup (fname);
  如果 (pimg->filename == NULL)
    {
      fclose (fp);
      返回 0;
    }
  fseek (fp, 0, SEEK_END);
  pimg->data_len = (size_t) ftell (fp);
  fseek (fp, 0, SEEK_SET);
  如果 (pimg->data_len == FIMG_POS_END)
    {
      fclose (fp);
      文件映像释放内容 (pimg);
      返回 0;
    }
  如果 (pimg->data_len == 0)
    {
      fclose (fp);
      返回 1;
    }
  pimg->data = (无符号 字符 *) malloc (pimg->data_len);
  如果 (pimg->data == NULL)
    {
      fclose (fp);
      文件映像释放内容 (pimg);
      返回 0;
    }
  r = fread (pimg->data, 1, pimg->data_len, fp);
  fclose (fp);
  返回 r == pimg->data_len;
}

整数
文件映像改名 (file_image *pimg, 常量 字符 *newfname)
{
  字符 *n = NULL;
  如果 (!pimg)
    返回 0;
  如果 (newfname)
    {
      n = strdup (newfname);
      如果 (!n)
        返回 0;
    }
  如果 (pimg->filename)
    free (pimg->filename);
  pimg->filename = n;
  返回 1;
}

整数
文件映像另存为 (file_image *pimg, 常量 字符 *fname, size_t length)
{
  FILE *fp;

  如果 (!fname || *fname == 0)
    返回 0;
  fp = fopen (fname, "wb");
  如果 (!fp)
    返回 0;
  如果 (length != 0)
    fwrite (pimg->data, 1, length, fp);
  fclose (fp);
  pimg->is_modified = 0;
  返回 1;
}

整数 文件映像保存 (file_image *pimg)
{
  返回 文件映像另存为 (pimg, pimg->filename, pimg->data_len);
}

file_image *
文件映像克隆 (常量 file_image *pimg)
{
  file_image *r = 文件映像创建 ();

  如果 (!r)
    返回 NULL;
  r->filename = (pimg->filename ? strdup (pimg->filename) : NULL);
  如果 (pimg->filename && r->filename == NULL)
    {
      文件映像释放 (r);
      返回 NULL;
    }
  r->data_len = pimg->data_len;
  如果 (r->data_len)
    {
      r->data = (无符号 字符 *) malloc (r->data_len);
      如果 (r->data == NULL)
        {
	  文件映像释放 (r);
	  返回 NULL;
	}
      memcpy (r->data, pimg->data, r->data_len);
    }
  r->is_modified = 1;
  r->want_save = 0;
  返回 r;
}

整数
文件映像调整大小 (file_image *pimg, size_t new_size)
{
  无符号 字符 *h;
  如果 (!pimg)
    返回 0;
  如果 (pimg->data_len >= new_size)
    {
      pimg->data_len = new_size;
      pimg->is_modified = 1;
      返回 1;
    }
  h = (无符号 字符 *) realloc (pimg->data, new_size);
  如果 (!h)
    返回 0;
  pimg->data = h;
  memset (h + pimg->data_len, 0, (new_size - pimg->data_len));
  pimg->data_len = new_size;
  pimg->is_modified = 1;
  返回 1;
}
  
整数
文件映像替换 (file_image *pimg, 常量 空 *dta, size_t pos, size_t length)
{
  size_t end = pos + length;
  如果 (end > pimg->data_len)
    {
      如果 (!文件映像调整大小 (pimg, end))
        返回 0;
    }
  如果 (!length)
    返回 1;
  如果 (!dta)
    memset (pimg->data + pos, 0, length);
  否则
    memcpy (pimg->data + pos, dta, length);
  pimg->is_modified = 1;
  返回 1;
}

整数
文件映像插入 (file_image *pimg, 常量 空 *dta, size_t pos, size_t length)
{
  size_t new_size, old_end, sv_len = length;
  如果 (!pimg)
    返回 0;
  new_size = pimg->data_len + length;
  如果 (pos > pimg->data_len)
    length += pos - pimg->data_len;
  如果 (!length)
    返回 1;
  old_end = pimg->data_len;
  如果 (!文件映像调整大小 (pimg,new_size))
    返回 0;
  如果 (pos < old_end)
    memmove (pimg->data + pos + length, pimg->data + pos, (old_end - pos));
  如果 (!dta && sv_len)
    memset (pimg->data + pos, 0, sv_len);
  否则 如果 (dta && sv_len)
    memcpy (pimg->data + pos, dta, sv_len);
  pimg->is_modified = 1;
  返回 1;
}

整数
文件映像删除 (file_image *pimg, size_t pos, size_t length)
{
  size_t emax = pos + length;
  如果 (!pimg)
    返回 0;
  如果 (pos > pimg->data_len)
    返回 1;
  如果 (emax > pimg->data_len)
    length = pimg->data_len - pos;
  如果 (!length)
    返回 1;
  如果 (pimg->data_len > (pos + length))
    memmove (pimg->data + pos, pimg->data + pos + length, (pimg->data_len - (pos + length)));
  文件映像调整大小 (pimg, pimg->data_len - length);
  返回 1;
}

无符号 字符
文件映像取字节 (常量 file_image *pimg, size_t pos)
{
  如果 (!pimg || pos >= pimg->data_len)
    返回 0;
  返回 pimg->data[pos];
}

整数
文件映像置字节 (file_image *pimg, 无符号 字符 val, size_t pos)
{
  返回 文件映像替换 (pimg, &val, pos, 1);
}

无符号 短整型
文件映像取短整型 (常量 file_image *pimg, size_t pos, 整数 big_endian)
{
  无符号 短整型 r, r1;
  r = (无符号 短整型) 文件映像取字节 (pimg, pos);
  r1 = (无符号 短整型) 文件映像取字节 (pimg, pos + 1);
  如果 (big_endian)
    r <<= 8;
  否则
    r1 <<= 8;
  返回 r | r1;
}

整数
文件映像置短整型 (file_image *pimg, 无符号 短整型 val, size_t pos, 整数 big_endian)
{
  整数 r = 1;
  如果 (big_endian)
    {
      r &= 文件映像置字节 (pimg, (无符号 字符) ((val >> 8) & 0xff), pos);
      r &= 文件映像置字节 (pimg, (无符号 字符) (val & 0xff), pos + 1);
    }
  否则
    {
      r &= 文件映像置字节 (pimg, (无符号 字符) ((val >> 8) & 0xff), pos + 1);
      r &= 文件映像置字节 (pimg, (无符号 字符) (val & 0xff), pos);
    }
  返回 r;
}

无符号 整数
文件映像取整数 (常量 file_image *pimg, size_t pos, 整数 big_endian)
{
  无符号 整数 r1, r2;
  r1 = (无符号 整数) 文件映像取短整型 (pimg, pos, big_endian);
  r2 = (无符号 整数) 文件映像取短整型 (pimg, pos + 2, big_endian);
  如果 (big_endian)
    r1 <<= 16;
  否则
    r2 <<= 16;
  返回 r1 | r2;
}

整数
文件映像置整数 (file_image *pimg, 无符号 整数 val, size_t pos, 整数 big_endian)
{
  整数 r = 1;
  如果 (big_endian)
    {
      r &= 文件映像置短整型 (pimg, (无符号 短整型) ((val >> 16) & 0xffff), pos, 1);
      r &= 文件映像置短整型 (pimg, (无符号 短整型) (val & 0xffff), pos + 2, 1);
    }
  否则
    {
      r &= 文件映像置短整型 (pimg, (无符号 短整型) ((val >> 16) & 0xffff), pos + 2, 0);
      r &= 文件映像置短整型 (pimg, (无符号 短整型) (val & 0xffff), pos, 0);
    }
  返回 r;
}

无符号 长整型 长整型
文件映像取长整数 (常量 file_image *pimg, size_t pos, 整数 big_endian)
{
  无符号 长整型 长整型 r1, r2;

  r1 = (无符号 长整型 长整型) 文件映像取整数 (pimg, pos, big_endian);
  r2 = (无符号 长整型 长整型) 文件映像取整数 (pimg, pos + 4, big_endian);
  如果 (big_endian)
    r1 <<= 32;
  否则
    r2 <<= 32;
  返回 r1 | r2;
}

整数 文件映像置长整数 (file_image *pimg, 无符号 长整型 长整型 val, size_t pos, 整数 big_endian)
{
  整数 r = 1;
  如果 (big_endian)
    {
      r &= 文件映像置整数 (pimg, (无符号 短整型) ((val >> 32) & 0xffffffffULL), pos, 1);
      r &= 文件映像置整数 (pimg, (无符号 短整型) (val & 0xffffffffULL), pos + 4, 1);
    }
  否则
    {
      r &= 文件映像置整数 (pimg, (无符号 短整型) ((val >> 32) & 0xffffffffULL), pos + 4, 1);
      r &= 文件映像置整数 (pimg, (无符号 短整型) (val & 0xffffffffULL), pos, 1);
    }
  返回 r;
}

空
文件映像显示统计 (常量 file_image *pimg)
{
  fprintf (stderr, "fimg: %p", pimg);
  如果 (pimg)
    {
      fprintf (stderr, "{ data:%p, len:%#"PRIxPTR", name:\"%s\", mod:%s, want_save:%s }",
        pimg->data, pimg->data_len, (pimg->filename ? pimg->filename : "<unnamed>"),
        pimg->is_modified ? "yes" : "no",
        pimg->want_save ? "yes" : "no");
    }
  fprintf (stderr, "\n");
}

空
文件映像转储内存 (常量 file_image *pimg, size_t len, FILE *out)
{
  size_t off = 0, i;
  如果 (!pimg)
    返回;
  当 (off < len)
    {
      fprintf (out, "%#08"PRIXPTR":", off);
      循环 (i = 0; i < 16 && off < len; i++, off++)
        {
	  fprintf (out," %02X", 文件映像取字节 (pimg, off));
	}
      fprintf (out,"\n");
    }
}

#if 0
整数 主函数 (整数 argc,字符 **argv)
{
  file_image *p = 文件映像创建 ();
  如果 (!文件映像加载 (p, argv[0]))
    {
      fprintf (stderr, "Failed to load %s\n", argv[0]);
      文件映像释放 (p);
      返回 0;
    }
  文件映像显示统计 (p);
  文件映像转储内存 (p, 32, stderr);
  fprintf (stderr, "Remove leading 4 bytes\n");
  文件映像删除 (p, 0, 4);
  文件映像显示统计 (p);
  文件映像转储内存 (p, 32, stderr);
  fprintf (stderr, "Remove at pos 2 the next 10 bytes\n");
  文件映像删除 (p, 2, 10);
  文件映像显示统计 (p);
  文件映像转储内存 (p, 32, stderr);
  fprintf (stderr, "Remove at end-pos the next 10 bytes\n");
  文件映像删除 (p, p->data_len, 10);
  文件映像显示统计 (p);
  文件映像转储内存 (p, 32, stderr);
  文件映像释放 (p);
  返回 1;
}
#endif
