================================================================================
##  SDL3 parser .... ongoing process .... 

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
            

            
## Meta Rock'n Roll!! DreiZehn > 1.0 :D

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
            
