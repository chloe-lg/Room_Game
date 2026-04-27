#pragma once
#include <vector>

#include <SFML/Audio.hpp>
#include "Furniture.h"
#include "GameState.h"
#include "Globals.h"
#include "LoadLevel.h"
#include "SFML/Graphics.hpp"

class GameEngine;

class Game : public GameState {
private:
    Game();

    static Game* instance;

    std::vector<Furniture*> furnitureObjects;

    sf::RectangleShape bgGame;
    sf::RectangleShape previewOverlay;
    sf::SoundBuffer placeSoundBuffer;
    sf::Sound* placeSound = nullptr;

    LoadLevel* myLevel = nullptr;
    GameObject* previewImage = nullptr;
    GameObject* previewButton = nullptr;
    Furniture* selectedObject = nullptr;
    int randomNumber = 1;

    float placementRadius = 25.f;
    float previewTimer = 0.f;
    float previewCooldown = 0.f;
    bool isShowingPreview = false;
    bool levelWon = false;

public:
    virtual ~Game() override;

    static GameState* getInstance();
    static void resetInstance();

    void setEntity();
    void loadSound();
    void win();

    virtual void manageState() override;
    virtual void update(float& dt) override;
    virtual void render() override;

    bool isMouseInsidePlayableArea(sf::Vector2i mousePos) const;
    bool isPreviewButtonClicked() const;

    void updatePreview(float dt);
    void updateDragAndDrop();

    void bringObjectToFront(Furniture* myObject);

    int getRandomNumber(int maxValue);
    sf::Vector2f getRandomSpawnPos(Furniture* myObject);

    Furniture* getTopObjectAt(sf::Vector2f mouseWorldPos);

    void randomizeObjects();
    void setupPreviewImage();
    void setupPreviewButton();
    bool areAllObjectsPlaced() const;
};
