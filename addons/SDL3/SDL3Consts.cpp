//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------

#include "SDL3Functions.h"

namespace DreiZehn{
    void RegisterSDL3Consts(Environment& env) {
        static bool registered = false; if (registered) return; registered = true;
        // ---------------------------------------------------------------------
        //  INIT
        RegisterAutoConstant("SDL_INIT_AUDIO",SDL_INIT_AUDIO);
        RegisterAutoConstant("SDL_INIT_VIDEO",SDL_INIT_VIDEO);
        RegisterAutoConstant("SDL_INIT_JOYSTICK",SDL_INIT_JOYSTICK);
        RegisterAutoConstant("SDL_INIT_GAMEPAD",SDL_INIT_GAMEPAD);
        RegisterAutoConstant("SDL_INIT_EVENTS",SDL_INIT_EVENTS);
        // ---------------------------------------------------------------------
        // Window
        RegisterAutoConstant("SDL_WINDOW_FULLSCREEN",SDL_WINDOW_FULLSCREEN);
        RegisterAutoConstant("SDL_WINDOW_OPENGL",SDL_WINDOW_OPENGL);
        RegisterAutoConstant("SDL_WINDOW_OCCLUDED",SDL_WINDOW_OCCLUDED);
        RegisterAutoConstant("SDL_WINDOW_HIDDEN",SDL_WINDOW_HIDDEN);
        RegisterAutoConstant("SDL_WINDOW_BORDERLESS",SDL_WINDOW_BORDERLESS);
        RegisterAutoConstant("SDL_WINDOW_RESIZABLE",SDL_WINDOW_RESIZABLE);
        RegisterAutoConstant("SDL_WINDOW_MINIMIZED",SDL_WINDOW_MINIMIZED);
        RegisterAutoConstant("SDL_WINDOW_MAXIMIZED",SDL_WINDOW_MAXIMIZED);
        RegisterAutoConstant("SDL_WINDOW_MOUSE_GRABBED",SDL_WINDOW_MOUSE_GRABBED);
        RegisterAutoConstant("SDL_WINDOW_INPUT_FOCUS",SDL_WINDOW_INPUT_FOCUS);
        RegisterAutoConstant("SDL_WINDOW_MOUSE_FOCUS",SDL_WINDOW_MOUSE_FOCUS);
        RegisterAutoConstant("SDL_WINDOW_EXTERNAL",SDL_WINDOW_EXTERNAL);
        RegisterAutoConstant("SDL_WINDOW_MODAL",SDL_WINDOW_MODAL);
        RegisterAutoConstant("SDL_WINDOW_HIGH_PIXEL_DENSITY",SDL_WINDOW_HIGH_PIXEL_DENSITY);
        RegisterAutoConstant("SDL_WINDOW_MOUSE_CAPTURE",SDL_WINDOW_MOUSE_CAPTURE);
        RegisterAutoConstant("SDL_WINDOW_MOUSE_RELATIVE_MODE",SDL_WINDOW_MOUSE_RELATIVE_MODE);
        RegisterAutoConstant("SDL_WINDOW_ALWAYS_ON_TOP",SDL_WINDOW_ALWAYS_ON_TOP);
        RegisterAutoConstant("SDL_WINDOW_UTILITY",SDL_WINDOW_UTILITY);
        RegisterAutoConstant("SDL_WINDOW_TOOLTIP",SDL_WINDOW_TOOLTIP);
        RegisterAutoConstant("SDL_WINDOW_POPUP_MENU",SDL_WINDOW_POPUP_MENU);
        RegisterAutoConstant("SDL_WINDOW_KEYBOARD_GRABBED",SDL_WINDOW_KEYBOARD_GRABBED);
        RegisterAutoConstant("SDL_WINDOW_FILL_DOCUMENT",SDL_WINDOW_FILL_DOCUMENT);
        RegisterAutoConstant("SDL_WINDOW_VULKAN",SDL_WINDOW_VULKAN);
        RegisterAutoConstant("SDL_WINDOW_METAL",SDL_WINDOW_METAL);
        RegisterAutoConstant("SDL_WINDOW_TRANSPARENT",SDL_WINDOW_TRANSPARENT);
        RegisterAutoConstant("SDL_WINDOW_NOT_FOCUSABLE",SDL_WINDOW_NOT_FOCUSABLE);
        // ---------------------------------------------------------------------
        // EVENT
        RegisterAutoConstant("SDL_EVENT_FIRST",SDL_EVENT_FIRST); //ENUM: SDL_EVENT_FIRST
        RegisterAutoConstant("SDL_EVENT_QUIT",SDL_EVENT_QUIT); //ENUM: SDL_EVENT_QUIT
        RegisterAutoConstant("SDL_EVENT_TERMINATING",SDL_EVENT_TERMINATING); //ENUM: SDL_EVENT_TERMINATING
        RegisterAutoConstant("SDL_EVENT_LOW_MEMORY",SDL_EVENT_LOW_MEMORY); //ENUM: SDL_EVENT_LOW_MEMORY
        RegisterAutoConstant("SDL_EVENT_WILL_ENTER_BACKGROUND",SDL_EVENT_WILL_ENTER_BACKGROUND); //ENUM: SDL_EVENT_WILL_ENTER_BACKGROUND
        RegisterAutoConstant("SDL_EVENT_DID_ENTER_BACKGROUND",SDL_EVENT_DID_ENTER_BACKGROUND); //ENUM: SDL_EVENT_DID_ENTER_BACKGROUND
        RegisterAutoConstant("SDL_EVENT_WILL_ENTER_FOREGROUND",SDL_EVENT_WILL_ENTER_FOREGROUND); //ENUM: SDL_EVENT_WILL_ENTER_FOREGROUND
        RegisterAutoConstant("SDL_EVENT_DID_ENTER_FOREGROUND",SDL_EVENT_DID_ENTER_FOREGROUND); //ENUM: SDL_EVENT_DID_ENTER_FOREGROUND
        RegisterAutoConstant("SDL_EVENT_LOCALE_CHANGED",SDL_EVENT_LOCALE_CHANGED); //ENUM: SDL_EVENT_LOCALE_CHANGED
        RegisterAutoConstant("SDL_EVENT_SYSTEM_THEME_CHANGED",SDL_EVENT_SYSTEM_THEME_CHANGED); //ENUM: SDL_EVENT_SYSTEM_THEME_CHANGED
        RegisterAutoConstant("SDL_EVENT_DISPLAY_ORIENTATION",SDL_EVENT_DISPLAY_ORIENTATION); //ENUM: SDL_EVENT_DISPLAY_ORIENTATION
        RegisterAutoConstant("SDL_EVENT_DISPLAY_ADDED",SDL_EVENT_DISPLAY_ADDED); //ENUM: SDL_EVENT_DISPLAY_ADDED
        RegisterAutoConstant("SDL_EVENT_DISPLAY_REMOVED",SDL_EVENT_DISPLAY_REMOVED); //ENUM: SDL_EVENT_DISPLAY_REMOVED
        RegisterAutoConstant("SDL_EVENT_DISPLAY_MOVED",SDL_EVENT_DISPLAY_MOVED); //ENUM: SDL_EVENT_DISPLAY_MOVED
        RegisterAutoConstant("SDL_EVENT_DISPLAY_DESKTOP_MODE_CHANGED",SDL_EVENT_DISPLAY_DESKTOP_MODE_CHANGED); //ENUM: SDL_EVENT_DISPLAY_DESKTOP_MODE_CHANGED
        RegisterAutoConstant("SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED",SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED); //ENUM: SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED
        RegisterAutoConstant("SDL_EVENT_DISPLAY_CONTENT_SCALE_CHANGED",SDL_EVENT_DISPLAY_CONTENT_SCALE_CHANGED); //ENUM: SDL_EVENT_DISPLAY_CONTENT_SCALE_CHANGED
        RegisterAutoConstant("SDL_EVENT_DISPLAY_USABLE_BOUNDS_CHANGED",SDL_EVENT_DISPLAY_USABLE_BOUNDS_CHANGED); //ENUM: SDL_EVENT_DISPLAY_USABLE_BOUNDS_CHANGED
        RegisterAutoConstant("SDL_EVENT_DISPLAY_FIRST",SDL_EVENT_DISPLAY_FIRST); //ENUM: SDL_EVENT_DISPLAY_FIRST
        RegisterAutoConstant("SDL_EVENT_DISPLAY_LAST",SDL_EVENT_DISPLAY_LAST); //ENUM: SDL_EVENT_DISPLAY_LAST
        RegisterAutoConstant("SDL_EVENT_WINDOW_SHOWN",SDL_EVENT_WINDOW_SHOWN); //ENUM: SDL_EVENT_WINDOW_SHOWN
        RegisterAutoConstant("SDL_EVENT_WINDOW_HIDDEN",SDL_EVENT_WINDOW_HIDDEN); //ENUM: SDL_EVENT_WINDOW_HIDDEN
        RegisterAutoConstant("SDL_EVENT_WINDOW_EXPOSED",SDL_EVENT_WINDOW_EXPOSED); //ENUM: SDL_EVENT_WINDOW_EXPOSED
        RegisterAutoConstant("SDL_EVENT_WINDOW_MOVED",SDL_EVENT_WINDOW_MOVED); //ENUM: SDL_EVENT_WINDOW_MOVED
        RegisterAutoConstant("SDL_EVENT_WINDOW_RESIZED",SDL_EVENT_WINDOW_RESIZED); //ENUM: SDL_EVENT_WINDOW_RESIZED
        RegisterAutoConstant("SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED",SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED); //ENUM: SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED
        RegisterAutoConstant("SDL_EVENT_WINDOW_METAL_VIEW_RESIZED",SDL_EVENT_WINDOW_METAL_VIEW_RESIZED); //ENUM: SDL_EVENT_WINDOW_METAL_VIEW_RESIZED
        RegisterAutoConstant("SDL_EVENT_WINDOW_MINIMIZED",SDL_EVENT_WINDOW_MINIMIZED); //ENUM: SDL_EVENT_WINDOW_MINIMIZED
        RegisterAutoConstant("SDL_EVENT_WINDOW_MAXIMIZED",SDL_EVENT_WINDOW_MAXIMIZED); //ENUM: SDL_EVENT_WINDOW_MAXIMIZED
        RegisterAutoConstant("SDL_EVENT_WINDOW_RESTORED",SDL_EVENT_WINDOW_RESTORED); //ENUM: SDL_EVENT_WINDOW_RESTORED
        RegisterAutoConstant("SDL_EVENT_WINDOW_MOUSE_ENTER",SDL_EVENT_WINDOW_MOUSE_ENTER); //ENUM: SDL_EVENT_WINDOW_MOUSE_ENTER
        RegisterAutoConstant("SDL_EVENT_WINDOW_MOUSE_LEAVE",SDL_EVENT_WINDOW_MOUSE_LEAVE); //ENUM: SDL_EVENT_WINDOW_MOUSE_LEAVE
        RegisterAutoConstant("SDL_EVENT_WINDOW_FOCUS_GAINED",SDL_EVENT_WINDOW_FOCUS_GAINED); //ENUM: SDL_EVENT_WINDOW_FOCUS_GAINED
        RegisterAutoConstant("SDL_EVENT_WINDOW_FOCUS_LOST",SDL_EVENT_WINDOW_FOCUS_LOST); //ENUM: SDL_EVENT_WINDOW_FOCUS_LOST
        RegisterAutoConstant("SDL_EVENT_WINDOW_CLOSE_REQUESTED",SDL_EVENT_WINDOW_CLOSE_REQUESTED); //ENUM: SDL_EVENT_WINDOW_CLOSE_REQUESTED
        RegisterAutoConstant("SDL_EVENT_WINDOW_HIT_TEST",SDL_EVENT_WINDOW_HIT_TEST); //ENUM: SDL_EVENT_WINDOW_HIT_TEST
        RegisterAutoConstant("SDL_EVENT_WINDOW_ICCPROF_CHANGED",SDL_EVENT_WINDOW_ICCPROF_CHANGED); //ENUM: SDL_EVENT_WINDOW_ICCPROF_CHANGED
        RegisterAutoConstant("SDL_EVENT_WINDOW_DISPLAY_CHANGED",SDL_EVENT_WINDOW_DISPLAY_CHANGED); //ENUM: SDL_EVENT_WINDOW_DISPLAY_CHANGED
        RegisterAutoConstant("SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED",SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED); //ENUM: SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED
        RegisterAutoConstant("SDL_EVENT_WINDOW_SAFE_AREA_CHANGED",SDL_EVENT_WINDOW_SAFE_AREA_CHANGED); //ENUM: SDL_EVENT_WINDOW_SAFE_AREA_CHANGED
        RegisterAutoConstant("SDL_EVENT_WINDOW_OCCLUDED",SDL_EVENT_WINDOW_OCCLUDED); //ENUM: SDL_EVENT_WINDOW_OCCLUDED
        RegisterAutoConstant("SDL_EVENT_WINDOW_ENTER_FULLSCREEN",SDL_EVENT_WINDOW_ENTER_FULLSCREEN); //ENUM: SDL_EVENT_WINDOW_ENTER_FULLSCREEN
        RegisterAutoConstant("SDL_EVENT_WINDOW_LEAVE_FULLSCREEN",SDL_EVENT_WINDOW_LEAVE_FULLSCREEN); //ENUM: SDL_EVENT_WINDOW_LEAVE_FULLSCREEN
        RegisterAutoConstant("SDL_EVENT_WINDOW_DESTROYED",SDL_EVENT_WINDOW_DESTROYED); //ENUM: SDL_EVENT_WINDOW_DESTROYED
        RegisterAutoConstant("SDL_EVENT_WINDOW_HDR_STATE_CHANGED",SDL_EVENT_WINDOW_HDR_STATE_CHANGED); //ENUM: SDL_EVENT_WINDOW_HDR_STATE_CHANGED
        RegisterAutoConstant("SDL_EVENT_WINDOW_FIRST",SDL_EVENT_WINDOW_FIRST); //ENUM: SDL_EVENT_WINDOW_FIRST
        RegisterAutoConstant("SDL_EVENT_WINDOW_LAST",SDL_EVENT_WINDOW_LAST); //ENUM: SDL_EVENT_WINDOW_LAST
        RegisterAutoConstant("SDL_EVENT_KEY_DOWN",SDL_EVENT_KEY_DOWN); //ENUM: SDL_EVENT_KEY_DOWN
        RegisterAutoConstant("SDL_EVENT_KEY_UP",SDL_EVENT_KEY_UP); //ENUM: SDL_EVENT_KEY_UP
        RegisterAutoConstant("SDL_EVENT_TEXT_EDITING",SDL_EVENT_TEXT_EDITING); //ENUM: SDL_EVENT_TEXT_EDITING
        RegisterAutoConstant("SDL_EVENT_TEXT_INPUT",SDL_EVENT_TEXT_INPUT); //ENUM: SDL_EVENT_TEXT_INPUT
        RegisterAutoConstant("SDL_EVENT_KEYMAP_CHANGED",SDL_EVENT_KEYMAP_CHANGED); //ENUM: SDL_EVENT_KEYMAP_CHANGED
        RegisterAutoConstant("SDL_EVENT_KEYBOARD_ADDED",SDL_EVENT_KEYBOARD_ADDED); //ENUM: SDL_EVENT_KEYBOARD_ADDED
        RegisterAutoConstant("SDL_EVENT_KEYBOARD_REMOVED",SDL_EVENT_KEYBOARD_REMOVED); //ENUM: SDL_EVENT_KEYBOARD_REMOVED
        RegisterAutoConstant("SDL_EVENT_TEXT_EDITING_CANDIDATES",SDL_EVENT_TEXT_EDITING_CANDIDATES); //ENUM: SDL_EVENT_TEXT_EDITING_CANDIDATES
        RegisterAutoConstant("SDL_EVENT_SCREEN_KEYBOARD_SHOWN",SDL_EVENT_SCREEN_KEYBOARD_SHOWN); //ENUM: SDL_EVENT_SCREEN_KEYBOARD_SHOWN
        RegisterAutoConstant("SDL_EVENT_SCREEN_KEYBOARD_HIDDEN",SDL_EVENT_SCREEN_KEYBOARD_HIDDEN); //ENUM: SDL_EVENT_SCREEN_KEYBOARD_HIDDEN
        RegisterAutoConstant("SDL_EVENT_MOUSE_MOTION",SDL_EVENT_MOUSE_MOTION); //ENUM: SDL_EVENT_MOUSE_MOTION
        RegisterAutoConstant("SDL_EVENT_MOUSE_BUTTON_DOWN",SDL_EVENT_MOUSE_BUTTON_DOWN); //ENUM: SDL_EVENT_MOUSE_BUTTON_DOWN
        RegisterAutoConstant("SDL_EVENT_MOUSE_BUTTON_UP",SDL_EVENT_MOUSE_BUTTON_UP); //ENUM: SDL_EVENT_MOUSE_BUTTON_UP
        RegisterAutoConstant("SDL_EVENT_MOUSE_WHEEL",SDL_EVENT_MOUSE_WHEEL); //ENUM: SDL_EVENT_MOUSE_WHEEL
        RegisterAutoConstant("SDL_EVENT_MOUSE_ADDED",SDL_EVENT_MOUSE_ADDED); //ENUM: SDL_EVENT_MOUSE_ADDED
        RegisterAutoConstant("SDL_EVENT_MOUSE_REMOVED",SDL_EVENT_MOUSE_REMOVED); //ENUM: SDL_EVENT_MOUSE_REMOVED
        RegisterAutoConstant("SDL_EVENT_JOYSTICK_AXIS_MOTION",SDL_EVENT_JOYSTICK_AXIS_MOTION); //ENUM: SDL_EVENT_JOYSTICK_AXIS_MOTION
        RegisterAutoConstant("SDL_EVENT_JOYSTICK_BALL_MOTION",SDL_EVENT_JOYSTICK_BALL_MOTION); //ENUM: SDL_EVENT_JOYSTICK_BALL_MOTION
        RegisterAutoConstant("SDL_EVENT_JOYSTICK_HAT_MOTION",SDL_EVENT_JOYSTICK_HAT_MOTION); //ENUM: SDL_EVENT_JOYSTICK_HAT_MOTION
        RegisterAutoConstant("SDL_EVENT_JOYSTICK_BUTTON_DOWN",SDL_EVENT_JOYSTICK_BUTTON_DOWN); //ENUM: SDL_EVENT_JOYSTICK_BUTTON_DOWN
        RegisterAutoConstant("SDL_EVENT_JOYSTICK_BUTTON_UP",SDL_EVENT_JOYSTICK_BUTTON_UP); //ENUM: SDL_EVENT_JOYSTICK_BUTTON_UP
        RegisterAutoConstant("SDL_EVENT_JOYSTICK_ADDED",SDL_EVENT_JOYSTICK_ADDED); //ENUM: SDL_EVENT_JOYSTICK_ADDED
        RegisterAutoConstant("SDL_EVENT_JOYSTICK_REMOVED",SDL_EVENT_JOYSTICK_REMOVED); //ENUM: SDL_EVENT_JOYSTICK_REMOVED
        RegisterAutoConstant("SDL_EVENT_JOYSTICK_BATTERY_UPDATED",SDL_EVENT_JOYSTICK_BATTERY_UPDATED); //ENUM: SDL_EVENT_JOYSTICK_BATTERY_UPDATED
        RegisterAutoConstant("SDL_EVENT_JOYSTICK_UPDATE_COMPLETE",SDL_EVENT_JOYSTICK_UPDATE_COMPLETE); //ENUM: SDL_EVENT_JOYSTICK_UPDATE_COMPLETE
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_AXIS_MOTION",SDL_EVENT_GAMEPAD_AXIS_MOTION); //ENUM: SDL_EVENT_GAMEPAD_AXIS_MOTION
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_BUTTON_DOWN",SDL_EVENT_GAMEPAD_BUTTON_DOWN); //ENUM: SDL_EVENT_GAMEPAD_BUTTON_DOWN
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_BUTTON_UP",SDL_EVENT_GAMEPAD_BUTTON_UP); //ENUM: SDL_EVENT_GAMEPAD_BUTTON_UP
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_ADDED",SDL_EVENT_GAMEPAD_ADDED); //ENUM: SDL_EVENT_GAMEPAD_ADDED
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_REMOVED",SDL_EVENT_GAMEPAD_REMOVED); //ENUM: SDL_EVENT_GAMEPAD_REMOVED
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_REMAPPED",SDL_EVENT_GAMEPAD_REMAPPED); //ENUM: SDL_EVENT_GAMEPAD_REMAPPED
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN",SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN); //ENUM: SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION",SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION); //ENUM: SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_TOUCHPAD_UP",SDL_EVENT_GAMEPAD_TOUCHPAD_UP); //ENUM: SDL_EVENT_GAMEPAD_TOUCHPAD_UP
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_SENSOR_UPDATE",SDL_EVENT_GAMEPAD_SENSOR_UPDATE); //ENUM: SDL_EVENT_GAMEPAD_SENSOR_UPDATE
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_UPDATE_COMPLETE",SDL_EVENT_GAMEPAD_UPDATE_COMPLETE); //ENUM: SDL_EVENT_GAMEPAD_UPDATE_COMPLETE
        RegisterAutoConstant("SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED",SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED); //ENUM: SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED
        RegisterAutoConstant("SDL_EVENT_FINGER_DOWN",SDL_EVENT_FINGER_DOWN); //ENUM: SDL_EVENT_FINGER_DOWN
        RegisterAutoConstant("SDL_EVENT_FINGER_UP",SDL_EVENT_FINGER_UP); //ENUM: SDL_EVENT_FINGER_UP
        RegisterAutoConstant("SDL_EVENT_FINGER_MOTION",SDL_EVENT_FINGER_MOTION); //ENUM: SDL_EVENT_FINGER_MOTION
        RegisterAutoConstant("SDL_EVENT_FINGER_CANCELED",SDL_EVENT_FINGER_CANCELED); //ENUM: SDL_EVENT_FINGER_CANCELED
        RegisterAutoConstant("SDL_EVENT_PINCH_BEGIN",SDL_EVENT_PINCH_BEGIN); //ENUM: SDL_EVENT_PINCH_BEGIN
        RegisterAutoConstant("SDL_EVENT_PINCH_UPDATE",SDL_EVENT_PINCH_UPDATE); //ENUM: SDL_EVENT_PINCH_UPDATE
        RegisterAutoConstant("SDL_EVENT_PINCH_END",SDL_EVENT_PINCH_END); //ENUM: SDL_EVENT_PINCH_END
        RegisterAutoConstant("SDL_EVENT_CLIPBOARD_UPDATE",SDL_EVENT_CLIPBOARD_UPDATE); //ENUM: SDL_EVENT_CLIPBOARD_UPDATE
        RegisterAutoConstant("SDL_EVENT_DROP_FILE",SDL_EVENT_DROP_FILE); //ENUM: SDL_EVENT_DROP_FILE
        RegisterAutoConstant("SDL_EVENT_DROP_TEXT",SDL_EVENT_DROP_TEXT); //ENUM: SDL_EVENT_DROP_TEXT
        RegisterAutoConstant("SDL_EVENT_DROP_BEGIN",SDL_EVENT_DROP_BEGIN); //ENUM: SDL_EVENT_DROP_BEGIN
        RegisterAutoConstant("SDL_EVENT_DROP_COMPLETE",SDL_EVENT_DROP_COMPLETE); //ENUM: SDL_EVENT_DROP_COMPLETE
        RegisterAutoConstant("SDL_EVENT_DROP_POSITION",SDL_EVENT_DROP_POSITION); //ENUM: SDL_EVENT_DROP_POSITION
        RegisterAutoConstant("SDL_EVENT_AUDIO_DEVICE_ADDED",SDL_EVENT_AUDIO_DEVICE_ADDED); //ENUM: SDL_EVENT_AUDIO_DEVICE_ADDED
        RegisterAutoConstant("SDL_EVENT_AUDIO_DEVICE_REMOVED",SDL_EVENT_AUDIO_DEVICE_REMOVED); //ENUM: SDL_EVENT_AUDIO_DEVICE_REMOVED
        RegisterAutoConstant("SDL_EVENT_AUDIO_DEVICE_FORMAT_CHANGED",SDL_EVENT_AUDIO_DEVICE_FORMAT_CHANGED); //ENUM: SDL_EVENT_AUDIO_DEVICE_FORMAT_CHANGED
        RegisterAutoConstant("SDL_EVENT_SENSOR_UPDATE",SDL_EVENT_SENSOR_UPDATE); //ENUM: SDL_EVENT_SENSOR_UPDATE
        RegisterAutoConstant("SDL_EVENT_PEN_PROXIMITY_IN",SDL_EVENT_PEN_PROXIMITY_IN); //ENUM: SDL_EVENT_PEN_PROXIMITY_IN
        RegisterAutoConstant("SDL_EVENT_PEN_PROXIMITY_OUT",SDL_EVENT_PEN_PROXIMITY_OUT); //ENUM: SDL_EVENT_PEN_PROXIMITY_OUT
        RegisterAutoConstant("SDL_EVENT_PEN_DOWN",SDL_EVENT_PEN_DOWN); //ENUM: SDL_EVENT_PEN_DOWN
        RegisterAutoConstant("SDL_EVENT_PEN_UP",SDL_EVENT_PEN_UP); //ENUM: SDL_EVENT_PEN_UP
        RegisterAutoConstant("SDL_EVENT_PEN_BUTTON_DOWN",SDL_EVENT_PEN_BUTTON_DOWN); //ENUM: SDL_EVENT_PEN_BUTTON_DOWN
        RegisterAutoConstant("SDL_EVENT_PEN_BUTTON_UP",SDL_EVENT_PEN_BUTTON_UP); //ENUM: SDL_EVENT_PEN_BUTTON_UP
        RegisterAutoConstant("SDL_EVENT_PEN_MOTION",SDL_EVENT_PEN_MOTION); //ENUM: SDL_EVENT_PEN_MOTION
        RegisterAutoConstant("SDL_EVENT_PEN_AXIS",SDL_EVENT_PEN_AXIS); //ENUM: SDL_EVENT_PEN_AXIS
        RegisterAutoConstant("SDL_EVENT_CAMERA_DEVICE_ADDED",SDL_EVENT_CAMERA_DEVICE_ADDED); //ENUM: SDL_EVENT_CAMERA_DEVICE_ADDED
        RegisterAutoConstant("SDL_EVENT_CAMERA_DEVICE_REMOVED",SDL_EVENT_CAMERA_DEVICE_REMOVED); //ENUM: SDL_EVENT_CAMERA_DEVICE_REMOVED
        RegisterAutoConstant("SDL_EVENT_CAMERA_DEVICE_APPROVED",SDL_EVENT_CAMERA_DEVICE_APPROVED); //ENUM: SDL_EVENT_CAMERA_DEVICE_APPROVED
        RegisterAutoConstant("SDL_EVENT_CAMERA_DEVICE_DENIED",SDL_EVENT_CAMERA_DEVICE_DENIED); //ENUM: SDL_EVENT_CAMERA_DEVICE_DENIED
        RegisterAutoConstant("SDL_EVENT_RENDER_TARGETS_RESET",SDL_EVENT_RENDER_TARGETS_RESET); //ENUM: SDL_EVENT_RENDER_TARGETS_RESET
        RegisterAutoConstant("SDL_EVENT_RENDER_DEVICE_RESET",SDL_EVENT_RENDER_DEVICE_RESET); //ENUM: SDL_EVENT_RENDER_DEVICE_RESET
        RegisterAutoConstant("SDL_EVENT_RENDER_DEVICE_LOST",SDL_EVENT_RENDER_DEVICE_LOST); //ENUM: SDL_EVENT_RENDER_DEVICE_LOST
        RegisterAutoConstant("SDL_EVENT_PRIVATE0",SDL_EVENT_PRIVATE0); //ENUM: SDL_EVENT_PRIVATE0
        RegisterAutoConstant("SDL_EVENT_PRIVATE1",SDL_EVENT_PRIVATE1); //ENUM: SDL_EVENT_PRIVATE1
        RegisterAutoConstant("SDL_EVENT_PRIVATE2",SDL_EVENT_PRIVATE2); //ENUM: SDL_EVENT_PRIVATE2
        RegisterAutoConstant("SDL_EVENT_PRIVATE3",SDL_EVENT_PRIVATE3); //ENUM: SDL_EVENT_PRIVATE3
        RegisterAutoConstant("SDL_EVENT_POLL_SENTINEL",SDL_EVENT_POLL_SENTINEL); //ENUM: SDL_EVENT_POLL_SENTINEL
        RegisterAutoConstant("SDL_EVENT_USER",SDL_EVENT_USER); //ENUM: SDL_EVENT_USER
        RegisterAutoConstant("SDL_EVENT_LAST",SDL_EVENT_LAST); //ENUM: SDL_EVENT_LAST
        RegisterAutoConstant("SDL_EVENT_ENUM_PADDING",SDL_EVENT_ENUM_PADDING); //ENUM: SDL_EVENT_ENUM_PADDING
        RegisterAutoConstant("SDL_ADDEVENT",SDL_ADDEVENT); //ENUM: SDL_ADDEVENT
        RegisterAutoConstant("SDL_PEEKEVENT",SDL_PEEKEVENT); //ENUM: SDL_PEEKEVENT
        RegisterAutoConstant("SDL_GETEVENT",SDL_GETEVENT); //ENUM: SDL_GETEVENT
        // ---------------------------------------------------------------------
        // KEYCODES
        RegisterAutoConstant("SDLK_EXTENDED_MASK",SDLK_EXTENDED_MASK);
        RegisterAutoConstant("SDLK_SCANCODE_MASK",SDLK_SCANCODE_MASK);
        RegisterAutoConstant("SDLK_UNKNOWN",SDLK_UNKNOWN);
        RegisterAutoConstant("SDLK_RETURN",SDLK_RETURN);
        RegisterAutoConstant("SDLK_ESCAPE",SDLK_ESCAPE);
        RegisterAutoConstant("SDLK_BACKSPACE",SDLK_BACKSPACE);
        RegisterAutoConstant("SDLK_TAB",SDLK_TAB);
        RegisterAutoConstant("SDLK_SPACE",SDLK_SPACE);
        RegisterAutoConstant("SDLK_EXCLAIM",SDLK_EXCLAIM);
        RegisterAutoConstant("SDLK_DBLAPOSTROPHE",SDLK_DBLAPOSTROPHE);
        RegisterAutoConstant("SDLK_HASH",SDLK_HASH);
        RegisterAutoConstant("SDLK_DOLLAR",SDLK_DOLLAR);
        RegisterAutoConstant("SDLK_PERCENT",SDLK_PERCENT);
        RegisterAutoConstant("SDLK_AMPERSAND",SDLK_AMPERSAND);
        RegisterAutoConstant("SDLK_APOSTROPHE",SDLK_APOSTROPHE);
        RegisterAutoConstant("SDLK_LEFTPAREN",SDLK_LEFTPAREN);
        RegisterAutoConstant("SDLK_RIGHTPAREN",SDLK_RIGHTPAREN);
        RegisterAutoConstant("SDLK_ASTERISK",SDLK_ASTERISK);
        RegisterAutoConstant("SDLK_PLUS",SDLK_PLUS);
        RegisterAutoConstant("SDLK_COMMA",SDLK_COMMA);
        RegisterAutoConstant("SDLK_MINUS",SDLK_MINUS);
        RegisterAutoConstant("SDLK_PERIOD",SDLK_PERIOD);
        RegisterAutoConstant("SDLK_SLASH",SDLK_SLASH);
        RegisterAutoConstant("SDLK_0",SDLK_0);
        RegisterAutoConstant("SDLK_1",SDLK_1);
        RegisterAutoConstant("SDLK_2",SDLK_2);
        RegisterAutoConstant("SDLK_3",SDLK_3);
        RegisterAutoConstant("SDLK_4",SDLK_4);
        RegisterAutoConstant("SDLK_5",SDLK_5);
        RegisterAutoConstant("SDLK_6",SDLK_6);
        RegisterAutoConstant("SDLK_7",SDLK_7);
        RegisterAutoConstant("SDLK_8",SDLK_8);
        RegisterAutoConstant("SDLK_9",SDLK_9);
        RegisterAutoConstant("SDLK_COLON",SDLK_COLON);
        RegisterAutoConstant("SDLK_SEMICOLON",SDLK_SEMICOLON);
        RegisterAutoConstant("SDLK_LESS",SDLK_LESS);
        RegisterAutoConstant("SDLK_EQUALS",SDLK_EQUALS);
        RegisterAutoConstant("SDLK_GREATER",SDLK_GREATER);
        RegisterAutoConstant("SDLK_QUESTION",SDLK_QUESTION);
        RegisterAutoConstant("SDLK_AT",SDLK_AT);
        RegisterAutoConstant("SDLK_LEFTBRACKET",SDLK_LEFTBRACKET);
        RegisterAutoConstant("SDLK_BACKSLASH",SDLK_BACKSLASH);
        RegisterAutoConstant("SDLK_RIGHTBRACKET",SDLK_RIGHTBRACKET);
        RegisterAutoConstant("SDLK_CARET",SDLK_CARET);
        RegisterAutoConstant("SDLK_UNDERSCORE",SDLK_UNDERSCORE);
        RegisterAutoConstant("SDLK_GRAVE",SDLK_GRAVE);
        RegisterAutoConstant("SDLK_A",SDLK_A);
        RegisterAutoConstant("SDLK_B",SDLK_B);
        RegisterAutoConstant("SDLK_C",SDLK_C);
        RegisterAutoConstant("SDLK_D",SDLK_D);
        RegisterAutoConstant("SDLK_E",SDLK_E);
        RegisterAutoConstant("SDLK_F",SDLK_F);
        RegisterAutoConstant("SDLK_G",SDLK_G);
        RegisterAutoConstant("SDLK_H",SDLK_H);
        RegisterAutoConstant("SDLK_I",SDLK_I);
        RegisterAutoConstant("SDLK_J",SDLK_J);
        RegisterAutoConstant("SDLK_K",SDLK_K);
        RegisterAutoConstant("SDLK_L",SDLK_L);
        RegisterAutoConstant("SDLK_M",SDLK_M);
        RegisterAutoConstant("SDLK_N",SDLK_N);
        RegisterAutoConstant("SDLK_O",SDLK_O);
        RegisterAutoConstant("SDLK_P",SDLK_P);
        RegisterAutoConstant("SDLK_Q",SDLK_Q);
        RegisterAutoConstant("SDLK_R",SDLK_R);
        RegisterAutoConstant("SDLK_S",SDLK_S);
        RegisterAutoConstant("SDLK_T",SDLK_T);
        RegisterAutoConstant("SDLK_U",SDLK_U);
        RegisterAutoConstant("SDLK_V",SDLK_V);
        RegisterAutoConstant("SDLK_W",SDLK_W);
        RegisterAutoConstant("SDLK_X",SDLK_X);
        RegisterAutoConstant("SDLK_Y",SDLK_Y);
        RegisterAutoConstant("SDLK_Z",SDLK_Z);
        RegisterAutoConstant("SDLK_LEFTBRACE",SDLK_LEFTBRACE);
        RegisterAutoConstant("SDLK_PIPE",SDLK_PIPE);
        RegisterAutoConstant("SDLK_RIGHTBRACE",SDLK_RIGHTBRACE);
        RegisterAutoConstant("SDLK_TILDE",SDLK_TILDE);
        RegisterAutoConstant("SDLK_DELETE",SDLK_DELETE);
        RegisterAutoConstant("SDLK_PLUSMINUS",SDLK_PLUSMINUS);
        RegisterAutoConstant("SDLK_CAPSLOCK",SDLK_CAPSLOCK);
        RegisterAutoConstant("SDLK_F1",SDLK_F1);
        RegisterAutoConstant("SDLK_F2",SDLK_F2);
        RegisterAutoConstant("SDLK_F3",SDLK_F3);
        RegisterAutoConstant("SDLK_F4",SDLK_F4);
        RegisterAutoConstant("SDLK_F5",SDLK_F5);
        RegisterAutoConstant("SDLK_F6",SDLK_F6);
        RegisterAutoConstant("SDLK_F7",SDLK_F7);
        RegisterAutoConstant("SDLK_F8",SDLK_F8);
        RegisterAutoConstant("SDLK_F9",SDLK_F9);
        RegisterAutoConstant("SDLK_F10",SDLK_F10);
        RegisterAutoConstant("SDLK_F11",SDLK_F11);
        RegisterAutoConstant("SDLK_F12",SDLK_F12);
        RegisterAutoConstant("SDLK_PRINTSCREEN",SDLK_PRINTSCREEN);
        RegisterAutoConstant("SDLK_SCROLLLOCK",SDLK_SCROLLLOCK);
        RegisterAutoConstant("SDLK_PAUSE",SDLK_PAUSE);
        RegisterAutoConstant("SDLK_INSERT",SDLK_INSERT);
        RegisterAutoConstant("SDLK_HOME",SDLK_HOME);
        RegisterAutoConstant("SDLK_PAGEUP",SDLK_PAGEUP);
        RegisterAutoConstant("SDLK_END",SDLK_END);
        RegisterAutoConstant("SDLK_PAGEDOWN",SDLK_PAGEDOWN);
        RegisterAutoConstant("SDLK_RIGHT",SDLK_RIGHT);
        RegisterAutoConstant("SDLK_LEFT",SDLK_LEFT);
        RegisterAutoConstant("SDLK_DOWN",SDLK_DOWN);
        RegisterAutoConstant("SDLK_UP",SDLK_UP);
        RegisterAutoConstant("SDLK_NUMLOCKCLEAR",SDLK_NUMLOCKCLEAR);
        RegisterAutoConstant("SDLK_KP_DIVIDE",SDLK_KP_DIVIDE);
        RegisterAutoConstant("SDLK_KP_MULTIPLY",SDLK_KP_MULTIPLY);
        RegisterAutoConstant("SDLK_KP_MINUS",SDLK_KP_MINUS);
        RegisterAutoConstant("SDLK_KP_PLUS",SDLK_KP_PLUS);
        RegisterAutoConstant("SDLK_KP_ENTER",SDLK_KP_ENTER);
        RegisterAutoConstant("SDLK_KP_1",SDLK_KP_1);
        RegisterAutoConstant("SDLK_KP_2",SDLK_KP_2);
        RegisterAutoConstant("SDLK_KP_3",SDLK_KP_3);
        RegisterAutoConstant("SDLK_KP_4",SDLK_KP_4);
        RegisterAutoConstant("SDLK_KP_5",SDLK_KP_5);
        RegisterAutoConstant("SDLK_KP_6",SDLK_KP_6);
        RegisterAutoConstant("SDLK_KP_7",SDLK_KP_7);
        RegisterAutoConstant("SDLK_KP_8",SDLK_KP_8);
        RegisterAutoConstant("SDLK_KP_9",SDLK_KP_9);
        RegisterAutoConstant("SDLK_KP_0",SDLK_KP_0);
        RegisterAutoConstant("SDLK_KP_PERIOD",SDLK_KP_PERIOD);
        RegisterAutoConstant("SDLK_APPLICATION",SDLK_APPLICATION);
        RegisterAutoConstant("SDLK_POWER",SDLK_POWER);
        RegisterAutoConstant("SDLK_KP_EQUALS",SDLK_KP_EQUALS);
        RegisterAutoConstant("SDLK_F13",SDLK_F13);
        RegisterAutoConstant("SDLK_F14",SDLK_F14);
        RegisterAutoConstant("SDLK_F15",SDLK_F15);
        RegisterAutoConstant("SDLK_F16",SDLK_F16);
        RegisterAutoConstant("SDLK_F17",SDLK_F17);
        RegisterAutoConstant("SDLK_F18",SDLK_F18);
        RegisterAutoConstant("SDLK_F19",SDLK_F19);
        RegisterAutoConstant("SDLK_F20",SDLK_F20);
        RegisterAutoConstant("SDLK_F21",SDLK_F21);
        RegisterAutoConstant("SDLK_F22",SDLK_F22);
        RegisterAutoConstant("SDLK_F23",SDLK_F23);
        RegisterAutoConstant("SDLK_F24",SDLK_F24);
        RegisterAutoConstant("SDLK_EXECUTE",SDLK_EXECUTE);
        RegisterAutoConstant("SDLK_HELP",SDLK_HELP);
        RegisterAutoConstant("SDLK_MENU",SDLK_MENU);
        RegisterAutoConstant("SDLK_SELECT",SDLK_SELECT);
        RegisterAutoConstant("SDLK_STOP",SDLK_STOP);
        RegisterAutoConstant("SDLK_AGAIN",SDLK_AGAIN);
        RegisterAutoConstant("SDLK_UNDO",SDLK_UNDO);
        RegisterAutoConstant("SDLK_CUT",SDLK_CUT);
        RegisterAutoConstant("SDLK_COPY",SDLK_COPY);
        RegisterAutoConstant("SDLK_PASTE",SDLK_PASTE);
        RegisterAutoConstant("SDLK_FIND",SDLK_FIND);
        RegisterAutoConstant("SDLK_MUTE",SDLK_MUTE);
        RegisterAutoConstant("SDLK_VOLUMEUP",SDLK_VOLUMEUP);
        RegisterAutoConstant("SDLK_VOLUMEDOWN",SDLK_VOLUMEDOWN);
        RegisterAutoConstant("SDLK_KP_COMMA",SDLK_KP_COMMA);
        RegisterAutoConstant("SDLK_KP_EQUALSAS400",SDLK_KP_EQUALSAS400);
        RegisterAutoConstant("SDLK_ALTERASE",SDLK_ALTERASE);
        RegisterAutoConstant("SDLK_SYSREQ",SDLK_SYSREQ);
        RegisterAutoConstant("SDLK_CANCEL",SDLK_CANCEL);
        RegisterAutoConstant("SDLK_CLEAR",SDLK_CLEAR);
        RegisterAutoConstant("SDLK_PRIOR",SDLK_PRIOR);
        RegisterAutoConstant("SDLK_RETURN2",SDLK_RETURN2);
        RegisterAutoConstant("SDLK_SEPARATOR",SDLK_SEPARATOR);
        RegisterAutoConstant("SDLK_OUT",SDLK_OUT);
        RegisterAutoConstant("SDLK_OPER",SDLK_OPER);
        RegisterAutoConstant("SDLK_CLEARAGAIN",SDLK_CLEARAGAIN);
        RegisterAutoConstant("SDLK_CRSEL",SDLK_CRSEL);
        RegisterAutoConstant("SDLK_EXSEL",SDLK_EXSEL);
        RegisterAutoConstant("SDLK_FRONT",SDLK_FRONT);
        RegisterAutoConstant("SDLK_KP_00",SDLK_KP_00);
        RegisterAutoConstant("SDLK_KP_000",SDLK_KP_000);
        RegisterAutoConstant("SDLK_THOUSANDSSEPARATOR",SDLK_THOUSANDSSEPARATOR);
        RegisterAutoConstant("SDLK_DECIMALSEPARATOR",SDLK_DECIMALSEPARATOR);
        RegisterAutoConstant("SDLK_CURRENCYUNIT",SDLK_CURRENCYUNIT);
        RegisterAutoConstant("SDLK_CURRENCYSUBUNIT",SDLK_CURRENCYSUBUNIT);
        RegisterAutoConstant("SDLK_KP_LEFTPAREN",SDLK_KP_LEFTPAREN);
        RegisterAutoConstant("SDLK_KP_RIGHTPAREN",SDLK_KP_RIGHTPAREN);
        RegisterAutoConstant("SDLK_KP_LEFTBRACE",SDLK_KP_LEFTBRACE);
        RegisterAutoConstant("SDLK_KP_RIGHTBRACE",SDLK_KP_RIGHTBRACE);
        RegisterAutoConstant("SDLK_KP_TAB",SDLK_KP_TAB);
        RegisterAutoConstant("SDLK_KP_BACKSPACE",SDLK_KP_BACKSPACE);
        RegisterAutoConstant("SDLK_KP_A",SDLK_KP_A);
        RegisterAutoConstant("SDLK_KP_B",SDLK_KP_B);
        RegisterAutoConstant("SDLK_KP_C",SDLK_KP_C);
        RegisterAutoConstant("SDLK_KP_D",SDLK_KP_D);
        RegisterAutoConstant("SDLK_KP_E",SDLK_KP_E);
        RegisterAutoConstant("SDLK_KP_F",SDLK_KP_F);
        RegisterAutoConstant("SDLK_KP_XOR",SDLK_KP_XOR);
        RegisterAutoConstant("SDLK_KP_POWER",SDLK_KP_POWER);
        RegisterAutoConstant("SDLK_KP_PERCENT",SDLK_KP_PERCENT);
        RegisterAutoConstant("SDLK_KP_LESS",SDLK_KP_LESS);
        RegisterAutoConstant("SDLK_KP_GREATER",SDLK_KP_GREATER);
        RegisterAutoConstant("SDLK_KP_AMPERSAND",SDLK_KP_AMPERSAND);
        RegisterAutoConstant("SDLK_KP_DBLAMPERSAND",SDLK_KP_DBLAMPERSAND);
        RegisterAutoConstant("SDLK_KP_VERTICALBAR",SDLK_KP_VERTICALBAR);
        RegisterAutoConstant("SDLK_KP_DBLVERTICALBAR",SDLK_KP_DBLVERTICALBAR);
        RegisterAutoConstant("SDLK_KP_COLON",SDLK_KP_COLON);
        RegisterAutoConstant("SDLK_KP_HASH",SDLK_KP_HASH);
        RegisterAutoConstant("SDLK_KP_SPACE",SDLK_KP_SPACE);
        RegisterAutoConstant("SDLK_KP_AT",SDLK_KP_AT);
        RegisterAutoConstant("SDLK_KP_EXCLAM",SDLK_KP_EXCLAM);
        RegisterAutoConstant("SDLK_KP_MEMSTORE",SDLK_KP_MEMSTORE);
        RegisterAutoConstant("SDLK_KP_MEMRECALL",SDLK_KP_MEMRECALL);
        RegisterAutoConstant("SDLK_KP_MEMCLEAR",SDLK_KP_MEMCLEAR);
        RegisterAutoConstant("SDLK_KP_MEMADD",SDLK_KP_MEMADD);
        RegisterAutoConstant("SDLK_KP_MEMSUBTRACT",SDLK_KP_MEMSUBTRACT);
        RegisterAutoConstant("SDLK_KP_MEMMULTIPLY",SDLK_KP_MEMMULTIPLY);
        RegisterAutoConstant("SDLK_KP_MEMDIVIDE",SDLK_KP_MEMDIVIDE);
        RegisterAutoConstant("SDLK_KP_PLUSMINUS",SDLK_KP_PLUSMINUS);
        RegisterAutoConstant("SDLK_KP_CLEAR",SDLK_KP_CLEAR);
        RegisterAutoConstant("SDLK_KP_CLEARENTRY",SDLK_KP_CLEARENTRY);
        RegisterAutoConstant("SDLK_KP_BINARY",SDLK_KP_BINARY);
        RegisterAutoConstant("SDLK_KP_OCTAL",SDLK_KP_OCTAL);
        RegisterAutoConstant("SDLK_KP_DECIMAL",SDLK_KP_DECIMAL);
        RegisterAutoConstant("SDLK_KP_HEXADECIMAL",SDLK_KP_HEXADECIMAL);
        RegisterAutoConstant("SDLK_LCTRL",SDLK_LCTRL);
        RegisterAutoConstant("SDLK_LSHIFT",SDLK_LSHIFT);
        RegisterAutoConstant("SDLK_LALT",SDLK_LALT);
        RegisterAutoConstant("SDLK_LGUI",SDLK_LGUI);
        RegisterAutoConstant("SDLK_RCTRL",SDLK_RCTRL);
        RegisterAutoConstant("SDLK_RSHIFT",SDLK_RSHIFT);
        RegisterAutoConstant("SDLK_RALT",SDLK_RALT);
        RegisterAutoConstant("SDLK_RGUI",SDLK_RGUI);
        RegisterAutoConstant("SDLK_MODE",SDLK_MODE);
        RegisterAutoConstant("SDLK_SLEEP",SDLK_SLEEP);
        RegisterAutoConstant("SDLK_WAKE",SDLK_WAKE);
        RegisterAutoConstant("SDLK_CHANNEL_INCREMENT",SDLK_CHANNEL_INCREMENT);
        RegisterAutoConstant("SDLK_CHANNEL_DECREMENT",SDLK_CHANNEL_DECREMENT);
        RegisterAutoConstant("SDLK_MEDIA_PLAY",SDLK_MEDIA_PLAY);
        RegisterAutoConstant("SDLK_MEDIA_PAUSE",SDLK_MEDIA_PAUSE);
        RegisterAutoConstant("SDLK_MEDIA_RECORD",SDLK_MEDIA_RECORD);
        RegisterAutoConstant("SDLK_MEDIA_FAST_FORWARD",SDLK_MEDIA_FAST_FORWARD);
        RegisterAutoConstant("SDLK_MEDIA_REWIND",SDLK_MEDIA_REWIND);
        RegisterAutoConstant("SDLK_MEDIA_NEXT_TRACK",SDLK_MEDIA_NEXT_TRACK);
        RegisterAutoConstant("SDLK_MEDIA_PREVIOUS_TRACK",SDLK_MEDIA_PREVIOUS_TRACK);
        RegisterAutoConstant("SDLK_MEDIA_STOP",SDLK_MEDIA_STOP);
        RegisterAutoConstant("SDLK_MEDIA_EJECT",SDLK_MEDIA_EJECT);
        RegisterAutoConstant("SDLK_MEDIA_PLAY_PAUSE",SDLK_MEDIA_PLAY_PAUSE);
        RegisterAutoConstant("SDLK_MEDIA_SELECT",SDLK_MEDIA_SELECT);
        RegisterAutoConstant("SDLK_AC_NEW",SDLK_AC_NEW);
        RegisterAutoConstant("SDLK_AC_OPEN",SDLK_AC_OPEN);
        RegisterAutoConstant("SDLK_AC_CLOSE",SDLK_AC_CLOSE);
        RegisterAutoConstant("SDLK_AC_EXIT",SDLK_AC_EXIT);
        RegisterAutoConstant("SDLK_AC_SAVE",SDLK_AC_SAVE);
        RegisterAutoConstant("SDLK_AC_PRINT",SDLK_AC_PRINT);
        RegisterAutoConstant("SDLK_AC_PROPERTIES",SDLK_AC_PROPERTIES);
        RegisterAutoConstant("SDLK_AC_SEARCH",SDLK_AC_SEARCH);
        RegisterAutoConstant("SDLK_AC_HOME",SDLK_AC_HOME);
        RegisterAutoConstant("SDLK_AC_BACK",SDLK_AC_BACK);
        RegisterAutoConstant("SDLK_AC_FORWARD",SDLK_AC_FORWARD);
        RegisterAutoConstant("SDLK_AC_STOP",SDLK_AC_STOP);
        RegisterAutoConstant("SDLK_AC_REFRESH",SDLK_AC_REFRESH);
        RegisterAutoConstant("SDLK_AC_BOOKMARKS",SDLK_AC_BOOKMARKS);
        RegisterAutoConstant("SDLK_SOFTLEFT",SDLK_SOFTLEFT);
        RegisterAutoConstant("SDLK_SOFTRIGHT",SDLK_SOFTRIGHT);
        RegisterAutoConstant("SDLK_CALL",SDLK_CALL);
        RegisterAutoConstant("SDLK_ENDCALL",SDLK_ENDCALL);
        RegisterAutoConstant("SDLK_LEFT_TAB",SDLK_LEFT_TAB);
        RegisterAutoConstant("SDLK_LEVEL5_SHIFT",SDLK_LEVEL5_SHIFT);
        RegisterAutoConstant("SDLK_MULTI_KEY_COMPOSE",SDLK_MULTI_KEY_COMPOSE);
        RegisterAutoConstant("SDLK_LMETA",SDLK_LMETA);
        RegisterAutoConstant("SDLK_RMETA",SDLK_RMETA);
        RegisterAutoConstant("SDLK_LHYPER",SDLK_LHYPER);
        RegisterAutoConstant("SDLK_RHYPER",SDLK_RHYPER);
        RegisterAutoConstant("SDL_KMOD_NONE",SDL_KMOD_NONE);
        RegisterAutoConstant("SDL_KMOD_LSHIFT",SDL_KMOD_LSHIFT);
        RegisterAutoConstant("SDL_KMOD_RSHIFT",SDL_KMOD_RSHIFT);
        RegisterAutoConstant("SDL_KMOD_LEVEL5",SDL_KMOD_LEVEL5);
        RegisterAutoConstant("SDL_KMOD_LCTRL",SDL_KMOD_LCTRL);
        RegisterAutoConstant("SDL_KMOD_RCTRL",SDL_KMOD_RCTRL);
        RegisterAutoConstant("SDL_KMOD_LALT",SDL_KMOD_LALT);
        RegisterAutoConstant("SDL_KMOD_RALT",SDL_KMOD_RALT);
        RegisterAutoConstant("SDL_KMOD_LGUI",SDL_KMOD_LGUI);
        RegisterAutoConstant("SDL_KMOD_RGUI",SDL_KMOD_RGUI);
        RegisterAutoConstant("SDL_KMOD_NUM",SDL_KMOD_NUM);
        RegisterAutoConstant("SDL_KMOD_CAPS",SDL_KMOD_CAPS);
        RegisterAutoConstant("SDL_KMOD_MODE",SDL_KMOD_MODE);
        RegisterAutoConstant("SDL_KMOD_SCROLL",SDL_KMOD_SCROLL);
        RegisterAutoConstant("SDL_KMOD_CTRL",SDL_KMOD_CTRL);
        RegisterAutoConstant("SDL_KMOD_SHIFT",SDL_KMOD_SHIFT);
        RegisterAutoConstant("SDL_KMOD_ALT",SDL_KMOD_ALT);
        RegisterAutoConstant("SDL_KMOD_GUI",SDL_KMOD_GUI);

    }
}
