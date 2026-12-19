    RegisterAutoFunction("SDL_GetRectEnclosingPointsFloat",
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
