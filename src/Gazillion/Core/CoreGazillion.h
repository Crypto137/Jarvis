#pragma once

#include "Gazillion/Core/CommandLineArgs.h"

namespace Gazillion
{

struct Allocator;
struct PakFileSystem;

struct CoreSettings
{
    Allocator* systemAllocator;
    void* field8;
    void* field10;
    void* logger;
    int tracingType;
    void* func28;
    bool flag30;
    bool flag31;
    CommandLineArgs args;
    int tlsIndex;
    int numThreads;
    bool flag2450;
    int guaranteedStackSize;
    bool flag2458;
    bool enableNetworkAllocatorTracking;
    bool enableCustomEtwTracing;
    int flag245C;
};

static_assert(sizeof(CoreSettings) == 9312);

struct Core
{
    inline static Core** s_singleton;

    inline static Core* Singleton()
    {
        if (!s_singleton)
            return nullptr;

        return *s_singleton;
    }

    void* m_memoryManager;
    Allocator* m_systemAllocator;
    Allocator* m_stringAllocator;
    Allocator* m_networkAllocator;
    void* field20;
    void* m_defaultThreadPool;
    void* m_jobSystemThreadPool;
    void* m_jobSystem;
#if GAME_VERSION >= 52
    void* m_jobQueue;
#endif
    void* m_system;
    void* m_threadPoolFactory;
    void* m_logger;
    PakFileSystem* m_pakFileSystem;
    void* field60;
    void* field68;
#if GAME_VERSION >= 53
    void* m_encryption[2];  // shared_ptr
#else
    void* m_encryption;
#endif
    int m_tlsIndex;
    void* m_reportUploadForm;
    bool m_shutdown;
};

#if GAME_VERSION == 48
static_assert(sizeof(Core) == 144);
#elif GAME_VERSION == 52
static_assert(sizeof(Core) == 152);
#elif GAME_VERSION == 53
static_assert(sizeof(Core) == 160);
#endif

}  // namespace Gazillion
