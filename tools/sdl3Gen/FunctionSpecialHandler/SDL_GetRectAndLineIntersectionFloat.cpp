    RegisterAutoFunction("SDL_GetRectAndLineIntersectionFloat",
        [](const SDL_FRect& rect, float x1, float y1, float x2, float y2) -> std::optional<std::vector<SDL_FPoint>> {
            if (::SDL_GetRectAndLineIntersectionFloat(&rect, &x1, &y1, &x2, &y2)) {
                return std::vector<SDL_FPoint>{ SDL_FPoint{x1, y1}, SDL_FPoint{x2, y2} };
            }
            return std::nullopt;
        }
    );
