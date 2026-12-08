#pragma once

#include "windows.h"

namespace Jarvis::ExceptionFilter
{

using SetExceptionFilterFn = LPTOP_LEVEL_EXCEPTION_FILTER (WINAPI *)(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter);

inline SetExceptionFilterFn g_SetUnhandledExceptionFilterOriginal = nullptr;

LPTOP_LEVEL_EXCEPTION_FILTER WINAPI SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter);

}  // Jarvis::ExceptionFilter
