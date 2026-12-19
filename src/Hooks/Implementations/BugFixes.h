#pragma once

#include "Engine/Scaleform.h"

namespace Jarvis::BugFixes
{

inline Scaleform::GFx::Loader::DestructorFn g_Scaleform_GFx_Loader_DestructorOriginal = nullptr;

void __fastcall Scaleform_GFx_Loader_Destructor(Scaleform::GFx::Loader* loader);

}  // namespace Jarvis::BugFixes
