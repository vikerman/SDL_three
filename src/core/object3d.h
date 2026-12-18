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

#ifndef __SDL_THREE_CORE_OBJECT3D_H_
#define __SDL_THREE_CORE_OBJECT3D_H_

#include "event_dispatcher.h"

namespace THREE
{
    /**
     * This is the base class for most objects in three and provides a set of
     * properties and methods for manipulating objects in 3D space.
     */
    class Object3D : public EventDispatcher
    {
    public:
        Object3D();
    };
}

#endif // __SDL_THREE_CORE_OBJECT3D_H_
