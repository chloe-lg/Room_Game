#include "Game.h"

#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include "GameEngine.h"
#include "Textures.h"

Game* Game::instance = nullptr;

Game::Game() {
}

Game::~Game() {
    delete previewImage;
    previewImage = nullptr;
    delete previewButton;
    previewButton = nullptr;
    delete placeSound;
    placeSound = nullptr;

    delete myLevel;
    myLevel = nullptr;

    furnitureObjects.clear();
    selectedObject = nullptr;
    instance = nullptr;
}

GameState* Game::getInstance() {
    if (instance == nullptr) {
        instance = new Game();
        instance->setEntity();
    }
    return instance;
}

void Game::resetInstance() {
    delete instance;
    instance = nullptr;
}

void Game::setEntity() {
    loadSound();

    myLevel = new LoadLevel();
    myLevel->loadLevel();
    myLevel->assignTextures();

    for (auto& currentObject : myLevel->furniture) {
        furnitureObjects.push_back(currentObject);
    }

    randomizeObjects();

    sf::Texture& bgTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::bg_game);
    bgGame.setTexture(&bgTexture);
    bgGame.setSize({ WIN_WIDTH, WIN_HEIGHT });
    bgGame.setPosition({ 0.f, 0.f });

    setupPreviewButton();
    setupPreviewImage();
}

void Game::loadSound() {
    placeSoundBuffer.loadFromFile("assets/sound.mp3");
    placeSound = new sf::Sound(placeSoundBuffer);
}

void Game::manageState() {
    if (Input::getInstance()->isKeyPressed(sf::Keyboard::Key::Escape)) {
        pause();
        GameEngine::activeStates.push_back(Menu::getInstance(MenuType::PauseMenu));
    }
}

void Game::update(float& dt) {
    updatePreview(dt);

    if (!isShowingPreview) {
        updateDragAndDrop();
    }

    for (auto& e : furnitureObjects) {
        e->update(dt);
    }

    if (!levelWon && areAllObjectsPlaced()) {
        levelWon = true;
        win();
    }
}

void Game::render() {
    GameEngine::window->setView(GameEngine::window->getDefaultView());
    GameEngine::window->draw(bgGame);

    for (int layer = 0; layer <= 6; layer++) {
        for (auto& currentObject : furnitureObjects) {
            if (currentObject->getLayer() == layer) {
                currentObject->render();
            }
        }
    }

    previewButton->render();

    if (isShowingPreview) {
        GameEngine::window->draw(previewOverlay);
        previewImage->render();
    }
}

void Game::win() {
    nextState();
    GameEngine::activeStates.push_back(Menu::getInstance(MenuType::WinMenu));
}

bool Game::isMouseInsidePlayableArea(sf::Vector2i mousePos) const {
    return mousePos.x >= 0 && mousePos.x <= WIN_WIDTH && mousePos.y >= 0 && mousePos.y <= WIN_HEIGHT;
}

bool Game::isPreviewButtonClicked() const {
    sf::Vector2i mousePos = sf::Mouse::getPosition(*GameEngine::window);
    sf::Vector2f mouseFloatPos(mousePos);
    return Input::getInstance()->isMousePressed(sf::Mouse::Button::Left) && previewButton->containsPoint(mouseFloatPos);
}

void Game::updatePreview(float dt) {
    if (isShowingPreview) {
        previewTimer -= dt;
        previewButton->setTexture(&Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_map_cooldown));

        if (previewTimer <= 0.f) {
            previewTimer = 0.f;
            isShowingPreview = false;
            previewCooldown = 10.f;
        }
        return;
    }

    if (previewCooldown > 0.f) {
        previewCooldown -= dt;
        previewButton->setTexture(&Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_map_cooldown));
    }
    else {
        previewCooldown = 0.f;
        previewButton->setTexture(&Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_map));
    }

    if (isPreviewButtonClicked() && previewCooldown <= 0.f) {
        isShowingPreview = true;
        previewTimer = 5.f;
        selectedObject = nullptr;
    }
}

