#include "Textures.h"

Textures* Textures::TextureManager = nullptr;

Textures::Textures() {
    loadAllTexture();
}

Textures* Textures::getTexturesManager() {
    if (TextureManager == nullptr) {
        TextureManager = new Textures();
    }
    return TextureManager;
}

void Textures::loadTexture(texturesIndices _index, const char* fileName) {
    sf::Texture texture;
    bool loaded = texture.loadFromFile(fileName);
   
    int index = int(_index);
    int textureCount = tabTextures.size();

    if (index >= textureCount) {
        tabTextures.resize(index + 1);
    }

    tabTextures[index] = texture;
}

void Textures::loadFurnitureTexture(const char* name, const char* fileName) {
    sf::Texture* texture = new sf::Texture();
    bool loaded = texture->loadFromFile(fileName);

    furnitureNames.push_back(name);
    furnitureTextures.push_back(texture);
}

void Textures::loadFont(fontsIndices _index, const char* fileName) {
    sf::Font font(fileName);

    int index = int(_index);
    int fontCount = tabFonts.size();

    if (index >= fontCount) {
        tabFonts.resize(index + 1);
    }

    tabFonts[index] = font;
}

sf::Texture& Textures::getTexture(texturesIndices index) {
    return tabTextures[int(index)];
}

sf::Texture* Textures::getFurnitureTexture(const std::string& name) {
    int count = furnitureNames.size();

    for (int i = 0; i < count; i++) {
        if (furnitureNames[i] == name) {
            return furnitureTextures[i];
        }
    }

    return nullptr;
}

sf::Font& Textures::getFont(fontsIndices index) {
    return tabFonts[int(index)];
}

void Textures::loadAllTexture() {
    loadTexture(Textures::texturesIndices::bg_menu, "assets/bg_menu.png");
    loadTexture(Textures::texturesIndices::bg_game, "assets/bg_game.png");

    loadTexture(Textures::texturesIndices::title, "assets/title.png");
    loadTexture(Textures::texturesIndices::btn_start, "assets/btn_start.png");
    loadTexture(Textures::texturesIndices::btn_resume, "assets/btn_resume.png");
    loadTexture(Textures::texturesIndices::btn_quit, "assets/btn_quit.png");
    loadTexture(Textures::texturesIndices::btn_restart, "assets/btn_restart.png");
    loadTexture(Textures::texturesIndices::img_win, "assets/win.png");
    loadTexture(Textures::texturesIndices::img_reference_room, "assets/map_bg.png");
    loadTexture(Textures::texturesIndices::btn_map, "assets/btn_map.png");
    loadTexture(Textures::texturesIndices::btn_map_cooldown, "assets/btn_map_cooldown.png");

    loadFurnitureTexture("BEAR", "assets/bear.png");
    loadFurnitureTexture("BED", "assets/bed.png");
    loadFurnitureTexture("BOOK", "assets/book.png");
    loadFurnitureTexture("BOOKS", "assets/books.png");
    loadFurnitureTexture("BORD", "assets/bord.png");
    loadFurnitureTexture("BREAD", "assets/bread.png");
    loadFurnitureTexture("BRUSH_1", "assets/brush_1.png");
    loadFurnitureTexture("BRUSH_2", "assets/brush_2.png");
    loadFurnitureTexture("CLOTHES", "assets/clothes.png");
    loadFurnitureTexture("CLOTHE_1", "assets/clothe_1.png");
    loadFurnitureTexture("CLOTHE_2", "assets/clothe_2.png");
    loadFurnitureTexture("CLOTHE_3", "assets/clothe_3.png");
    loadFurnitureTexture("COUCH", "assets/couch.png");
    loadFurnitureTexture("COUSH", "assets/coush.png");
    loadFurnitureTexture("CREAM", "assets/cream.png");
    loadFurnitureTexture("DRESSER", "assets/dresser.png");
    loadFurnitureTexture("DRINK", "assets/drink.png");
    loadFurnitureTexture("IMG_1", "assets/img_1.png");
    loadFurnitureTexture("IMG_2", "assets/img_2.png");
    loadFurnitureTexture("IMG_3", "assets/img_3.png");
    loadFurnitureTexture("KEYS", "assets/keys.png");
    loadFurnitureTexture("LIGHT", "assets/light.png");
    loadFurnitureTexture("PHOTO", "assets/photo.png");
    loadFurnitureTexture("PLANT_1", "assets/plant_1.png");
    loadFurnitureTexture("PLANT_2", "assets/plant_2.png");
    loadFurnitureTexture("PLANT_3", "assets/plant_3.png");
    loadFurnitureTexture("PLANT_4", "assets/plant_4.png");
    loadFurnitureTexture("PLANT_5", "assets/plant_5.png");
    loadFurnitureTexture("PLAY_1", "assets/play_1.png");
    loadFurnitureTexture("PLAY_2", "assets/play_2.png");
    loadFurnitureTexture("RUG_1", "assets/rug_1.png");
    loadFurnitureTexture("RUG_2", "assets/rug_2.png");
    loadFurnitureTexture("SHELF", "assets/shelf.png");
    loadFurnitureTexture("SIT", "assets/sit.png");
    loadFurnitureTexture("STAR_1", "assets/star_1.png");
    loadFurnitureTexture("STAR_2", "assets/star_2.png");
    loadFurnitureTexture("STAR_3", "assets/star_3.png");
    loadFurnitureTexture("STAR_4", "assets/star_4.png");
    loadFurnitureTexture("STOOL_1", "assets/stool_1.png");
    loadFurnitureTexture("STOOL_2", "assets/stool_2.png");
    loadFurnitureTexture("SUITCASE", "assets/suitcase.png");
    loadFurnitureTexture("TABLE", "assets/table.png");
    loadFurnitureTexture("TIME", "assets/time.png");
    loadFurnitureTexture("VAC", "assets/vac.png");
}
