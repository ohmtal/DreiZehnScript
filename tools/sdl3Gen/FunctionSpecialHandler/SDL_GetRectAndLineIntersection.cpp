    RegisterAutoFunction("SDL_GetRectAndLineIntersection",
        [](const SDL_Rect& rect, int x1, int y1, int x2, int y2) -> std::optional<std::vector<SDL_Point>> {
            if (::SDL_GetRectAndLineIntersection(&rect, &x1, &y1, &x2, &y2)) {
                return std::vector<SDL_Point>{ SDL_Point{x1, y1}, SDL_Point{x2, y2} };
            }
            return std::nullopt;
        }
    );
