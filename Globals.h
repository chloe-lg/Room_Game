#pragma once
#include <SFML/Window/VideoMode.hpp>

inline sf::VideoMode DESKTOP_MODE = sf::VideoMode::getDesktopMode();
inline float WIN_WIDTH = DESKTOP_MODE.size.x;
inline float WIN_HEIGHT = DESKTOP_MODE.size.y;

inline float LEVEL_WIDTH = 1200.f;
inline float LEVEL_HEIGHT = 2160.f;
