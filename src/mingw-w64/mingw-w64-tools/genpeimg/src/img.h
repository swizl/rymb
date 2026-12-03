/*
    genpeimg - Modify Portable Executable flags and properties.
    Copyright (C) 2009-2016 mingw-w64 project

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
#ifndef IMG_HXX
#define IMG_HXX

类型定义 结构体 file_image {
  无符号 字符 *data;
  size_t data_len;
  字符 *filename;
  无符号 整数 is_modified : 1;
  无符号 整数 want_save : 1;
} file_image;

file_image *文件映像创建 (空);
空 文件映像释放 (file_image *pimg);
空 文件映像显示统计 (常量 file_image *pimg);
空 文件映像转储内存 (常量 file_image *pimg, size_t len, FILE *out);
整数 文件映像加载 (file_image *pimg, 常量 字符 *fname);
整数 文件映像改名 (file_image *pimg, 常量 字符 *newfname);
整数 文件映像另存为 (file_image *pimg, 常量 字符 *fname, size_t length);
整数 文件映像保存 (file_image *pimg);
整数 文件映像调整大小 (file_image *pimg, size_t new_size);
file_image *文件映像克隆 (常量 file_image *pimg);
整数 文件映像替换 (file_image *pimg, 常量 空 *dta, size_t pos, size_t length);
整数 文件映像插入 (file_image *pimg, 常量 空 *dta, size_t pos, size_t length);
整数 文件映像删除 (file_image *pimg, size_t pos, size_t length);

无符号 字符 文件映像取字节 (常量 file_image *pimg, size_t pos);
整数 文件映像置字节 (file_image *pimg, 无符号 字符 val, size_t pos);
无符号 短整型 文件映像取短整型 (常量 file_image *pimg, size_t pos, 整数 big_endian);
整数 文件映像置短整型 (file_image *pimg, 无符号 短整型 val, size_t pos, 整数 big_endian);
无符号 整数 文件映像取整数 (常量 file_image *pimg, size_t pos, 整数 big_endian);
整数 文件映像置整数 (file_image *pimg, 无符号 整数 val, size_t pos, 整数 big_endian);
无符号 长整型 长整型 文件映像取长整数 (常量 file_image *pimg, size_t pos, 整数 big_endian);
整数 文件映像置长整数 (file_image *pimg, 无符号 长整型 长整型 val, size_t pos, 整数 big_endian);

#define FIMG_POS_END ~((size_t) 0)

类型定义 结构体 pe_image {
  file_image *pimg;
  size_t start_pe;
  size_t size_pe;
  结构体 {
    无符号 短整型 machine;
    无符号 短整型 numsecs;
    无符号 整数 timestamp;
    无符号 整数 pointer2SymTab;
    无符号 整数 numSyms;
    无符号 短整型 szOptHdr;
    无符号 短整型 characteristics;
  } pe_filehdr;
  size_t optional_hdr_pos;
  size_t section_list;
  size_t section_list_sz; /* Each section entry has 40 bytes size.  */
  无符号 整数 is_64bit : 1;
  无符号 整数 is_bigendian : 1;
} pe_image;

pe_image *PE映像创建 (file_image *pimg);
pe_image *PE映像加载 (常量 字符 *fname);
空 PE映像释放 (pe_image *ppeimg);
空 PE映像显示 (pe_image *ppeimg, FILE *outfp);

空 PE映像设置头特征 (pe_image *pe, 无符号 短整型 set, 无符号 短整型 mask);
空 PE映像设置DLL特征 (pe_image *pe, 无符号 短整型 set, 无符号 短整型 mask);
空 PE映像设置子系统 (pe_image *pe, 无符号 短整型 subsystem);

#define PEIMG_GET_UCHAR(PEIMG, POS)  文件映像取字节 ((PEIMG)->pimg, ((PEIMG)->start_pe + (POS)))
#define PEIMG_GET_USHORT(PEIMG, POS)  文件映像取短整型 ((PEIMG)->pimg, ((PEIMG)->start_pe + (POS)), (PEIMG)->is_bigendian)
#define PEIMG_GET_UINT(PEIMG, POS)  文件映像取整数 ((PEIMG)->pimg, ((PEIMG)->start_pe + (POS)), (PEIMG)->is_bigendian)
#define PEIMG_GET_UQUAD(PEIMG, POS)  文件映像取长整数 ((PEIMG)->pimg, ((PEIMG)->start_pe + (POS)), (PEIMG)->is_bigendian)

#define PEIMG_SET_UCHAR(PEIMG, POS, VAL)  文件映像置字节 ((PEIMG)->pimg, (无符号 字符) (VAL), ((PEIMG)->start_pe + (POS)))
#define PEIMG_SET_USHORT(PEIMG, POS, VAL)  文件映像置短整型 ((PEIMG)->pimg, (无符号 短整型) (VAL), ((PEIMG)->start_pe + (POS)), (PEIMG)->is_bigendian)
#define PEIMG_SET_UINT(PEIMG, POS, VAL)  文件映像置整数 ((PEIMG)->pimg, (无符号 整数) (VAL), ((PEIMG)->start_pe + (POS)), (PEIMG)->is_bigendian)
#define PEIMG_SET_UQUAD(PEIMG, POS, VAL)  文件映像置长整数 ((PEIMG)->pimg, (无符号 长整型 长整型) (VAL), ((PEIMG)->start_pe + (POS)), (PEIMG)->is_bigendian)

#endif
