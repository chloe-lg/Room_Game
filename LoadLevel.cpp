#include "LoadLevel.h"

#include <fstream>
#include <sstream>
#include <string>

LoadLevel::LoadLevel() {
}

LoadLevel::~LoadLevel() {
    for (auto& currentObject : furniture) {
        delete currentObject;
        currentObject = nullptr;
    }
    furniture.clear();
}

bool LoadLevel::loadLevel() {
    std::ifstream file("Level.txt");

    std::string line;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string name;
		float x, y, w, h;
        int layer = 0;

        iss >> name >> x >> y >> w >> h >> layer;
        Furniture* currentObject = new Furniture(name, { x, y }, { w, h }, layer);
        furniture.push_back(currentObject);

    }

    return true;
}

void LoadLevel::assignTextures() {
    for (auto& currentObject : furniture) {
        currentObject->setTexture(Textures::getTexturesManager()->getFurnitureTexture(currentObject->getName()));
    }
}
