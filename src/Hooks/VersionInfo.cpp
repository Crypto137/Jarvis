#include "Hooks/VersionInfo.h"

namespace Jarvis
{

namespace
{

// Addresses include the image base offset to match IDA/ghidra.
#define IMAGE_BASE 0x140000000
#define ADDR(x) (x - IMAGE_BASE)

// We handle major versions with conditional compilation because of data structure differences.
// We can potentially support multiple builds of the same major version in a single build preset.

constexpr VersionInfo s_knownVersions[] =
{
    // name          timestamp   sizeOfImage   GDynamicRHI            FD3D9DynamicRHI_vtable    Tracing_OutputToLog    Tracing_currentLevel    Tracing_currentFlags    String_assign         Vector_PushBack8      s_clientApp           UnrealClientApp_vtable    GetSiteConfigFromWeb    Core_s_singleton      PakFileSystem_Configure    PakFileSystem_GetModTime    PakFileSystem_LoadFromPak    GameDatabasePaths_s_singleton    GetOptionValues_Resolution    UpdateActorComponentScreenLocation    UGameViewportClient_GetMousePosition    UGameViewportClient_GetViewportSize    Scaleform_GFx_MovieImpl_SetViewport    CryptImportKey        SetUnhandledExceptionFilter
#if GAME_VERSION == 48
    { "1.48.0.1712", 0x5857C97E, 0x02F2A000, { ADDR(0x142AEF310),     ADDR(0x14210DDE8),        ADDR(0x140597020),     ADDR(0x142B7D074),      ADDR(0x142B7D078),      ADDR(0x140589270),    ADDR(0x140587200),    ADDR(0x142B31930),    ADDR(0x142206DD8),        ADDR(0x14185F2D0),      ADDR(0x142B7ED18),    ADDR(0x140583860),         ADDR(0x140583CE0),          ADDR(0x140583DB0),           ADDR(0x142B16888),               ADDR(0x1413E49E0),            ADDR(0x14147B520),                    ADDR(0x140CACD70),                      ADDR(0x140CAD4C0),                     ADDR(0x14005D290),                     ADDR(0x141CDA090),    ADDR(0x141CDA820)   } },
#elif GAME_VERSION == 52
    { "1.52.0.1700", 0x59A9180B, 0x0308E000, { ADDR(0x142C25C78),     ADDR(0x1421F0818),        ADDR(0x1405A3590),     ADDR(0x142CB5234),      ADDR(0x142CB5238),      ADDR(0x140595960),    ADDR(0x140593830),    ADDR(0x142C69880),    ADDR(0x1422DB778),        ADDR(0x1418EDEE0),      ADDR(0x142CB6ED8),    ADDR(0x14058FEB0),         ADDR(0x140590330),          ADDR(0x140590400),           ADDR(0x142C4D4A0),               ADDR(0x141421B30),            ADDR(0x1414C70D0),                    ADDR(0x140CCDDE0),                      ADDR(0x140CCE530),                     ADDR(0x14005D380),                     ADDR(0x141DBB090),    0                   } },
#elif GAME_VERSION == 53
    { "1.53.0.203",  0x5A031D73, 0x0302A000, { ADDR(0x142B97950),     ADDR(0x142155138),        ADDR(0x140222BA0),     ADDR(0x142C53804),      ADDR(0x142C53808),      ADDR(0x1402151D0),    ADDR(0x140212C80),    ADDR(0x142C06218),    ADDR(0x142242120),        ADDR(0x141556060),      ADDR(0x142C554A8),    ADDR(0x14020FA70),         ADDR(0x14020FF00),          ADDR(0x14020FFD0),           ADDR(0x142BE8B38),               ADDR(0x14107FB10),            0,                                    ADDR(0x14098F810),                      ADDR(0x14098FF70),                     ADDR(0x1418F2F60),                     0,                    0                   } },
#endif
};

constexpr size_t kNumKnownVersions = sizeof(s_knownVersions) / sizeof(s_knownVersions[0]);

}  // namespace

const VersionInfo* GetVersionInfo(uint32_t timestamp, uint32_t sizeOfImage)
{
    for (size_t i = 0; i < kNumKnownVersions; ++i)
    {
        const VersionInfo& versionInfo = s_knownVersions[i];
        if (versionInfo.timestamp == timestamp && versionInfo.sizeOfImage == sizeOfImage)
            return &versionInfo;
    }

    return nullptr;
}

}  // namespace Jarvis
