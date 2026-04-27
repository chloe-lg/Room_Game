#pragma once
#include "GameObject.h"
#include "GameState.h"
#include "Globals.h"


class GameEngine;

class Game;

enum MenuType {
	MainMenu,
	PauseMenu,
	WinMenu
};

class Menu : public GameState {

private:
    Menu();
    Menu(MenuType type);

	MenuType menuType;

    static Menu* instance[3];
    GameObject* Title = nullptr;
    GameObject* btnStart = nullptr;   
    GameObject* btnQuit = nullptr;
	GameObject* btnResume = nullptr;
	GameObject* btnRestart = nullptr;
	GameObject* imgWin = nullptr;
    sf::RectangleShape bgMenu;
    
public:
    virtual ~Menu() override;

    static GameState* getInstance(MenuType type);

	bool isClicked(GameObject* button);

    virtual void manageState() override;
    virtual void update(float& dt) override;
    virtual void render() override;
};