void Game::bringObjectToFront(Furniture* myObject) {
    int count = furnitureObjects.size();

    for (int i = 0; i < count; i++) {
        if (furnitureObjects[i] == myObject) {
            furnitureObjects.erase(furnitureObjects.begin() + i);
            furnitureObjects.push_back(myObject);
            return;
        }
    }
}

void Game::updateDragAndDrop() {
    bool leftMouseDown = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
    sf::Vector2i mousePixelPos = sf::Mouse::getPosition(*GameEngine::window);

    if (!isMouseInsidePlayableArea(mousePixelPos)) {
        if (!leftMouseDown) {
            selectedObject = nullptr;
        }
        return;
    }

    sf::Vector2f mouseWorldPos(mousePixelPos);

    if (selectedObject == nullptr && Input::getInstance()->isMousePressed(sf::Mouse::Button::Left)) {
        selectedObject = getTopObjectAt(mouseWorldPos);

        if (selectedObject == nullptr) return;

        bringObjectToFront(selectedObject);
        selectedObject->setPlaced(false);
        selectedObject->setLayer(5);
    }

    if (selectedObject != nullptr) {
        if (leftMouseDown) {
            selectedObject->setPlaced(false);
            selectedObject->setPos({ mouseWorldPos.x - selectedObject->getSize().x / 2.f, mouseWorldPos.y - selectedObject->getSize().y / 2.f });
        }
        else {
            if (selectedObject->isInsideSnapRadius(placementRadius)) {
                selectedObject->snap();
                placeSound->play();
            }
            else {
                selectedObject->setLayer(5);
            }

            selectedObject = nullptr;
        }
    }
}

int Game::getRandomNumber(int maxValue) {
    randomNumber = randomNumber * 73 + 19;
    if (randomNumber < 0) {
        randomNumber = -randomNumber;
    }
    return randomNumber % maxValue;
}

sf::Vector2f Game::getRandomSpawnPos(Furniture* myObject) {
    float maxX = WIN_WIDTH - myObject->getSize().x;
    float maxY = WIN_HEIGHT - myObject->getSize().y;

    if (maxX < 0.f) {
        maxX = 0.f;
    }

    if (maxY < 0.f) {
        maxY = 0.f;
    }

    float randomPartX = getRandomNumber(1000) / 1000.f;
    float randomPartY = getRandomNumber(1000) / 1000.f;
    float randomX = randomPartX * maxX;
    float randomY = randomPartY * maxY;

    return { randomX, randomY };
}

Furniture* Game::getTopObjectAt(sf::Vector2f mouseWorldPos) {
    for (int layer = 6; layer >= 0; layer--) {
        int count = furnitureObjects.size();

        for (int i = count - 1; i >= 0; i--) {
            Furniture* currentObject = furnitureObjects[i];

            if (currentObject->getLayer() == layer && !currentObject->isPlaced() && currentObject->containsPoint(mouseWorldPos)) {
                return currentObject;
            }
        }
    }

    return nullptr;
}

void Game::randomizeObjects() {
    for (auto& currentObject : furnitureObjects) {
        currentObject->setPos(getRandomSpawnPos(currentObject));
        currentObject->setPlaced(false);
        currentObject->setLayer(5);
    }
}

void Game::setupPreviewImage() {
    delete previewImage;
    previewImage = nullptr;

    sf::Texture& previewTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::img_reference_room);
    previewImage = new GameObject(0.f, 0.f, WIN_WIDTH, WIN_HEIGHT);
    previewImage->setTexture(&previewTexture);
}

void Game::setupPreviewButton() {
    delete previewButton;
    previewButton = nullptr;

    previewButton = new GameObject(18.f, 18.f, 120.f, 120.f);
    previewButton->setTexture(&Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_map));

    previewOverlay.setPosition({ 0.f, 0.f });
    previewOverlay.setSize({ WIN_WIDTH, WIN_HEIGHT });
    previewOverlay.setFillColor(sf::Color(0, 0, 0, 220));
}

bool Game::areAllObjectsPlaced() const {
    for (auto& currentObject : furnitureObjects) {
        if (!currentObject->isPlaced()) {
            return false;
        }
    }

    return !furnitureObjects.empty();
}
