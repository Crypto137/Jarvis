#pragma once

#include <cstring>

#include "Gazillion/Core/Memory/Allocators/STL/AllocatorSTL.h"

namespace Gazillion
{

// This is a specialization of std::basic_string in the original client code.
template <typename T>
struct basic_string
{
    using AssignFn = void(__fastcall*)(basic_string<T>* thisStr, const char* str, size_t len);
    static inline AssignFn s_assign = nullptr;

    inline const char* data()
    {
        if (m_capacity >= sizeof(m_buffer))
            return *reinterpret_cast<const char**>(&m_buffer[0]);
        else
            return &m_buffer[0];
    }

    inline void assign(const char* str, size_t len)
    {
        if (s_assign)
            s_assign(this, str, len);
    }

    inline void assign(const char* str)
    {
        size_t len = std::strlen(str);
        assign(str, len);
    }

#if GAME_VERSION >= 53
    T m_allocator;
    char m_buffer[16];
    size_t m_length;
    size_t m_capacity;
#else
    char m_buffer[16];
    size_t m_length;
    size_t m_capacity;
    T m_allocator;
#endif;
};

template <typename T>
struct StringT
{
    inline const char* Raw()
    {
        if (m_ExternalBuffer)
            return m_ExternalBuffer;

        return m_str.data();
    }

    inline const char* ToAnsi() { return Raw(); }

    inline StringT& Assign(const char* str)
    {
        m_ExternalBuffer = nullptr;
        m_str.assign(str);
        return *this;
    }

    StringT& operator=(const char* value) { return Assign(value); }

    void** __vftable;
    basic_string<T> m_str;
    const char* m_ExternalBuffer;
};

using String = StringT<AllocatorSTL<char>>;

static_assert(sizeof(String) == 72);

}  // namespace Gazillion
