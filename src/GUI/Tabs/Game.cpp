#include "GUI/Tabs/Game.h"

#include <imgui.h>

#include "Gazillion/ClientGame/ClientApp.h"
#include "Gazillion/ClientGame/ClientGame.h"

namespace Jarvis::GuiTabs::Game
{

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

}  // namespace Jarvis::GuiTabs::Game
