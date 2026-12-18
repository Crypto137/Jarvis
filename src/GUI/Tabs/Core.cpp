#include <imgui.h>

#include "Gazillion/Core/CoreGazillion.h"
#include "Gazillion/Core/IO/Pakfile.h"
#include "Systems/DataValidation.h"

namespace Jarvis::GuiTabs::Core
{

void Draw()
{
    Gazillion::Core* core = Gazillion::Core::Singleton();
    if (!core)
    {
        ImGui::TextUnformatted("Core is not available.");
        return;
    }

    Gazillion::PakFileSystem* pakFileSystem = core->m_pakFileSystem;
    if (pakFileSystem && ImGui::CollapsingHeader("PakFileSystem", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("m_maxLoad: %d", pakFileSystem->m_maxLoad);
        ImGui::Text("flag61: %d", pakFileSystem->flag61);

        const std::vector<uint32_t> hashes = DataValidation::GetPakHashes();

        size_t i = 0;
        for (auto* it = pakFileSystem->m_onDiskDb.first; it != pakFileSystem->m_onDiskDb.last; ++it)
        {
            Gazillion::PakFile* pakFile = *it;

            uint32_t hash = 0;
            if (i < hashes.size())
                hash = hashes[i];

            ImGui::Text("m_onDiskDb[%d]:", i++);
            ImGui::Text("  m_pakFileName = %s", pakFile->m_pakFileName.ToAnsi());
            ImGui::Text("  m_isCalligraphy = %d", pakFile->m_isCalligraphy);
            ImGui::Text("  m_isDirty = %d", pakFile->m_isDirty);
            ImGui::Text("  CRC32 = 0x%08X", hash);
        }
    }
}

}  // Jarvis::GuiTabs::Core
