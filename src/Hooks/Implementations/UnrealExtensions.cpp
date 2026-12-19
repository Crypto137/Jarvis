#include "Hooks/Implementations/UnrealExtensions.h"

namespace Jarvis::UnrealExtensions
{

void __fastcall appOnFailSHAVerification(const TCHAR* FailedPathname, UBOOL bFailedDueToMissingHash)
{
    // The Windows version verifies some critical UPKs (e.g. MarvelGame.upk, Startup.upk) using SHA
    // hashes embedded in the executable, preventing the game from booting when these UPKs are modified.
    // We replace the verification fail handler with a dummy similar to the one in the Mac version.
}

}  // namespace Jarvis::UnrealExtensions
