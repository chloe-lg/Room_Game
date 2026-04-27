#include "Menu.h"
#include "Textures.h"

#include "GameEngine.h"
#include "Game.h"

Menu* Menu::instance[3] = { nullptr, nullptr, nullptr };

Menu::Menu() {

}

Menu::~Menu() {
    delete Title;
    delete btnStart;
    delete btnQuit;
    delete btnResume;
    delete btnRestart;
    delete imgWin;
}

Menu::Menu(MenuType type) : menuType(type) {
    sf::Texture& bgTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::bg_menu);
    bgMenu.setTexture(&bgTexture);
    bgMenu.setSize({ WIN_WIDTH, WIN_HEIGHT });
    bgMenu.setPosition({ 0.f, 0.f });

    switch (menuType) {

    case MenuType::MainMenu:
    {
        sf::Texture& titleTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::title);
        Title = new GameObject(WIN_WIDTH / 2.f - 360.f, 90.f, 700.f, 400.f);
        Title->setTexture(&titleTexture);

        sf::Texture& startTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_start);
        btnStart = new GameObject(WIN_WIDTH / 2.f - 160.f, 530.f, 320.f, 110.f);
        btnStart->setTexture(&startTexture);

        sf::Texture& quitTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_quit);
        btnQuit = new GameObject(WIN_WIDTH / 2.f - 160.f, 670.f, 320.f, 110.f);
        btnQuit->setTexture(&quitTexture);
        break;
    }

    case MenuType::PauseMenu:
    {
        sf::Texture& resumeTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_resume);
		btnResume = new GameObject(WIN_WIDTH / 2.f - 160.f, 380.f, 320.f, 110.f);
		btnResume->setTexture(&resumeTexture);

        sf::Texture& quitTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_quit);
		btnQuit = new GameObject(WIN_WIDTH / 2.f - 160.f, 520.f, 320.f, 110.f);
		btnQuit->setTexture(&quitTexture);
        break;
    }

    case MenuType::WinMenu:
    {
        sf::Texture& winTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::img_win);
        imgWin = new GameObject(WIN_WIDTH / 2.f - 360.f, 90.f, 700.f, 380.f);
        imgWin->setTexture(&winTexture);

        sf::Texture& restartTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_restart);
        btnRestart = new GameObject(WIN_WIDTH / 2.f - 160.f, 530.f, 320.f, 110.f);
        btnRestart->setTexture(&restartTexture);

        sf::Texture& quitTexture = Textures::getTexturesManager()->getTexture(Textures::texturesIndices::btn_quit);
        btnQuit = new GameObject(WIN_WIDTH / 2.f - 160.f, 670.f, 320.f, 110.f);
        btnQuit->setTexture(&quitTexture);
        break;
    }
    }
}

GameState* Menu::getInstance(MenuType type) {
   if (instance[type] == nullptr) {
        instance[type] = new Menu(type);
    }
   return instance[type];
}


bool Menu::isClicked(GameObject* button) {
	Input* input = Input::getInstance();
    sf::Vector2i mousePos = input->getMousePos();
    sf::Vector2f mouseFloatPos(mousePos);
    return input->isMousePressed(sf::Mouse::Button::Left) && button->containsPoint(mouseFloatPos);
}

void Menu::manageState() {
    if (menuType == MenuType::MainMenu) {
        if (isClicked(btnStart)) {
            nextState();
            GameEngine::activeStates.push_back(Game::getInstance());
        }
        else if (isClicked(btnQuit)) {
            GameEngine::window->close();
        }
    }
    else if (menuType == MenuType::PauseMenu) {
        if (isClicked(btnResume)) { 
            resume();
        }
        else if (isClicked(btnQuit)) {
            GameEngine::window->close();
        }
    }
    else if (menuType == MenuType::WinMenu) {
        if (isClicked(btnRestart)) {
			Game::resetInstance();
			nextState();
            GameEngine::activeStates.push_back(Game::getInstance());
        }
        else if (isClicked(btnQuit)) {
            GameEngine::window->close();
        }
	}
    
}

void Menu::update(float& dt) {

}

void Menu::render() {
    GameEngine::window->setView(GameEngine::window->getDefaultView());
    GameEngine::window->draw(bgMenu);

    if (menuType == MenuType::PauseMenu) {
        btnResume->render();
		btnQuit->render();
    }
    else if (menuType == MenuType::WinMenu) {
        imgWin->render();
        btnRestart->render();
		btnQuit->render();
	}
    else if (menuType == MenuType::MainMenu) {
        Title->render();
        btnStart->render();
        btnQuit->render();
    }

}
