#pragma once

#include <string>

#include "Core/Singleton.h"

namespace Gazillion
{

class CommandLineArgs;

}  // namespace Gazillion

namespace Jarvis
{

class JarvisConfig : public Singleton<JarvisConfig>
{
    friend class Singleton<JarvisConfig>;

public:
    void UpdateFromCommandLine(const Gazillion::CommandLineArgs& commandLine);

    inline bool IsPatchPakEnabled() const { return m_isPatchPakEnabled; }
    inline const char* GetPatchPakName() const { return m_patchPakName.c_str(); }

private:
    JarvisConfig();

    bool m_isPatchPakEnabled;
    std::string m_patchPakName;
};

}  // namespace Jarvis
