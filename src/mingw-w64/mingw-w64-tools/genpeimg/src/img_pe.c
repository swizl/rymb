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

pe_image *
PE映像加载 (常量 字符 *fname)
{
  pe_image *r;
  file_image *fi = 文件映像创建 ();
  如果 (!fi)
    返回 NULL;
  如果 (!文件映像加载 (fi, fname))
    {
      文件映像释放 (fi);
      返回 NULL;
    }
  如果 ((r = PE映像创建 (fi)) != NULL)
    返回 r;
  文件映像释放 (fi);
  返回 NULL;
}

静态 size_t
查找PE头 (file_image *fi)
{
  无符号 字符 m1, m2;
  整数 lfanew;
  m1 = 文件映像取字节 (fi, 0);
  m2 = 文件映像取字节 (fi, 1);
  如果 (m1 == 'P' && m2 == 'E')
    {
      fprintf (stderr, "Starts with PE\n");
      返回 0;
    }
  如果 (m1 != 'M' || m2 != 'Z')
    返回 FIMG_POS_END;
  如果 (fi->data_len < 256)
    返回 FIMG_POS_END;
  lfanew = (整数) 文件映像取整数 (fi, 60, 0);
  如果 (lfanew <= 0 || (size_t) lfanew >= fi->data_len)
    返回 FIMG_POS_END;
  m1 = 文件映像取字节 (fi, lfanew);
  m2 = 文件映像取字节 (fi, lfanew + 1);
  如果 (m1 != 'P' || m2 != 'E')
    返回 FIMG_POS_END;
  m1 = 文件映像取字节 (fi, lfanew + 2);
  m2 = 文件映像取字节 (fi, lfanew + 3);
  如果 (m1 != 0 || m1 != m2)
    返回 FIMG_POS_END;
  返回 (size_t) lfanew;
}

空
PE映像设置头特征 (pe_image *pe, 无符号 短整型 set, 无符号 短整型 mask)
{
  无符号 短整型 flgs;
  如果 (pe->is_64bit && (mask & 0x20) == 0)
    {
      fprintf (stderr, " Can't remove for PE+ the large-address-aware flag\n");
      mask |= 0x20;
    }
  flgs = pe->pe_filehdr.characteristics;
  flgs &= mask;
  flgs |= set;
  如果 (flgs == pe->pe_filehdr.characteristics)
    返回;
  PEIMG_SET_USHORT (pe, 22, flgs);
}

静态 整数
填充PE信息 (pe_image *pe)
{
  /* File header is 24 bytes long.  */
  pe->pe_filehdr.machine = PEIMG_GET_USHORT (pe, 4);
  pe->pe_filehdr.numsecs = PEIMG_GET_USHORT (pe, 6);
  pe->pe_filehdr.timestamp =  PEIMG_GET_UINT (pe, 8);
  pe->pe_filehdr.pointer2SymTab = PEIMG_GET_UINT (pe, 12);
  pe->pe_filehdr.numSyms = PEIMG_GET_UINT (pe, 16);
  pe->pe_filehdr.szOptHdr = PEIMG_GET_USHORT (pe, 20);
  pe->pe_filehdr.characteristics = PEIMG_GET_USHORT (pe, 22);
  开关 (pe->pe_filehdr.machine)
    {
    情况 0x14c: /* i386 */
    情况 0x1c4: /* ARMNT */
      pe->is_64bit = 0;
      pe->is_bigendian = 0;
      中断;
    情况 0x8664: /* x64 */
    情况 0xaa64: /* ARM64 */
      pe->is_64bit = 1;
      pe->is_bigendian = 0;
      中断;
    默认:
      fprintf (stderr, "PE image for machince 0x%x not supported\n", pe->pe_filehdr.machine);
      返回 0;
    }
  pe->optional_hdr_pos = 24;
  开关 (PEIMG_GET_USHORT (pe, 24))
    {
    情况 0x10b:
      如果 (pe->is_64bit == 0)
        中断;
      fprintf (stderr, "PE+ image has invalid 32-bit optional header.\n");
      返回 0;
    情况 0x20b:
      如果 (pe->is_64bit)
        中断;
      fprintf (stderr, "PE image has invalid 64-bit optional header.\n");
      返回 0;
    默认:
      fprintf (stderr, "PE image has unknown optional header with magic 0x%x.\n",
        PEIMG_GET_USHORT (pe, 24));
      返回 0;
    }
  pe->section_list = pe->optional_hdr_pos + pe->pe_filehdr.szOptHdr;
  pe->section_list_sz = ((size_t) pe->pe_filehdr.numsecs) * 40;
  返回 1;
}

