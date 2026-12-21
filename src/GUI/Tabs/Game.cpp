#include <imgui.h>

#include "Gazillion/ClientGame/ClientApp.h"
#include "Gazillion/ClientGame/ClientGame.h"
#include "Gazillion/Core/IO/IO.h"
#include "Gazillion/Game/GameDatabase/LiveTuningManager.h"

namespace Jarvis::GuiTabs::Game
{

namespace
{

constexpr Gazillion::IO::SymbolicLookupTable<int> s_globalTuningVarLookupTable[] =
{
    { Gazillion::eGTV_VendorBuyPrice,                  "eGTV_VendorBuyPrice" },
    { Gazillion::eGTV_VendorSellPrice,                 "eGTV_VendorSellPrice" },
    { Gazillion::eGTV_VendorXPGain,                    "eGTV_VendorXPGain" },
    { Gazillion::eGTV_PVPEnabled,                      "eGTV_PVPEnabled" },
    { Gazillion::eGTV_XPGain,                          "eGTV_XPGain" },
    { Gazillion::eGTV_LootDropRate,                    "eGTV_LootDropRate" },
    { Gazillion::eGTV_LootSpecialDropRate,             "eGTV_LootSpecialDropRate" },
    { Gazillion::eGTV_LootRarity,                      "eGTV_LootRarity" },
    { Gazillion::eGTV_PartyXPBonusPct,                 "eGTV_PartyXPBonusPct" },
    { Gazillion::eGTV_PlayerTradeEnabled,              "eGTV_PlayerTradeEnabled" },
    { Gazillion::eGTV_CosmicPrestigeXPPct,             "eGTV_CosmicPrestigeXPPct" },
    { Gazillion::eGTV_LootVaporizationEnabled,         "eGTV_LootVaporizationEnabled" },
    { Gazillion::eGTV_XPBuffDisplay,                   "eGTV_XPBuffDisplay" },
    { Gazillion::eGTV_SIFBuffDisplay,                  "eGTV_SIFBuffDisplay" },
    { Gazillion::eGTV_RIFBuffDisplay,                  "eGTV_RIFBuffDisplay" },
    { Gazillion::eGTV_OmegaXPPct,                      "eGTV_OmegaXPPct" },
    { Gazillion::eGTV_RespectLevelForGlobalXP,         "eGTV_RespectLevelForGlobalXP" },
    { Gazillion::eGTV_RespectLevelForGlobalRIF,        "eGTV_RespectLevelForGlobalRIF" },
    { Gazillion::eGTV_RespectLevelForGlobalSIF,        "eGTV_RespectLevelForGlobalSIF" },
    { Gazillion::eGTV_RespectLevelForOmegaXP,          "eGTV_RespectLevelForOmegaXP" },
    { Gazillion::eGTV_RespectLevelForAvatarXP,         "eGTV_RespectLevelForAvatarXP" },
    { Gazillion::eGTV_RespectLevelForRegionXP,         "eGTV_RespectLevelForRegionXP" },
    { Gazillion::eGTV_ServerBonusUnlockLevelOverride,  "eGTV_ServerBonusUnlockLevelOverride" },
    { Gazillion::eGTV_BoostTimersRunning,              "eGTV_BoostTimersRunning" },
#if GAME_VERSION >= 52
    { Gazillion::eGTV_InfinityXPPct,                   "eGTV_InfinityXPPct" },
    { Gazillion::eGTV_RespectLevelForInfinityXP,       "eGTV_RespectLevelForInfinityXP" },
    { Gazillion::eGTV_SuperVerboseMetricsEnabled,      "eGTV_SuperVerboseMetricsEnabled" },
    { Gazillion::eGTV_HighVolumeMetricsEnabled,        "eGTV_HighVolumeMetricsEnabled" },
    { Gazillion::eGTV_MediumVolumeMetricsEnabled,      "eGTV_MediumVolumeMetricsEnabled" },
    { Gazillion::eGTV_LowVolumeMetricsEnabled,         "eGTV_LowVolumeMetricsEnabled" },
#endif
#if GAME_VERSION >= 53
    { Gazillion::eGTV_LootSourceByRankEnabled,         "eGTV_LootSourceByRankEnabled" },
#endif
};

}  // namespace

void Draw()
{
    Gazillion::ClientGame* game = nullptr;

    Gazillion::ClientApp* clientApp = Gazillion::ClientApp::Singleton();
    if (clientApp)
    {
        auto* games = clientApp->m_games;
        if (games)
        {
            auto* entry = games->first;
            if (entry)
                game = (*entry)->m_game;
        }
    }

    if (!game)
    {
        ImGui::TextUnformatted("Game is not available.");
        return;
    }

    if (ImGui::CollapsingHeader("Fields", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("m_status: %08X", game->m_status);
        ImGui::Text("m_flags: %08X", game->m_flags);
        ImGui::Text("m_fixedTimeBetweenUpdates: %llu", game->m_fixedTimeBetweenUpdates.m_microseconds);
        ImGui::Text("m_fixedQuantumGameTime: %llu", game->m_fixedQuantumGameTime.m_microseconds);
        ImGui::Text("m_startTime: %llu", game->m_startTime.m_microseconds);
        ImGui::Text("m_currentGameTime: %llu", game->m_currentGameTime.m_microseconds);
        ImGui::Text("m_currentFrame: %u", game->m_currentFrame);
        ImGui::Text("m_debugging: %d", game->m_debugging);
        ImGui::Text("m_state: %d", game->m_state);
        ImGui::Text("m_currentRepId: %llu", game->m_currentRepId);

        if (game->m_debugString)
            ImGui::Text("m_debugString: %s", game->m_debugString);

        ImGui::Text("m_characterSelectV2Enabled: %d", game->m_characterSelectV2Enabled);
        ImGui::Text("m_communityNewsV2Enabled: %d", game->m_communityNewsV2Enabled);
        ImGui::Text("m_newPlayerExperienceEnabled: %d", game->m_newPlayerExperienceEnabled);
        ImGui::Text("m_serverTimeOffsetUTC: %d", game->m_serverTimeOffsetUTC);
        ImGui::Text("m_useServerTimeOffset: %d", game->m_useServerTimeOffset);
#if GAME_VERSION >= 52
        ImGui::Text("m_isDifficultySliderEnabled: %d", game->m_isDifficultySliderEnabled);
#endif
        ImGui::Text("m_missionTrackerV2Enabled: %d", game->m_missionTrackerV2Enabled);
        ImGui::Text("m_giftingEnabled: %d", game->m_giftingEnabled);
        ImGui::Text("m_giftingAccountAgeInDaysRequired: %d", game->m_giftingAccountAgeInDaysRequired);
        ImGui::Text("m_giftingAvatarLevelRequired: %d", game->m_giftingAvatarLevelRequired);
        ImGui::Text("m_giftingLoginCountRequired: %d", game->m_giftingLoginCountRequired);
#if GAME_VERSION >= 52
        ImGui::Text("m_infinitySystemEnabled: %d", game->m_infinitySystemEnabled);
#endif
        ImGui::Text("m_chatBanVoteAccountAgeInDaysRequired: %d", game->m_chatBanVoteAccountAgeInDaysRequired);
        ImGui::Text("m_chatBanVoteAvatarLevelRequired: %d", game->m_chatBanVoteAvatarLevelRequired);
        ImGui::Text("m_chatBanVoteLoginCountRequired: %d", game->m_chatBanVoteLoginCountRequired);
    }

    const Gazillion::LiveTuningData* liveTuningData = game->GetLiveTuningData();
    if (liveTuningData && ImGui::CollapsingHeader("LiveTuning", ImGuiTreeNodeFlags_DefaultOpen))
    {
        for (int i = 0; i < Gazillion::eGTV_NumGlobalTuningVars; ++i)
        {
            const char* name = Gazillion::IO::LookupValueToName<int>(i, s_globalTuningVarLookupTable, nullptr);
            ImGui::Text("%s = %f", name, liveTuningData->m_globalTuningVars.m_data[i]);
        }
    }
}

}  // namespace Jarvis::GuiTabs::Game
