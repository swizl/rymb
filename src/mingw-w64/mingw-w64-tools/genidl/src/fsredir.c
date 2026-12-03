/*
    genidl - Generate interface defintion language listing from a
    Portable Executable.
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
#include "fsredir.h"

#ifdef REDIRECTOR
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

静态 PVOID revert; /*revert pointer*/
静态 HMODULE kernel32handle;
类型定义 WINBOOL (__stdcall (*redirector))(PVOID *);
类型定义 WINBOOL (__stdcall (*revertor))(PVOID);
静态 redirector redirectorfunction; /*Wow64DisableWow64FsRedirection*/
静态 revertor revertorfunction;     /*Wow64RevertWow64FsRedirection*/

静态 空 undoredirect(空) {
    revertorfunction(revert);
}

空 doredirect(常量 整数 redir) {
  如果 (redir) {
    kernel32handle = GetModuleHandleW(L"kernel32.dll");
    如果 (!kernel32handle) {
      fprintf(stderr, "kernel32.dll failed to load, failed to disable FS redirection.\n");
      返回;
    }
    redirectorfunction = (redirector)GetProcAddress(kernel32handle, "Wow64DisableWow64FsRedirection");
    revertorfunction = (revertor)GetProcAddress(kernel32handle, "Wow64RevertWow64FsRedirection");
    如果 (!redirectorfunction || ! revertorfunction) {
      FreeLibrary(kernel32handle);
      fprintf(stderr, "Wow64DisableWow64FsRedirection or Wow64RevertWow64FsRedirection functions missing.\n");
      返回;
    }
    如果 (!redirectorfunction(&revert)) {
      fprintf(stderr, "Wow64DisableWow64FsRedirection failed.\n");
      返回;
    } 否则 {
      atexit(undoredirect);
    }
  }
}
#endif
