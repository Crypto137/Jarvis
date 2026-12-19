#pragma once

#include "Engine/UnrealEngine3.h"

namespace Jarvis::UnrealExtensions
{

inline appOnFailSHAVerificationFn g_appOnFailSHAVerificationOriginal;

void __fastcall appOnFailSHAVerification(const TCHAR* FailedPathname, UBOOL bFailedDueToMissingHash);

}  // namespace Jarvis::UnrealExtensions
