#pragma once

#include <cstdint>

namespace Jarvis
{

constexpr uint32_t kCurrentApiVersion = 1;

enum PluginInitResult
{
    ePIR_Success,
    ePIR_GenericFailure,
    ePIR_IncompatibleApiVersion,
    ePIR_IncompatibleGameVersion,
    ePIR_IncompatibleServer,
};

struct PluginMetadata
{
    char name[64];
    char version[32];
    char developer[32];
    char description[256];
};

struct PluginApi
{
    void* (*GetPointer)(uint64_t rva);
    bool (*Read)(const void* target, void* out, size_t size);

    bool (*CreateHook)(void* target, void* detour, void** original);
    bool (*QueueEnableHook)(void* target);
    bool (*QueueDisableHook)(void* target);
    bool (*ApplyQueued)();
};

struct PluginInitData
{
    uint32_t apiVersion;
    uint32_t gameVersion;
    const PluginApi* api;
    PluginMetadata* metadata;
};

typedef PluginInitResult (*PluginInitFunc)(PluginInitData* initData);

typedef void (*PluginShutdownFunc)();

}  // namespace Jarvis
