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
