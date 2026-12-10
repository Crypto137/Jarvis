#pragma once

namespace Gazillion
{

template <typename T>
struct event1
{
    void* listA_next;
    void* listA_prev;
    void* listB_next;
    void* listB_prev;
    int count;
};

static_assert(sizeof(event1<void>) == 40);

}  // namespace Gazillion
