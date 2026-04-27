#pragma once
#include "GameObject.h"

class Furniture : public GameObject {
private:
    std::string name;
    sf::Vector2f finalPos;
    int layer;
    int finalLayer;
    bool placed;

public:
    Furniture(const std::string& objectName, sf::Vector2f pos, sf::Vector2f objectSize, int objectLayer);
    ~Furniture() override = default;

    const std::string& getName() const;
    const sf::Vector2f& getFinalPos() const;
    int getLayer() const;
    int getFinalLayer() const;
    bool isPlaced() const;

    void setLayer(int newLayer);
    void setPlaced(bool value);

    bool isInsideSnapRadius(float radius) const;
    void snap();
};
