#pragma once

namespace Gazillion
{

struct ClientApp;

}  // namespace Gazillion

namespace Jarvis
{

struct VersionInfo;

struct GuiTabSettings
{
    // Dashboard
    const char* gameVersion;

    // Logging
    int* tracingLevel;
    int* tracingFlags;
};

namespace GuiTabs
{

void Initialize(const GuiTabSettings& settings);

}  // namespace GuiTabs

}  // namespace Jarvis
