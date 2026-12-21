#pragma once

#include "Gazillion/Core/IO/IO.h"

namespace Gazillion
{

template <typename T>
struct SymbolicLookup
{
    inline const char* ToString(T value) const { return IO::LookupValueToName(value, m_lookupTable, nullptr); }
    inline const char* ToString(T value, bool& found) const { return IO::LookupValueToName(value, m_lookupTable, &found); }

    void** __vftable;
    const IO::SymbolicLookupTable<T>* m_lookupTable;
    T m_defaultValue;
    int m_numValues;
};

}  // namespace Gazillion
