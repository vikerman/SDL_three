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
   appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not be
   misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
*/

#ifndef __SDL_THREE_SCENES_SCENE_H_
#define __SDL_THREE_SCENES_SCENE_H_

#include "../core/object3d.h"

namespace THREE
{
    /**
     * Scenes allow you to set up what is to be rendered and where by three.
     * This is where you place 3D objects like meshes, lines or lights.
     */
    class Scene : public Object3D
    {
    public:
        Scene();
    };
}

#endif // __SDL_THREE_SCENES_SCENE_H_
