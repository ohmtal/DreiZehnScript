//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Basic SDL3 Bindings
//-----------------------------------------------------------------------------
#pragma once

#include <SDL3/SDL.h>
#include "core/engineApi.h"

namespace DreiZehn {
    IMPLEMENT_HANDLE(SDL_Window*, SDL_DestroyWindow)
    IMPLEMENT_HANDLE(SDL_Renderer*, SDL_DestroyRenderer)
    IMPLEMENT_HANDLE(SDL_Texture*, SDL_DestroyTexture)
    IMPLEMENT_HANDLE(SDL_Surface*, SDL_DestroySurface)

    IMPLEMENT_STRUCT(::SDL_Texture)

    IMPLEMENT_STRUCT(::SDL_Point)
    IMPLEMENT_STRUCT(::SDL_FPoint)
    IMPLEMENT_STRUCT(::SDL_Rect)
    IMPLEMENT_STRUCT(::SDL_FRect)
    IMPLEMENT_STRUCT(::SDL_Color)

    const int Type_SDL_Event_Object =  RegisterUserObjectType("SDL_Event_Object");
    struct SDL_Event_Object : ValueObject {
        SDL_Event mEvent;
        SDL_Event_Object() : ValueObject(Type_SDL_Event_Object) { std::memset(&mEvent, 0, sizeof(SDL_Event)); }
    };
    IMPLEMENT_CLASS(SDL_Event_Object,Type_SDL_Event_Object)


    class Environment;
    void RegisterSDL3Functions(Environment& env);
    void RegisterSDL3Consts(Environment& env);
    inline void RegisterSDL3(Environment& env) {
        RegisterSDL3Functions(env);
        RegisterSDL3Consts(env);
    }
}
