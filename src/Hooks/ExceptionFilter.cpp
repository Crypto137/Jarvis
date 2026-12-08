#include "Hooks/ExceptionFilter.h"

#include "Gazillion/Core/Tracing/Tracing.h"

namespace Jarvis::ExceptionFilter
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
    // 1.41-1.48 always crash on exit for the currently undetermined reason (probably something to do with destructor order execution).
    // For now the fix is to hook SetUnhandledExceptionFilter and inject our custom filter that doesn't create a crash dump.
    return g_SetUnhandledExceptionFilterOriginal(UnhandledExceptionFilter);
}

}  // namespace Jarvis::ExceptionFilter
