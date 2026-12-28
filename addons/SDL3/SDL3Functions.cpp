//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Basic SDL3 Bindings testing autogen but also manual changes
//-----------------------------------------------------------------------------
#include "SDL3Functions.h"

namespace DreiZehn {


    // =================================================================================
    void RegisterSDL3Functions(Environment& env) {
        static bool registered = false; if (registered) return; registered = true;

        // ------ INIT FUNCTIONS -----------------------------------------------
        RegisterAutoFunction("SDL_Init", &::SDL_Init);
        RegisterAutoFunction("SDL_InitSubSystem", &::SDL_InitSubSystem);
        RegisterAutoFunction("SDL_QuitSubSystem", &::SDL_QuitSubSystem);
        RegisterAutoFunction("SDL_WasInit", &::SDL_WasInit);
        RegisterAutoFunction("SDL_Quit", &::SDL_Quit);
        RegisterAutoFunction("SDL_IsMainThread", &::SDL_IsMainThread);
        RegisterAutoFunction("SDL_SetAppMetadata", &::SDL_SetAppMetadata);
        RegisterAutoFunction("SDL_SetAppMetadataProperty", &::SDL_SetAppMetadataProperty);
        RegisterAutoFunction("SDL_GetAppMetadataProperty", &::SDL_GetAppMetadataProperty);

        // ------ Window FUNCTIONS ---------------------------------------------
        RegisterAutoFunction("SDL_CreateWindow", &::SDL_CreateWindow);

        RegisterAutoFunction("SDL_DestroyWindow", [](const Value& winVal)->bool {
            if (!winVal.isNativeStruct(DreiZehn::NativeStructTraits<SDL_Window*>::getTypeID())) {
                return false;
            }
            uint32_t id = static_cast<uint32_t>(winVal.getNativeStruct());
            return DreiZehn::NativeStructTraits<SDL_Window*>::getStorage().destroy(id);
        });

        RegisterAutoFunction("SDL_CreateWindow", &::SDL_CreateWindow);
        RegisterAutoFunction("SDL_CreatePopupWindow", &::SDL_CreatePopupWindow);
        RegisterAutoFunction("SDL_SetWindowSize", &::SDL_SetWindowSize);
        RegisterAutoFunction("SDL_GetWindowSize", []( SDL_Window* win)->SDL_Point {
            SDL_Point result = {-1,-1};
            SDL_GetWindowSize(win,&result.x,&result.y);
            return result;
        });
        RegisterAutoFunction("SDL_SetWindowTitle", &::SDL_SetWindowTitle);
        RegisterAutoFunction("SDL_GetWindowTitle", &::SDL_GetWindowTitle);
        RegisterAutoFunction("SDL_SetWindowIcon", &::SDL_SetWindowIcon);

        // ------ KEYCODE FUNCTIONS --------------------------------------------
        RegisterAutoFunction("SDL_SCANCODE_TO_KEYCODE", [](int64_t arg0) { return SDL_SCANCODE_TO_KEYCODE(arg0); });
        // ---------------------------------------------------------------------
        // ---------------------------------------------------------------------
        // Events
        // ---------------------------------------------------------------------
        // NOTE: Tool function to create an empty event object
        // used by SDL_PollEvent
        RegisterAutoFunction("SDL_CreateEvent", []() -> SDL_Event_Object* {
            SDL_Event_Object* obj = new SDL_Event_Object();
            return obj;
        });
        // extern SDL_DECLSPEC bool SDLCALL SDL_PollEvent(SDL_Event *event);
        RegisterAutoFunction("SDL_PollEvent", [](SDL_Event_Object* evObj) -> bool {
            return SDL_PollEvent(&evObj->mEvent);
        });

        // NOTE Toolfunction for Event Type
        RegisterAutoFunction("SDL_GetEventType", [](SDL_Event_Object* evObj) -> S32 {
            return static_cast<S32>(evObj->mEvent.type);
        });

        // Tool Function for IsKeyDownEvent
        RegisterAutoFunction("SDL_IsKeyDownEvent", [](SDL_Event_Object* evObj) -> bool {
            return(evObj->mEvent.type == SDL_EVENT_KEY_DOWN);
        });

        // Tools Function for Key Event
        RegisterAutoFunction("SDL_GetEventKey", [](SDL_Event_Object* evObj) -> S32 {
            if (evObj->mEvent.type == SDL_EVENT_KEY_DOWN || evObj->mEvent.type == SDL_EVENT_KEY_UP) {
                return (static_cast<int>(evObj->mEvent.key.key));
            }
            return 0;
        });

        // ---------------------------------------------------------------------
        // Some Tools
        // ---------------------------------------------------------------------
        RegisterAutoFunction("SDL_Delay",&SDL_Delay);
        RegisterAutoFunction("SDL_GetTicks",&SDL_GetTicks);
        // ---------------------------------------------------------------------
        // SDL_rect.h
        // ---------------------------------------------------------------------
        // ------ REGISTER ---------------------------------------------------------
        REGISTER_STRUCT_NAMED_CTOR(::SDL_Point,"SDL_Point")
        .addField("x", &::SDL_Point::x)
        .addField("y", &::SDL_Point::y)
        ;
        REGISTER_STRUCT_NAMED_CTOR(::SDL_FPoint,"SDL_FPoint")
        .addField("x", &::SDL_FPoint::x)
        .addField("y", &::SDL_FPoint::y)
        ;
        REGISTER_STRUCT_NAMED_CTOR(::SDL_Rect,"SDL_Rect")
        .addField("x", &::SDL_Rect::x)
        .addField("y", &::SDL_Rect::y)
        .addField("w", &::SDL_Rect::w)
        .addField("h", &::SDL_Rect::h)
        ;
        REGISTER_STRUCT_NAMED_CTOR(::SDL_FRect,"SDL_FRect")
        .addField("x", &::SDL_FRect::x)
        .addField("y", &::SDL_FRect::y)
        .addField("w", &::SDL_FRect::w)
        .addField("h", &::SDL_FRect::h)
        ;

        REGISTER_STRUCT_NAMED_CTOR(::SDL_Color,"SDL_Color")
        .addField("r", &::SDL_Color::r)
        .addField("g", &::SDL_Color::g)
        .addField("b", &::SDL_Color::b)
        .addField("a", &::SDL_Color::a)
        ;

        // ------ FUNCTIONS --------------------------------------------------------
        RegisterAutoFunction("SDL_RectToFRect", [](const SDL_Rect * arg0, SDL_FRect * arg1) { return ::SDL_RectToFRect(arg0, arg1); }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<SDL_FRect *>(nullptr)));
        RegisterAutoFunction("SDL_PointInRect", [](const SDL_Point * arg0, const SDL_Rect * arg1) { return ::SDL_PointInRect(arg0, arg1); }, std::make_tuple(static_cast<const SDL_Point *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
        RegisterAutoFunction("SDL_RectEmpty", [](const SDL_Rect * arg0) { return ::SDL_RectEmpty(arg0); }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr)));
        RegisterAutoFunction("SDL_RectsEqual", [](const SDL_Rect * arg0, const SDL_Rect * arg1) { return ::SDL_RectsEqual(arg0, arg1); }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
        RegisterAutoFunction("SDL_HasRectIntersection", [](const SDL_Rect * arg0, const SDL_Rect * arg1) { return ::SDL_HasRectIntersection(arg0, arg1); }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
        RegisterAutoFunction("SDL_GetRectIntersection", [](const SDL_Rect * arg0, const SDL_Rect * arg1) -> std::optional<SDL_Rect> { SDL_Rect outResult{}; if (::SDL_GetRectIntersection(arg0, arg1, &outResult)) { return outResult; } return std::nullopt; }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
        RegisterAutoFunction("SDL_GetRectUnion", [](const SDL_Rect * arg0, const SDL_Rect * arg1) -> std::optional<SDL_Rect> { SDL_Rect outResult{}; if (::SDL_GetRectUnion(arg0, arg1, &outResult)) { return outResult; } return std::nullopt; }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
        RegisterAutoFunction("SDL_GetRectEnclosingPoints",
                             [](const std::vector<SDL_Point>& points, const SDL_Rect* clip) -> std::optional<SDL_Rect>
                             {
                                 SDL_Rect result{};
                                 if (SDL_GetRectEnclosingPoints(points.data(), (int)points.size(), clip, &result)) {
                                     return result;
                                 }
                                 return std::nullopt;
                             },
                             std::make_tuple(static_cast<const SDL_Rect*>(nullptr))
        );
        RegisterAutoFunction("SDL_GetRectAndLineIntersection",
                             [](const SDL_Rect& rect, int x1, int y1, int x2, int y2) -> std::optional<std::vector<SDL_Point>> {
                                 if (::SDL_GetRectAndLineIntersection(&rect, &x1, &y1, &x2, &y2)) {
                                     return std::vector<SDL_Point>{ SDL_Point{x1, y1}, SDL_Point{x2, y2} };
                                 }
                                 return std::nullopt;
                             }
        );
        RegisterAutoFunction("SDL_PointInRectFloat", [](const SDL_FPoint * arg0, const SDL_FRect * arg1) { return ::SDL_PointInRectFloat(arg0, arg1); }, std::make_tuple(static_cast<const SDL_FPoint *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
        RegisterAutoFunction("SDL_RectEmptyFloat", [](const SDL_FRect * arg0) { return ::SDL_RectEmptyFloat(arg0); }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr)));
        RegisterAutoFunction("SDL_RectsEqualEpsilon", [](const SDL_FRect * arg0, const SDL_FRect * arg1, float arg2) { return ::SDL_RectsEqualEpsilon(arg0, arg1, arg2); }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr), float{}));
        RegisterAutoFunction("SDL_RectsEqualFloat", [](const SDL_FRect * arg0, const SDL_FRect * arg1) { return ::SDL_RectsEqualFloat(arg0, arg1); }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
        RegisterAutoFunction("SDL_HasRectIntersectionFloat", [](const SDL_FRect * arg0, const SDL_FRect * arg1) { return ::SDL_HasRectIntersectionFloat(arg0, arg1); }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
        RegisterAutoFunction("SDL_GetRectIntersectionFloat", [](const SDL_FRect * arg0, const SDL_FRect * arg1) -> std::optional<SDL_FRect> { SDL_FRect outResult{}; if (::SDL_GetRectIntersectionFloat(arg0, arg1, &outResult)) { return outResult; } return std::nullopt; }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
        RegisterAutoFunction("SDL_GetRectUnionFloat", [](const SDL_FRect * arg0, const SDL_FRect * arg1) -> std::optional<SDL_FRect> { SDL_FRect outResult{}; if (::SDL_GetRectUnionFloat(arg0, arg1, &outResult)) { return outResult; } return std::nullopt; }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
        RegisterAutoFunction("SDL_GetRectEnclosingPointsFloat", [](const std::vector<SDL_FPoint>& points, const SDL_FRect* clip) -> std::optional<SDL_FRect> {
            SDL_FRect result{};
            if (SDL_GetRectEnclosingPointsFloat(points.data(), (int)points.size(), clip, &result)) {
                return result;
            }
            return std::nullopt;
        },
        std::make_tuple(static_cast<const SDL_FRect*>(nullptr)) );
        RegisterAutoFunction("SDL_GetRectAndLineIntersectionFloat", [](const SDL_FRect& rect, float x1, float y1, float x2, float y2) -> std::optional<std::vector<SDL_FPoint>> {
            if (::SDL_GetRectAndLineIntersectionFloat(&rect, &x1, &y1, &x2, &y2)) {
                return std::vector<SDL_FPoint>{ SDL_FPoint{x1, y1}, SDL_FPoint{x2, y2} };
            }
            return std::nullopt;
        } );
        // ---------------------------------------------------------------------
        // Render
        // ---------------------------------------------------------------------
        REGISTER_HANDLE_NAMED(SDL_Texture*,"SDL_Texture")
            .addReadOnlyField("w", &::SDL_Texture::w)
            .addReadOnlyField("h", &::SDL_Texture::h)
        ;
        REGISTER_HANDLE_NAMED(SDL_Surface*,"SDL_Surface")
            .addReadOnlyField("w", &::SDL_Surface::w)
            .addReadOnlyField("h", &::SDL_Surface::h)
        ;
        // RegisterAutoFunction("SDL_CreateRenderer", &::SDL_CreateRenderer,std::make_tuple('\0Re'));
        RegisterAutoFunction("SDL_CreateRenderer", [](SDL_Window* window, Value name)->SDL_Renderer*{
                return SDL_CreateRenderer(window, name == NaNValue ? nullptr : name.getStringChars());
        }, std::make_tuple(NaNValue));
        RegisterAutoFunction("SDL_RenderClear",&SDL_RenderClear);
        RegisterAutoFunction("SDL_RenderPresent",&SDL_RenderPresent);
        RegisterAutoFunction("SDL_SetRenderScale",&SDL_SetRenderScale);
        RegisterAutoFunction("SDL_SetRenderDrawColor",&SDL_SetRenderDrawColor);
        RegisterAutoFunction("SDL_RenderDebugText",&SDL_RenderDebugText);
        RegisterAutoFunction("SDL_RenderFillRect",&SDL_RenderFillRect);
        RegisterAutoFunction("SDL_RenderFillRect",&SDL_RenderFillRect);

        RegisterAutoFunction("SDL_RenderRectFloats", [](SDL_Renderer* r,float x,float y,float w,float h,bool fill) -> void{
            SDL_FRect rect = SDL_FRect(x,y,w,h);
            if (fill) SDL_RenderFillRect(r,&rect);
            else SDL_RenderRect(r,&rect);
        },std::make_tuple(true));

        RegisterAutoFunction("SDL_RenderRect",&SDL_RenderRect);
        RegisterAutoFunction("SDL_RenderLine",&SDL_RenderLine);


        RegisterAutoFunction("SDL_LoadSurface", &::SDL_LoadSurface);
        RegisterAutoFunction("SDL_DestroySurface", [](const Value& surfaceVal)->bool {
            if (!surfaceVal.isNativeStruct(DreiZehn::NativeStructTraits<SDL_Surface*>::getTypeID())) {
                return false;
            }
            uint32_t id = static_cast<uint32_t>(surfaceVal.getNativeStruct());
            return DreiZehn::NativeStructTraits<SDL_Surface*>::getStorage().destroy(id);
        });
        RegisterAutoFunction("SDL_CreateTextureFromSurface", &::SDL_CreateTextureFromSurface);
        RegisterAutoFunction("SDL_LoadBMP", &::SDL_LoadBMP);
        RegisterAutoFunction("SDL_LoadPNG", &::SDL_LoadPNG);


        RegisterAutoFunction("SDL_CreateTexture", &::SDL_CreateTexture);
        RegisterAutoFunction("SDL_RenderTexture",&SDL_RenderTexture);
        RegisterAutoFunction("SDL_RenderTextureRotated",&SDL_RenderTextureRotated);
        RegisterAutoFunction("SDL_GetTextureSize",
            [](SDL_Texture* texture) -> SDL_FPoint {
                SDL_FPoint result;
                SDL_GetTextureSize(texture,&result.x,&result.y);
                return result;
        } );

            // RegisterAutoFunction("SDL_GetTextureSize2", [](SDL_Texture * arg0, float * arg1) -> std::optional<float> {
            //     float outResult{};
            //     if (::SDL_GetTextureSize(arg0, arg1, &outResult)) { return outResult; } return std::nullopt; });

        RegisterAutoFunction("SDL_SetTextureBlendMode", &::SDL_SetTextureBlendMode);
        RegisterAutoFunction("SDL_GetTextureBlendMode",
            [](SDL_Texture* texture) -> U32 {
                SDL_BlendMode b;
                SDL_GetTextureBlendMode(texture,&b);
                return (U32)b;
        });

        // NOTE GENERATED:
            RegisterAutoFunction("SDL_GetTextureBlendMode2", [](SDL_Texture * arg0) -> std::optional<SDL_BlendMode>
            {
                SDL_BlendMode outResult{};
            if (::SDL_GetTextureBlendMode(arg0, &outResult)) { return outResult; }
            return std::nullopt;

            });


        RegisterAutoFunction("SDL_SetTextureScaleMode", &::SDL_SetTextureScaleMode);
        // SDL_ScaleMode* RegisterAutoFunction("SDL_GetTextureScaleMode", &::SDL_GetTextureScaleMode);
        RegisterAutoFunction("SDL_GetTextureScaleMode",
            [](SDL_Texture* texture) -> S32 {
                SDL_ScaleMode b;
                SDL_GetTextureScaleMode(texture,&b);
                return (S32)b;
        });

        RegisterAutoFunction("SDL_SetRenderTarget", &::SDL_SetRenderTarget);
        RegisterAutoFunction("SDL_GetRenderTarget", &::SDL_GetRenderTarget);


    } //RegisterCoreFunctions

} //namespace
