#include "Furniture.h"

#include <cmath>

Furniture::Furniture(const std::string& objectName, sf::Vector2f pos, sf::Vector2f objectSize, int objectLayer)
    : GameObject(pos.x, pos.y, objectSize.x, objectSize.y) {
    name = objectName;
    finalPos = pos;
    layer = objectLayer;
    finalLayer = objectLayer;
    placed = false;
}

const std::string& Furniture::getName() const {
    return name;
}

const sf::Vector2f& Furniture::getFinalPos() const {
    return finalPos;
}

int Furniture::getLayer() const {
    return layer;
}

int Furniture::getFinalLayer() const {
    return finalLayer;
}

bool Furniture::isPlaced() const {
    return placed;
}

void Furniture::setLayer(int newLayer) {
    layer = newLayer;
}

void Furniture::setPlaced(bool value) {
    placed = value;
}

bool Furniture::isInsideSnapRadius(float radius) const {
    float x = pos.x - finalPos.x;
    float y = pos.y - finalPos.y;
    return std::sqrt(x * x + y * y) <= radius;
}

void Furniture::snap() {
    setPos(finalPos);
    layer = finalLayer;
    placed = true;
}
