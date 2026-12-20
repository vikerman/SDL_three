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

#ifndef SDL_THREE_CORE_EVENT_DISPATCHER_H_
#define SDL_THREE_CORE_EVENT_DISPATCHER_H_

#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace THREE
{
    typedef struct
    {
        std::string type;
        std::unordered_map<std::string, void *> properties;
    } Event;

    typedef void (*EventListener)(const Event &);

    /**
     * EventDispatcher allows to dispatch event objects on custom objects.
     */
    class EventDispatcher
    {
    private:
        std::unordered_map<std::string, std::vector<EventListener>> listeners;

    public:
        /**
         * Adds the given event listener to the given event type.
         */
        void AddEventListener(const std::string &type, EventListener listener);

        /**
         * Returns `true` if the given event listener has been added to the given event type.
         */
        bool HasEventListener(const std::string &type, EventListener listener);

        /**
         * Removes the given event listener from the given event type.
         */
        void RemoveEventListener(const std::string &type, EventListener listener);

        /**
         * Dispatches an event object.
         */
        void DispatchEvent(const Event &event);
    };
}

#endif // SDL_THREE_CORE_EVENT_DISPATCHER_H_
