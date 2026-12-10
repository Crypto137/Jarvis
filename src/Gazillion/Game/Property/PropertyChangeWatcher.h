#pragma once

#include <cstdint>

namespace Gazillion
{

struct PropertyCollection;

struct PropertyChangeWatcher
{
    void** __vftable;
    PropertyCollection* m_collection;
};

// NOTE: the client also has a function on the target to call as a second template param
template <typename T>
struct PropertyChangeWatcherCallback : PropertyChangeWatcher
{
    T* m_eventTarget;
};

static_assert(sizeof(PropertyChangeWatcherCallback<void>) == 24);

}  // namespace Gazillion
