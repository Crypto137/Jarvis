#pragma once

#include <cstdint>

#include "Gazillion/Core/CriticalSection.h"
#include "Gazillion/Core/Collections/HashMap.h"
#include "Gazillion/Core/Collections/Vector.h"
#include "Gazillion/Core/String/String.h"

namespace Gazillion
{

struct Allocator;
struct DateTime;

struct PakFileConfigurationSetting
{
    String* filePath;
    bool flag;  // false for mu_cdata.sip, true for Calligraphy.sip
};

struct PakFile
{
    struct PakEntry
    {
        int32_t modTime;
        String fileName;
        void* fileCompressedData;
        uint32_t fileCompressedSize;
        uint32_t fileUncompressedSize;
        uint32_t fileOffset;
    };

    Allocator* m_allocator;
    bool m_isCalligraphy;
    String m_pakFileName;
    HashMap<uint64_t, PakEntry> m_pakData;
    bool m_isDirty;
    CriticalSection m_criticalSection;
};

struct PakFileSystem
{
    using ConfigureFn = bool (__fastcall *)(PakFileSystem* pakFileSystem, Vector<PakFileConfigurationSetting*>& settings, bool maxLoad);
    using GetModTimeFn = bool (__fastcall *)(PakFileSystem* pakFileSystem, String* fname, DateTime* modTime, int pakId);
    using LoadFromPakFn = void* (__fastcall *)(PakFileSystem* pakFileSystem, String* fname, uint8_t flags, int pakId);

    CriticalSection m_criticalSection;
    Vector<PakFile*> m_onDiskDb;
    Allocator* m_allocator;
    bool m_maxLoad;
    bool flag61;
    HashMap<void*, void*> m_hashMap;
};

}  // namespace Gazillion
