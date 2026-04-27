#pragma once
#include "SFML/Graphics.hpp"

class GameObject {
protected:
    sf::Texture* tex;
    sf::Color color;

    sf::Vector2f pos;
    sf::Vector2f size;
    sf::Vector2f scale;

    sf::RectangleShape rect;
    bool visibility;
public:
    GameObject() = default;
    GameObject(float x, float y);
    GameObject(float x, float y, float w, float h);
    virtual ~GameObject();

    sf::Texture* getTexture();
    sf::Vector2f& getPos();
    sf::Vector2f& getSize();

    void setTexture(sf::Texture* tex);
    void setColor(sf::Color nColor);

    void setPos(sf::Vector2f nPos);
    void setSize(sf::Vector2f nSize);
    void setScale(sf::Vector2f scale);

    bool containsPoint(sf::Vector2f point) const;

    void setVisibilityTrue();
    void setVisibilityFalse();

    virtual void update(float& dt);
    virtual void render();
};
