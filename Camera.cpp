#include "Camera.h"
#include "Globals.h"

Camera::Camera(float _scrollSpeed) {
    view.setSize({ WIN_WIDTH, WIN_HEIGHT });
    view.setCenter({ WIN_WIDTH / 2.f, WIN_HEIGHT / 2.f });
}

void Camera::update(float dt) {
}

sf::View& Camera::getView() {
    return view;
}
