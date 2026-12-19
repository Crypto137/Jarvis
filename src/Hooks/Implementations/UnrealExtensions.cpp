#include "Hooks/Implementations/UnrealExtensions.h"

#include "Gazillion/Core/Tracing/Tracing.h"

namespace Jarvis::UnrealExtensions
{

void __fastcall appOnFailSHAVerification(const TCHAR* FailedPathname, UBOOL bFailedDueToMissingHash)
{
    // The Windows version verifies some critical UPKs (e.g. MarvelGame.upk, Startup.upk) using SHA
    // hashes embedded in the executable, preventing the game from booting when these UPKs are modified.
    // We replace the verification fail handler with a dummy similar to the one in the Mac version.
}

Scaleform::GFx::File* __fastcall FGFxFileOpener_OpenFile(Scaleform::GFx::FileOpenerBase* fileOpener, const char* ppath, int flags, int mode)
{
    // TODO: Use this hook to rewrite file paths to GFx file overrides to replace them without modifying UPKs.
    //Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis]", TRACE_FLAG_CORE, "FGFxFileOpener::OpenFile() %s", ppath);
    return g_FGFxFileOpener_OpenFileOriginal(fileOpener, ppath, flags, mode);
}

}  // namespace Jarvis::UnrealExtensions
