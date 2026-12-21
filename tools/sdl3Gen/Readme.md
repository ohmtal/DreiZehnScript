================================================================================
##  SDL3 parser .... ongoing process .... 

## Port SDL3 (1.0d)
Only Bugfixes now! Do not go to i want it faster madness - fast enough for small games.
When i get the field access fast"er" again it's time to use it ;) << I did but i got it slower again *lol* 4.9sec => 6.8sec test_struct
With native types and trampoline in place it should be much easier to "auto" link SDL3. 
I need to skip some but i will start with `SDL_rect.h` then renderer and input.

- [X] enum problem : SDL_AudioFormat
    - [X] they are not handled as CONST ==> "kind":"enum_constant"
    - [X] they are unknown when add as a struct member ==> `struct ValueConverter<T, std::enable_if_t<std::is_enum_v<T>>>`
    
    
- [X] const: `./run.sh SDL_keycode.h`
- [X] structs: `/run.sh SDL_rect.h`

- [X] handles: 
    - [X] broke my json parser: `[error] Expected ',' or ']'`
    - [X]  {"file":"SDL_video.h","kind":"handle","subkind":"opaque_struct","name":"SDL_Window"}
        - [X] SDL_Window => `kind::handle` + `subkind:opaque_struct`
            - [X] need a list of destructors: example: SDL_Window => SDL_DestroyWindow
                - `src/dynapi/SDL_dynapi_procs.h`
                    - `SDL_DYNAPI_PROC(void,SDL_DestroyWindow,(SDL_Window *a),(a),)`
                    - `SDL_Destroy*`, `SDL_Close`
        - [X] SDL_WindowID => `kind::handle` + `subkind:id`
            - `typedef Uint32 SDL_WindowID;` it's a type alias ... do i need it ?  
            -  add to code as "hint"
        - [X] SDL_GLContext => `kind::handle` + `subkind:pointer` 
            - `typedef struct SDL_GLContextState *SDL_GLContext;` no idea what todo with it
            -  add to code as "hint"
    - [ ] `./run.sh SDL_video.h`

- [X] Functions
    
- NOTE errors in files: 
    - json/SDL_endian.h.json
        - [warn] Field `union (unnamed at /usr/include/SDL3/SDL_endian.h:410:5)` is not a valid variable name
            - SDL_SwapFloat
    - json/SDL_haptic.h.json
        - [error] usage size: int size() - get to size (count)
            - must be a empty param ???
    - json/SDL_gamepad.h.json 
        - LOTS OF: [warn] Field `union (unnamed at /usr/include/SDL3/SDL_gamepad.h:271:5)` is not a valid variable name
            - SDL_GamepadBinding
    
- a bit frustrated with the autogen at the moment. i guess manually would be better
    
`------------------------------------------------------------------------------`
`------------------------------------------------------------------------------`
    
`!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!`

**ported to SDL3 with templates - StarField_new (from StarField2) => ~10sec - the templates sucks ...**

`!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!`
    
- do i try to rollback single structs or what ? - i dont know - this is not funny.
- do i rollback to 0.93 ??!!! and put this in a dead Branch ?? shit i added some 
  new functions and fixed some issues. I wish i had tagged to 4.9 sec struct
  the direct pointer access for struct in struct made it soo slow. The storage
  is also altered for that. 
  
`------------------------------------------------------------------------------`
`------------------------------------------------------------------------------`
    
- [ ] the implementBody must go into a header file! 

- [ ] not created in
    - SDL_pixels: IMPLEMENT_DREIZEHN_HANDLE(SDL_Color*, nullptr) ??
    - SDL_Surface:  IMPLEMENT_DREIZEHN_HANDLE(SDL_Surface*, SDL_DestroySurface)   
    
    
- [ ] unions:
    - SDL_Event => `kind:union` 

- [ ] callback        








### Meta Rock'n Roll!! DreiZehn > 1.0 :D

```
RegisterAutoFunction("SDL_GetRectEnclosingPoints",
    [](const std::vector<SDL_FPoint>& points, const SDL_FRect* clip) -> std::optional<SDL_FRect>
{
        SDL_FRect result{};
        if (SDL_GetRectEnclosingPointsFloat(points.data(), (int)points.size(), clip, &result)) {
            return result;
        }
        return std::nullopt;
    },
    std::make_tuple(static_cast<const SDL_FRect*>(nullptr))
);
```


### Pre Templates:

- [X] common/FileTools.13
- [X] common/JSONParser.13
    
- [ ] sdl3 clang header tool 
    - [X] test and move into DreiZehn tools
    - [ ] create a json parser using DreiZehn :D 
        - [X] lexer / tokenizer
        - [X] consts
        - [X] structs (basic)
        - [X] write a reusable load/save  file - should be in common scripts (new folder) 
        - [X] change the parser to recursive to handle multiple lines 
        - [X] remove stdin here and load the definition from file it does not change so often!
                This enable my console again - i guess.
        - [X] separate the Tokenizer 
        - [ ] functions
            - heavy stuff - i started adding function calls 
                - [ ] arguments
                - [ ] result value
            - adding  hints for function parameter to know what is an array like the points:
            - `bool SDL_GetRectEnclosingPointsFloat(const SDL_FPoint *points, int count, const SDL_FRect *clip, SDL_FRect *result);`
                - "points": { "passing": "array", "size_by": "count" },
                - "clip": { "passing": "in_ref" },
                - "result": { "passing": "out_ref" }}
            - OR: simply skip :P ... not sure
            - [ ] load hints 
        - [ ] write a sourcefiles
            

            
            
