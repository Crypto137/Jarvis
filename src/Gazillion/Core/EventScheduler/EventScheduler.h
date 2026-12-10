#pragma once

namespace Gazillion
{

// templated with Gazillion::game_allocator<void> and 224ul as parameters in the client code
struct EventScheduler
{
    struct EventGroup
    {
        char m_eventList[16];
    };

    static_assert(sizeof(EventGroup) == 16);
};

using GameEventScheduler = EventScheduler;

}  // namespace Gazillion
