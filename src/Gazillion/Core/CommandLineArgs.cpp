#include "Gazillion/Core/CommandLineArgs.h"

#include <cctype>
#include <cstdlib>
#include <string_view>

namespace
{

// Quick and dirty replacement for Gazillion::StringT<Gazillion::AllocatorSTL<char>>::Compare()
bool StringEquals(const char* strA, const char* strB, int maxLength = -1)
{
    std::string_view viewA(strA);
    std::string_view viewB(strB);

    if (maxLength >= 0)
    {
        viewA = viewA.substr(0, maxLength);
        viewB = viewB.substr(0, maxLength);
    }

    if (viewA.size() != viewB.size())
        return false;

    for (size_t i = 0; i < viewA.size(); ++i)
    {
        unsigned char a = std::tolower(static_cast<unsigned char>(viewA[i]));
        unsigned char b = std::tolower(static_cast<unsigned char>(viewB[i]));
        if (a != b)
            return false;
    }

    return true;
}

}  // namespace

namespace Gazillion
{

bool CommandLineArgs::ContainsOption(const char* option) const
{
    const char* value;
    return find(option, value);
}

bool CommandLineArgs::GetOption(const char* option, bool defaultValue) const
{
    const char* value;
    if (!find(option, value))
        return defaultValue;

    return value == nullptr || StringEquals(value, "true") || StringEquals(value, "1");
}

int CommandLineArgs::GetOption(const char* option, int defaultValue) const
{
    const char* value;
    if (!find(option, value))
        return defaultValue;

    return std::atoi(value);
}

const char* CommandLineArgs::GetOption(const char* option, const char* defaultValue) const
{
    const char* value;
    if (!find(option, value))
        return defaultValue;

    return value;
}

bool CommandLineArgs::find(const char* optionToFind, const char*& outValue) const
{
    outValue = nullptr;

    int optionLength = 0;
    while (optionToFind[optionLength] && optionToFind[optionLength] != '=')
        ++optionLength;

    for (size_t i = 0; i < m_numOptions; ++i)
    {
        const char* option = m_options[i];
        while (option && *option == '-')
            ++option;

        int separatorOffset = -1;

        if (option)
        {
            const char* separator = option;

            while (*separator)
            {
                if (*separator == '=')
                {
                    separatorOffset = static_cast<int>(separator - option);
                    break;
                }

                ++separator;
            }
        }

        if (separatorOffset != -1 && separatorOffset != optionLength)
            continue;

        if (!StringEquals(option, optionToFind, separatorOffset))
            continue;

        if (separatorOffset != -1)
            outValue = option + separatorOffset + 1;

        return true;
    }

    return false;
}

}  // namespace Gazillion
