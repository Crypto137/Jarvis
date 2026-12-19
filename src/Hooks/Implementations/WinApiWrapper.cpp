#include "Hooks/Implementations/WinApiWrapper.h"

#include "Gazillion/Core/Tracing/Tracing.h"

namespace Jarvis::WinApiWrapper
{

namespace
{

LONG WINAPI UnhandledExceptionFilter(EXCEPTION_POINTERS*)
{
    Gazillion::Tracing::OutputToLog(TRACE_LEVEL_ERROR, "Debug", TRACE_FLAG_ERROR, "Executing unhandled exception filter!");
    return EXCEPTION_EXECUTE_HANDLER;
}

}  // namespace

LPTOP_LEVEL_EXCEPTION_FILTER WINAPI SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter)
{
    // This used to be the fix for the crash on exit issue in 1.48. This has since been properly resolved in BugFixes.cpp.
    // Keeping this hook for now to prevent crash dumps from being created anyway, because they take space and are not very useful for us.
    return g_SetUnhandledExceptionFilterOriginal(UnhandledExceptionFilter);
}

BOOL WINAPI CryptImportKey(HCRYPTPROV hProv, const BYTE* pbData, DWORD dwDataLen, HCRYPTKEY hPubKey, DWORD dwFlags, HCRYPTKEY* phKey)
{
    // The client doesn't initialize the reserved field in PUBLICKEYSTRUC, causing compatibility issues in older versions of Wine.
    // This is not relevant for 1.53, because it uses a different API for this (BCryptImportKey).
    BLOBHEADER* blobHeader = reinterpret_cast<BLOBHEADER*>(const_cast<BYTE*>(pbData));
    blobHeader->reserved = 0;

    return g_CryptImportKeyOriginal(hProv, pbData, dwDataLen, hPubKey, dwFlags, phKey);
}

}  // namespace Jarvis::WinApiWrapper
