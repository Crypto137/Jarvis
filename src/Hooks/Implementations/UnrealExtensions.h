#pragma once

#include "Engine/Scaleform.h"
#include "Engine/UnrealEngine3.h"

namespace Jarvis::UnrealExtensions
{

inline appOnFailSHAVerificationFn g_appOnFailSHAVerificationOriginal;
inline Scaleform::GFx::FileOpenerBase::OpenFileFn g_FGFxFileOpener_OpenFileOriginal;

void __fastcall appOnFailSHAVerification(const TCHAR* FailedPathname, UBOOL bFailedDueToMissingHash);
Scaleform::GFx::File* __fastcall FGFxFileOpener_OpenFile(Scaleform::GFx::FileOpenerBase* fileOpener, const char* ppath, int flags, int mode);

}  // namespace Jarvis::UnrealExtensions
