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

#include "genidl_readpe.h"

静态 int32_t 读资源目录 (FILE *fp, 无符号 字符 **dta, size_t *length, size_t *resRVA);

静态 空 遍历资源目录 (sImgResourceDirectory *resDir, 无符号 字符 *base,uint32_t level, uint32_t resourceType, int32_t beTypelib, int32_t *noRes,uint32_t *zOff, uint32_t *zSize);

int32_t
PE类型库资源数 (FILE *fp)
{
  int32_t cnt = 0x2000;
  uint32_t zOff = 0,zSize = 0;
  size_t resRVA = 0;
  无符号 字符 *dta = NULL;
  size_t length = 0;
  如果 (!读资源目录 (fp, &dta, &length,&resRVA))
    返回 0;
  如果 (!length || !dta)
    返回 0;
  zOff = zSize = 0;
  遍历资源目录 ((sImgResourceDirectory *) dta, dta,0, 0, 0, &cnt,&zOff,&zSize);
  free (dta);
  返回 0x2000 - cnt;
}

int32_t
读取PE类型库资源 (FILE *fp, int32_t noRes, 无符号 字符 **pDta, size_t *szDta)
{
  uint32_t zOff,zSize;
  无符号 字符 *dta = NULL;
  size_t length = 0;
  size_t resRVA = 0;
  如果 (!读资源目录 (fp, &dta, &length, &resRVA))
    返回 0;
  如果 (!length || !dta)
    返回 0;
  zOff = zSize = 0;
  遍历资源目录 ((sImgResourceDirectory *) dta, dta,0, 0, 0, &noRes,&zOff,&zSize);
  如果 (zOff != 0)
    {
      pDta[0] = (无符号 字符 *) malloc (zSize + 1);
      szDta[0] = zSize;

      memcpy (pDta[0], dta + zOff - resRVA , zSize);
      free (dta);
      返回 1;
    }
  free (dta);
  返回 0;
}

静态 空 按ID取资源名 (uint32_t id, 无符号 字符 *resourceBase, 字符 *buffer, uint32_t cBytes);
静态 空 遍历资源项 (sImgResourceDirectoryEntry *resDirEntry, 无符号 字符 *resourceBase, uint32_t level, int32_t beTypelib, int32_t *noRes,uint32_t *zOff,uint32_t *zSize);

静态 空
遍历资源目录 (sImgResourceDirectory *resDir, 无符号 字符 *base,uint32_t level, uint32_t resourceType, int32_t beTypelib, int32_t *noRes,uint32_t *zOff,uint32_t *zSize)
{
  sImgResourceDirectoryEntry *resDirEntry;
  字符 szType[64];
  uint32_t i;
  uint32_t mloop = 0;

  如果 (resourceType & GENIDL_IMG_RESNAME_IS_STR)
    {
      按ID取资源名 (resourceType, base,szType, 大小(szType));
    }
  否则
    sprintf(szType, "%X", resourceType);
  如果 (!strcmp (szType,"TYPELIB"))
    beTypelib = 1;

  resDirEntry = (sImgResourceDirectoryEntry *) (resDir + 1);

  mloop = resDir->NumberOfNamedEntries + resDir->NumberOfIdEntries;

  循环 (i=0; i < mloop; i++, resDirEntry++)
    {
      遍历资源项 (resDirEntry, base, level + 1, beTypelib, noRes,zOff,zSize);
      如果 (zOff[0] != 0)
	返回;
    }

  如果 (!strcmp (szType,"TYPELIB"))
    beTypelib = 0;
}

静态 空
遍历资源项 (sImgResourceDirectoryEntry *resDirEntry, 无符号 字符 *resourceBase, uint32_t level, int32_t beTypelib,int32_t *noRes,uint32_t *zOff,uint32_t *zSize)
{
    sImgResourceDataEntry *pResDataEntry;
    如果 (resDirEntry->OffsetToData & GENIDL_IMG_RESDATA_IS_DIR) {
        遍历资源目录 ((sImgResourceDirectory *) ((resDirEntry->OffsetToData & 0x7FFFFFFF) + resourceBase),
            resourceBase, level, resDirEntry->Name, beTypelib, noRes,zOff,zSize);
	返回;
    }

    如果 (!beTypelib)
      返回;
    如果 (noRes[0] != 0)
    {
      noRes[0] -= 1;
      返回;
    }
    pResDataEntry = (sImgResourceDataEntry *)
                    (resourceBase + resDirEntry->OffsetToData);
    zOff[0] = pResDataEntry->OffsetToData; /* RVA!!! */
    zSize[0] = pResDataEntry->Size;
}

