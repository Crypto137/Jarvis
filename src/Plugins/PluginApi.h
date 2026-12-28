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
    ePIR_InvalidPluginDll,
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

    // Hook modification calls work only on the threads that call JarvisPlugin_Init and JarvisPlugin_Shutdown.
    bool (*CreateHook)(void* target, void* detour, void** original);
    bool (*RemoveHook)(void* target);
    bool (*QueueEnableHook)(void* target);
    bool (*QueueDisableHook)(void* target);
    bool (*ApplyQueued)();
};

struct PluginInitData
{
    uint32_t apiVersion;
    char gameVersion[16];
    const PluginApi* api;
    PluginMetadata* metadata;
};

// JarvisPlugin_Init
typedef PluginInitResult (*PluginInitFunc)(PluginInitData* initData);

// JarvisPlugin_Shutdown
typedef void (*PluginShutdownFunc)();

}  // namespace Jarvis
