#include "Systems/DataValidation.h"

#include "Core/Utils/Hashing.h"
#include "Gazillion/Core/CoreGazillion.h"
#include "Gazillion/Core/IO/Pakfile.h"

namespace Jarvis::DataValidation
{

static std::vector<uint32_t> s_pakHashes;

void RefreshPakHashes()
{
    s_pakHashes.clear();

    Gazillion::Core* core = Gazillion::Core::Singleton();
    if (!core)
        return;

    Gazillion::PakFileSystem* pakFileSystem = core->m_pakFileSystem;
    if (!pakFileSystem)
        return;

    for (auto* it = pakFileSystem->m_onDiskDb.first; it != pakFileSystem->m_onDiskDb.last; ++it)
    {
        Gazillion::PakFile* pakFile = *it;
        uint32_t crc = Hashing::Crc32File(pakFile->m_pakFileName.ToAnsi());
        s_pakHashes.push_back(crc);
    }
}

const std::vector<uint32_t>& GetPakHashes()
{
    return s_pakHashes;
}

}  // namepsace Jarvis::DataValidation
