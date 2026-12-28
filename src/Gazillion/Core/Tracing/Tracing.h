#pragma once

enum TraceLevel
{
    TRACE_LEVEL_NONE,
    TRACE_LEVEL_CRITICAL,
    TRACE_LEVEL_FATAL = TRACE_LEVEL_CRITICAL,
    TRACE_LEVEL_ERROR,
    TRACE_LEVEL_WARNING,
    TRACE_LEVEL_INFORMATION,
    TRACE_LEVEL_VERBOSE,
    TRACE_LEVEL_EXTRA_VERBOSE,
    TRACE_LEVEL_DEBUG,
};

enum TraceFlag
{
    TRACE_FLAG_NONE                 = 0,
    TRACE_FLAG_ERROR                = 1 << 0,
    TRACE_FLAG_CORE                 = 1 << 1,
    TRACE_FLAG_CORE_NET             = 1 << 2,
    TRACE_FLAG_CORE_JOBS_TP         = 1 << 3,
    TRACE_FLAG_GAME                 = 1 << 4,
    TRACE_FLAG_PEER_CONNECTOR       = 1 << 5,
    TRACE_FLAG_DATASTORE            = 1 << 6,
    TRACE_FLAG_PROFILE              = 1 << 7,
    TRACE_FLAG_GAME_NETWORK         = 1 << 8,
    TRACE_FLAG_PAKFILE_SYSTEM       = 1 << 9,
    TRACE_FLAG_LOOT_MANAGER         = 1 << 10,
    TRACE_FLAG_GROUPING_SYSTEM      = 1 << 11,
    TRACE_FLAG_PROTOBUF_DUMPER      = 1 << 12,
    TRACE_FLAG_GAME_DATABASE        = 1 << 13,
    TRACE_FLAG_TRANSITION           = 1 << 14,
    TRACE_FLAG_AI                   = 1 << 15,
    TRACE_FLAG_INVENTORY            = 1 << 16,
    TRACE_FLAG_MEMORY               = 1 << 17,
    TRACE_FLAG_MISSIONS             = 1 << 18,
    TRACE_FLAG_PATCHER              = 1 << 19,
    TRACE_FLAG_GENERATION           = 1 << 20,
    TRACE_FLAG_RESPAWN              = 1 << 21,
    TRACE_FLAG_SAVELOAD             = 1 << 22,
    TRACE_FLAG_FRONTEND             = 1 << 23,
    TRACE_FLAG_COMMUNITY            = 1 << 24,
    TRACE_FLAG_ACHIEVEMENTS         = 1 << 25,
    TRACE_FLAG_METRICS_HTTP_UPLOAD  = 1 << 26,
    TRACE_FLAG_CURRENCY_CONVERSION  = 1 << 27,
    TRACE_FLAG_MOBILE               = 1 << 28,
    TRACE_FLAG_UI                   = 1 << 29,
    TRACE_FLAG_LEADERBOARD          = 1 << 30,
    TRACE_FLAG_ALL                  = 0x7FFFFFFF,
};

namespace Gazillion
{

namespace Tracing
{

inline int* currentLevel = nullptr;
inline int* currentFlags = nullptr;

using OutputToLogFn = void(__cdecl*)(int level, const char* category, int flags, const char* format, ...);

inline OutputToLogFn OutputToLog = nullptr;

}  // namespace Tracing

}  // namespace Gazillion

// These are macros rather than functions to avoid messing around with variadic arguments.
#define GTrace(level, category, format, ...) if (Gazillion::Tracing::OutputToLog) { Gazillion::Tracing::OutputToLog(level, category, TRACE_FLAG_CORE, format, __VA_ARGS__); }

#define GTraceCritical(category, format, ...) GTrace(TRACE_LEVEL_CRITICAL, category, format, __VA_ARGS__)
#define GTraceError(category, format, ...) GTrace(TRACE_LEVEL_ERROR, category, format, __VA_ARGS__)
#define GTraceWarning(category, format, ...) GTrace(TRACE_LEVEL_WARNING, category, format, __VA_ARGS__)
#define GTraceInformation(category, format, ...) GTrace(TRACE_LEVEL_INFORMATION, category, format, __VA_ARGS__)
#define GTraceVerbose(category, format, ...) GTrace(TRACE_LEVEL_VERBOSE, category, format, __VA_ARGS__)
#define GTraceExtraVerbose(category, format, ...) GTrace(TRACE_LEVEL_EXTRA_VERBOSE, category, format, __VA_ARGS__)
#define GTraceExtraDebug(category, format, ...) GTrace(TRACE_LEVEL_DEBUG, category, format, __VA_ARGS__)
