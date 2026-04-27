#pragma once
#include <vector>

#include "Furniture.h"
#include "Textures.h"

class LoadLevel {
public:
    std::vector<Furniture*> furniture;

    LoadLevel();
    ~LoadLevel();

    bool loadLevel();
    void assignTextures();
};
