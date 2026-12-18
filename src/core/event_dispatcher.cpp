/*
Copyright (C) 2026-2027 Vikram Subramanian <vikram.subramanian@gmail.com>

This software is provided 'as-is', without any express or implied
warranty.  In no event will the authors be held liable for any damages
arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not be
   misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
*/

#include <algorithm>
#include <unordered_map>
#include <vector>

#include "event_dispatcher.h"

namespace THREE
{
    /**
     * Adds the given event listener to the given event type.
     */
    void EventDispatcher::AddEventListener(const std::string &type, EventListener listener)
    {
        listeners[type].push_back(listener);
    }

    /**
     * Returns `true` if the given event listener has been added to the given event type.
     */
    bool EventDispatcher::HasEventListener(const std::string &type, EventListener listener)
    {
        bool ret = false;
        auto search = listeners.find(type);
        if (search != listeners.end())
        {
            auto &v = search->second;
            ret = std::find_if(v.begin(), v.end(), [listener](const EventListener &l)
                               { return listener == l; }) != v.end();
        }
        return ret;
    }

    /**
     * Removes the given event listener from the given event type.
     */
    void EventDispatcher::RemoveEventListener(const std::string &type, EventListener listener)
    {
        auto search = listeners.find(type);
        if (search != listeners.end())
        {
            auto &v = search->second;
            v.erase(
                std::remove_if(
                    v.begin(),
                    v.end(),
                    [listener](const EventListener &l)
                    {
                        return listener == l;
                    }),
                v.end());
        }
    }

    /**
     * Dispatches an event object.
     */
    void EventDispatcher::DispatchEvent(const Event &event)
    {
        auto search = listeners.find(event.type);
        if (search != listeners.end())
        {
            // Make a copy of the listener in case they are removed while iterating.
            auto &v = search->second;
            std::for_each(v.begin(), v.end(),
                          [event](const EventListener &listener)
                          { listener(event); });
        }
    }
}
