#pragma once

#include "Gazillion/Core/Memory/Allocators/STL/AllocatorSTL.h"

namespace Gazillion
{

template <typename T>
struct Vector
{
    using PushBackFn = void (__fastcall*)(Vector* vector, const T& element);
    static inline PushBackFn s_push_back = nullptr;

    inline void push_back(const T& element)
    {
        if (s_push_back)
            s_push_back(this, element);
    }

#if GAME_VERSION >= 53
    AllocatorSTL<T> allocator;
    T* first;
    T* last;
    T* end;
#else
    T* first;
    T* last;
    T* end;
    AllocatorSTL<T> allocator;
#endif
};

static_assert(sizeof(Vector<int>) == 48);

}  // namespace Gazillion
