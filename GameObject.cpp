#include "GameObject.h"

#include "GameEngine.h"

GameObject::GameObject(float x, float y) : GameObject(x, y, 50.f, 50.f) {
}

GameObject::GameObject(float x, float y, float w, float h) : pos({ x, y }), size({ w, h }), visibility(true), tex(nullptr), scale({ 1.f, 1.f }) {
    color = sf::Color::White;
    rect.setFillColor(color);
    rect.setPosition(pos);
    rect.setSize(size);
    rect.setScale(scale);
}

GameObject::~GameObject() {
}

sf::Texture* GameObject::getTexture() {
    return tex;
}

sf::Vector2f& GameObject::getPos() {
    return pos;
}

sf::Vector2f& GameObject::getSize() {
    return size;
}

void GameObject::setTexture(sf::Texture* nTex) {
    tex = nTex;
}

void GameObject::setColor(sf::Color nColor) {
    color = nColor;
    rect.setFillColor(nColor);
}

void GameObject::setPos(sf::Vector2f nPos) {
    pos = nPos;
    rect.setPosition(nPos);
}

void GameObject::setSize(sf::Vector2f nSize) {
    size = nSize;
    rect.setSize(nSize);
}

void GameObject::setScale(sf::Vector2f nScale) {
    scale = nScale;
    rect.setScale(nScale);
}

bool GameObject::containsPoint(sf::Vector2f point) const {
    return rect.getGlobalBounds().contains(point);
}

void GameObject::setVisibilityTrue() {
    visibility = true;
}

void GameObject::setVisibilityFalse() {
    visibility = false;
}

void GameObject::update(float& dt) {
}

void GameObject::render() {
    if (visibility) {
        if (tex != nullptr) {
            rect.setTexture(tex);
        }
        GameEngine::window->draw(rect);
    }
}
