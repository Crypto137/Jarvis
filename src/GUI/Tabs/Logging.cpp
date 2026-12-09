#include "GUI/Tabs/Logging.h"

#include <imgui.h>

#include "Gazillion/Core/Tracing/Tracing.h"

namespace Jarvis::GuiTabs::Logging
{

namespace
{

constexpr char* s_loggingLevels[] =
{
    "NONE",
    "CRITICAL",
    "ERROR",
    "WARNING",
    "INFORMATION",
    "VERBOSE",
    "EXTRA_VERBOSE",
    "DEBUG",
};

constexpr size_t s_numLoggingLevels = sizeof(s_loggingLevels) / sizeof(s_loggingLevels[0]);

constexpr char* s_loggingChannels[] =
{
    "ERROR",
    "CORE",
    "CORE_NET",
    "CORE_JOBS_TP",
    "GAME",
    "PEER_CONNECTOR",
    "DATASTORE",
    "PROFILE",
    "GAME_NETWORK",
    "PAKFILE_SYSTEM",
    "LOOT_MANAGER",
    "GROUPING_SYSTEM",
    "PROTOBUF_DUMPER",
    "GAME_DATABASE",
    "TRANSITION",
    "AI",
    "INVENTORY",
    "MEMORY",
    "MISSIONS",
    "PATCHER",
    "GENERATION",
    "RESPAWN",
    "SAVELOAD",
    "FRONTEND",
    "COMMUNITY",
    "ACHIEVEMENTS",
    "METRICS_HTTP_UPLOAD",
    "CURRENCY_CONVERSION",
    "MOBILE",
    "UI",
    "LEADERBOARD",
};

constexpr size_t s_numLoggingChannels = sizeof(s_loggingChannels) / sizeof(s_loggingChannels[0]);

}  // namespace

void Draw()
{
    int* tracingLevel = Gazillion::Tracing::currentLevel;
    int* tracingFlags = Gazillion::Tracing::currentFlags;

    if (!tracingLevel || !tracingFlags)
    {
        ImGui::TextUnformatted("Logging settings are not supported for this version of the game.");
        return;
    }

    if (ImGui::CollapsingHeader("Level", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Combo("", tracingLevel, s_loggingLevels, s_numLoggingLevels);
    }

    if (ImGui::CollapsingHeader("Channels", ImGuiTreeNodeFlags_DefaultOpen))
    {
        for (size_t i = 0; i < s_numLoggingChannels; ++i)
            ImGui::CheckboxFlags(s_loggingChannels[i], tracingFlags, 1 << i);
    }
}

}  // Jarvis::GuiTabs::Logging
