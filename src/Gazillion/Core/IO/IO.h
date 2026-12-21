#pragma once

namespace Gazillion::IO
{

template <typename T>
struct SymbolicLookupTable
{
    T value;
    const char* name;
};

template <typename T>
inline const char* LookupValueToName(const T& value, const SymbolicLookupTable<T>* lookupTable, bool* found)
{
    if (found)
        *found = false;

    if (!lookupTable)
        return "";  // VerifyFail

    for (size_t i = 0; lookupTable[i].name; ++i)
    {
        if (value == lookupTable[i].value)
        {
            if (found)
                *found = true;

            return lookupTable[i].name;
        }
    }

    return "";
}

}  // namespace Gazillion::IO
