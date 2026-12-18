#pragma once

#include "windows.h"
#include "wincrypt.h"

namespace Jarvis::WinApiWrapper
{

using CryptImportKeyFn = BOOL(WINAPI*)(HCRYPTPROV hProv, const BYTE* pbData, DWORD dwDataLen, HCRYPTKEY hPubKey, DWORD dwFlags, HCRYPTKEY* phKey);
using SetExceptionFilterFn = LPTOP_LEVEL_EXCEPTION_FILTER (WINAPI *)(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter);

inline CryptImportKeyFn g_CryptImportKeyOriginal = nullptr;
inline SetExceptionFilterFn g_SetUnhandledExceptionFilterOriginal = nullptr;

BOOL WINAPI CryptImportKey(HCRYPTPROV hProv, const BYTE* pbData, DWORD dwDataLen, HCRYPTKEY hPubKey, DWORD dwFlags, HCRYPTKEY* phKey);

LPTOP_LEVEL_EXCEPTION_FILTER WINAPI SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter);

}  // Jarvis::WinApiWrapper
