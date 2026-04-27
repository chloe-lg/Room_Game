#pragma once
#include "SFML/Graphics.hpp"

class Camera {
private:
    sf::View view;

public:
    Camera() = default;
    Camera(float scrollSpeed);
    ~Camera() = default;

    void update(float dt);
    sf::View& getView();
};