pe_image *
PE映像创建 (file_image *pimg)
{
  size_t pe_hdr;
  pe_image *r;
  如果 (!pimg)
    返回 NULL;
  pe_hdr = 查找PE头 (pimg);
  如果 (pe_hdr == FIMG_POS_END)
    返回 NULL;
  /* So we might have found a PE-image.  */
  r = (pe_image *) malloc (大小 (pe_image));
  如果 (!r)
    返回 NULL;
  memset (r, 0, 大小 (pe_image));
  r->pimg = pimg;
  r->start_pe = pe_hdr;
  r->size_pe = pimg->data_len - pe_hdr;
  如果 (!填充PE信息 (r))
    {
      free (r);
      r = NULL;
    }
  返回 r;
}  

空
PE映像释放 (pe_image *ppeimg)
{
  如果 (!ppeimg)
    返回;
  如果 (ppeimg->pimg)
    文件映像释放 (ppeimg->pimg);
  memset (ppeimg, 0, 大小 (pe_image));
  free (ppeimg);
}

空
PE映像显示 (pe_image *ppeimg, FILE *outfp)
{
  无符号 短整型 hdr_cha;
  如果 (!ppeimg || !outfp)
    返回;
  fprintf (outfp, "PE image \"%s\"\n  found at position %#"PRIxPTR" in file-image\n",
    ppeimg->pimg->filename, ppeimg->start_pe);
  fprintf (outfp, "  Image has size of %#"PRIxPTR" byte(s)\n", ppeimg->size_pe);
  fprintf (outfp, "  Image machine kind is: %#x (%s)\n",
    ppeimg->pe_filehdr.machine, ppeimg->is_64bit ? "64-bit" : "32-bit");
  fprintf (outfp, "  Image contains %u section(s)\n", ppeimg->pe_filehdr.numsecs);
  fprintf (outfp, "  Optional header-size is %u\n", ppeimg->pe_filehdr.szOptHdr);
  hdr_cha = ppeimg->pe_filehdr.characteristics;
  如果 (hdr_cha != 0)
    {
      fprintf (outfp, "  Characterstics:");
      如果 ((hdr_cha & 1) != 0)
        fprintf (outfp, " relocs-stripped");
      如果 ((hdr_cha & 2) != 0)
        fprintf (outfp, " executable");
      如果 ((hdr_cha & 4) != 0)
        fprintf (outfp, " line-numbers-stripped");
      如果 ((hdr_cha & 8) != 0)
        fprintf (outfp, " local-syms-stripped");
      如果 ((hdr_cha & 16) != 0)
        fprintf (outfp, " aggressive-ws-trim");
      如果 ((hdr_cha & 32) != 0)
        fprintf (outfp, " large-address-aware");
      如果 ((hdr_cha & 0x80) != 0)
        fprintf (outfp, " bytes-reversed");
      如果 ((hdr_cha & 0x100) != 0)
        fprintf (outfp, " 32-bit-machine");
      如果 ((hdr_cha & 0x200) != 0)
        fprintf (outfp, " debug-stripped");
      如果 ((hdr_cha & 0x400) != 0)
        fprintf (outfp, " removable-run-from-swap");
      如果 ((hdr_cha & 0x800) != 0)
        fprintf (outfp, " net-run-from-swap");
      如果 ((hdr_cha & 0x1000) != 0)
        fprintf (outfp, " system");
      如果 ((hdr_cha & 0x2000) != 0)
        fprintf (outfp, " DLL");
      如果 ((hdr_cha & 0x4000) != 0)
        fprintf (outfp, " up-system-only");
      如果 ((hdr_cha & 0x8000) != 0)
        fprintf (outfp, " bytes-reversed-high");
      hdr_cha &= 0x40;
      如果 (hdr_cha != 0)
        fprintf (outfp, " unknown-flag-0x40");
      fprintf (outfp, "\n");
    }
  fprintf (outfp, "PE+ optional header information\n"
    "  Linker version %u.%u, Code size: 0x%x, Intialized Data size: 0x%x\n"
    "  Uninitialized Data size: 0x%x, Entry-point 0x%x\n",
      PEIMG_GET_UCHAR (ppeimg, ppeimg->optional_hdr_pos + 2),
      PEIMG_GET_UCHAR (ppeimg, ppeimg->optional_hdr_pos + 3),
      PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 4),
      PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 8),
      PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 12),
      PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 16));
  如果 (ppeimg->is_64bit)
    {
      fprintf (outfp,
        "  Bases: Code=0x%x ImageBase=%#"PRIxPTR"\n",
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 20),
        (size_t)PEIMG_GET_UQUAD (ppeimg, ppeimg->optional_hdr_pos + 24));
    }
  否则
    {
      fprintf (outfp,
        "  Bases: Code=0x%x Data=0x%x ImageBase=0x%x\n",
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 20),
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 24),
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 28));
    }
  fprintf (outfp, "  Alignments: Section: 0x%x File:0x%x\n",
    PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 32),
    PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 36));
  fprintf (outfp, "  Versions: OS:%u.%u Image:%u.%u SubSystem:%u.%u, win32:0x%x\n",
    PEIMG_GET_USHORT (ppeimg, ppeimg->optional_hdr_pos + 40),
    PEIMG_GET_USHORT (ppeimg, ppeimg->optional_hdr_pos + 42),
    PEIMG_GET_USHORT (ppeimg, ppeimg->optional_hdr_pos + 44),
    PEIMG_GET_USHORT (ppeimg, ppeimg->optional_hdr_pos + 46),
    PEIMG_GET_USHORT (ppeimg, ppeimg->optional_hdr_pos + 48),
    PEIMG_GET_USHORT (ppeimg, ppeimg->optional_hdr_pos + 50),
    PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 52));
  fprintf (outfp, "  Size of:  Image:0x%x Headers:0x%x\n",
    PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 56),
    PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 60));
  fprintf (outfp, "  Checksum: 0x%x\n",
    PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 64));
  fprintf (outfp, "  SubSystem: ");
  开关 (PEIMG_GET_USHORT (ppeimg, ppeimg->optional_hdr_pos + 68))
    {
    情况 0: fprintf (outfp, "Unknown (0)\n"); 中断;
    情况 1: fprintf (outfp, "Native (1)\n"); 中断;
    情况 2: fprintf (outfp, "Windows GUI (2)\n"); 中断;
    情况 3: fprintf (outfp, "Windows CUI (3)\n"); 中断;
    情况 5: fprintf (outfp, "OS/2 CUI (5)\n"); 中断;
    情况 7: fprintf (outfp, "Posix CUI (7)\n"); 中断;
    情况 8: fprintf (outfp, "Native Windows (8)\n"); 中断;
    情况 9: fprintf (outfp, "Windows CE GUI (9)\n"); 中断;
    情况 10: fprintf (outfp, "EFI Application (10)\n"); 中断;
    情况 11: fprintf (outfp, "EFI Service Driver (11)\n"); 中断;
    情况 12: fprintf (outfp, "EFI Runtime Driver (12)\n"); 中断;
    情况 13: fprintf (outfp, "EFI ROM (13)\n"); 中断;
    情况 14: fprintf (outfp, "XBOX (14)\n"); 中断;
    情况 16: fprintf (outfp, "Windows Boot Application (16)\n"); 中断;
    默认:
      fprintf (outfp, "Unkown (%u)\n", PEIMG_GET_USHORT (ppeimg, ppeimg->optional_hdr_pos + 68));
      中断;
    }
  hdr_cha = PEIMG_GET_USHORT (ppeimg, ppeimg->optional_hdr_pos + 70);
  如果 (hdr_cha != 0)
    {
      fprintf (outfp, "  Optional Characteristics:\n   ");
      如果 ((hdr_cha & 0x20) != 0)
	fprintf (outfp, " high-entropy-va");
      如果 ((hdr_cha & 0x40) != 0)
        fprintf (outfp, " dynamic-base");
      如果 ((hdr_cha & 0x80) != 0)
        fprintf (outfp, " force-integrity");
      如果 ((hdr_cha & 0x100) != 0)
        fprintf (outfp, " nx-compatible");
      如果 ((hdr_cha & 0x200) != 0)
        fprintf (outfp, " no-isolation");
      如果 ((hdr_cha & 0x400) != 0)
        fprintf (outfp, " no-SEH");
      如果 ((hdr_cha & 0x800) != 0)
        fprintf (outfp, " no-BIND");
      如果 ((hdr_cha & 0x1000) != 0)
	fprintf (outfp, " app-container");
      如果 ((hdr_cha & 0x2000) != 0)
        fprintf (outfp, " wdm-Driver");
      如果 ((hdr_cha & 0x4000) != 0)
        fprintf (outfp, " control-flow-guard");
      如果 ((hdr_cha & 0x8000) != 0)
        fprintf (outfp, " terminal-server-aware");
      hdr_cha &= ~(0xbfef);
      如果 (hdr_cha)
        fprintf (outfp, " unknown(0x%x)", hdr_cha);
      fprintf (outfp, "\n");
    }
  如果 (ppeimg->is_64bit)
    {
      fprintf (outfp, "Sizes Stack: Reserved:%#"PRIxPTR" Commit:%#"PRIxPTR"\n",
        (size_t)PEIMG_GET_UQUAD (ppeimg, ppeimg->optional_hdr_pos + 72),
        (size_t)PEIMG_GET_UQUAD (ppeimg, ppeimg->optional_hdr_pos + 80));
      fprintf (outfp, "Sizes Heap: Reserved:%#"PRIxPTR" Commit:%#"PRIxPTR"\n",
        (size_t)PEIMG_GET_UQUAD (ppeimg, ppeimg->optional_hdr_pos + 88),
        (size_t)PEIMG_GET_UQUAD (ppeimg, ppeimg->optional_hdr_pos + 96));
      fprintf (outfp, "LoaderFlags: 0x%x, # of rva&sizes: %u\n",
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 104),
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 108));
    }
  否则
    {
      fprintf (outfp, "Sizes Stack: Reserved:%#x Commit:%#x\n",
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 72),
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 76));
      fprintf (outfp, "Sizes Heap: Reserved:%#x Commit:%#x\n",
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 80),
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 84));
      fprintf (outfp, "LoaderFlags: %#x, # of rva&sizes: %u\n",
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 88),
        PEIMG_GET_UINT (ppeimg, ppeimg->optional_hdr_pos + 92));
    }
}

空
PE映像设置子系统 (pe_image *pe, 无符号 短整型 subsystem)
{
  如果 (subsystem != PEIMG_GET_USHORT (pe, pe->optional_hdr_pos + 68))
    PEIMG_SET_USHORT (pe, pe->optional_hdr_pos + 68, subsystem);
}

空
PE映像设置DLL特征 (pe_image *pe, 无符号 短整型 set, 无符号 短整型 mask)
{
  无符号 短整型 flgs;

  flgs = PEIMG_GET_USHORT (pe, pe->optional_hdr_pos + 70);
  flgs &= mask;
  flgs |= set;
  如果 (flgs == PEIMG_GET_USHORT (pe, pe->optional_hdr_pos + 70))
    返回;
  PEIMG_SET_USHORT (pe, pe->optional_hdr_pos + 70, flgs);
}

#if 0
整数 主函数(整数 argc, 字符 **argv)
{
  pe_image *pe;
  pe = PE映像加载 (argv[0]);
  如果 (!pe)
    {
      fprintf (stderr, "File not found, or no PE-image\n");
      返回 0;
    }
  PE映像显示 (pe, stderr);
  PE映像释放 (pe);
  返回 1;
}
#endif