静态 空
按ID取资源名 (uint32_t id, 无符号 字符 *resourceBase, 字符 *buffer, uint32_t cBytes)
{
    sImgResourceDirStringWC *prdsu;

    如果 ( !(id & GENIDL_IMG_RESNAME_IS_STR) )
    {
        sprintf (buffer, "%X", id);
        返回;
    }
    
    id &= 0x7FFFFFFF;
    prdsu = (sImgResourceDirStringWC *) (resourceBase + id);

#ifdef _WIN32
    WideCharToMultiByte(CP_ACP, 0, prdsu->NameString, prdsu->Length, buffer, cBytes, 0, 0);
    buffer[min(cBytes - 1, prdsu->Length)] = 0;  /* Null terminate it!!! */
#else
    {
      uint32_t mi = cBytes - 1;
      uint32_t i;
      如果 (mi > prdsu->Length)
        mi = prdsu->Length;
      循环 (i = 0; i < mi; i++)
        {
          uint16_t ch = prdsu->NameString[i];
          如果 (!ch)
            中断;
          如果 (ch >= 128)
            ch = '?';
          buffer[i] = (字符) (ch & 0xff);
        }
      buffer[i] = 0;
    }
#endif
}

静态 int32_t
读资源目录 (FILE *fp, 无符号 字符 **dta, size_t *length, size_t *resRVA)
{
  长整型 pe_header;
  int32_t be64;
  uImgHeader hdr;
  uint32_t res_size = 0;
  uint32_t sect_count;
  sImgSectionHdr sec;

  pe_header = 是PE文件 (fp, &be64);
  *dta = NULL; length[0]=0;
  如果 (!pe_header)
    返回 0;
  fseek (fp, pe_header, SEEK_SET);
  如果 (be64)
  {
    fread (&hdr.hdr64, 1, 大小 (sImgNtHeaders64), fp);
    如果 (hdr.hdr64.OptionalHeader.NumberOfRvaAndSizes > 2)
      res_size = hdr.hdr64.OptionalHeader.DataDirectory[2].size;
    sect_count = hdr.hdr64.FileHeader.NumberOfSections;
  }
  否则
  {
    fread (&hdr.hdr32, 1, 大小 (sImgNtHeaders32), fp);
    如果 (hdr.hdr32.OptionalHeader.NumberOfRvaAndSizes > 2)
      res_size = hdr.hdr32.OptionalHeader.DataDirectory[2].size;
    sect_count = hdr.hdr32.FileHeader.NumberOfSections;
  }
  如果 (!res_size)
    返回 1;
  当 (sect_count > 0)
    {
      fread (&sec, 1, 大小 (sImgSectionHdr),fp);
      如果 (!strcmp ((字符 *) sec.Name, ".rsrc"))
      {
	fseek (fp, (int32_t) sec.PointerToRawData, SEEK_SET);
	resRVA[0] = sec.VirtualAddress;
	dta[0] = (无符号 字符 *) malloc (res_size);
	fread (dta[0], 1, res_size, fp);
	length[0] = res_size;
	返回 1;
      }
      sect_count--;
    }
  返回 1;
}

int32_t
是PE文件 (FILE *fp, int32_t *be64)
{
  sDosHeader hdr;
  uImgHeader img;

  *be64 = 0;
  fseek(fp, 0, SEEK_SET);
  如果 (fread (&hdr, 1, 大小 (hdr), fp) !=  大小 (hdr))
    返回 0;
  如果 (hdr.magic != 0x5a4d)
    返回 0;
  如果 (hdr.lfanew == 0)
    返回 0;
  fseek (fp, (int32_t) hdr.lfanew, SEEK_SET);
  如果 (fread (&img, 1, 大小 (img), fp) != 大小 (img))
    返回 0;
  如果 (img.hdr32.Signature != 0x4550)
    返回 0;
  如果 (img.hdr32.OptionalHeader.Magic == 0x10b)
    *be64 = 0;
  否则 如果 (img.hdr64.OptionalHeader.Magic == 0x20b)
    *be64 = 1;
  否则
    返回 0;
  返回 (int32_t) hdr.lfanew;
}
