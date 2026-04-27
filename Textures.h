#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Textures {
public:
    enum class texturesIndices {
        bg_menu,
        bg_game,
        title,
        btn_start,
        btn_resume,
        btn_quit,
        btn_restart,
        img_win,
        img_reference_room,
        btn_map,
        btn_map_cooldown,
    };

    enum class fontsIndices {
    };

private:
    Textures();

public:
    ~Textures() = default;

    sf::Texture& getTexture(texturesIndices index);
    sf::Texture* getFurnitureTexture(const std::string& name);
    sf::Font& getFont(fontsIndices index);

    void loadAllTexture();

    void loadTexture(texturesIndices _index, const char* filename);
    void loadFurnitureTexture(const char* name, const char* filename);
    void loadFont(fontsIndices _index, const char* filename);

    static Textures* getTexturesManager();

private:
    static Textures* TextureManager;

    std::vector<std::string> furnitureNames;
    std::vector<sf::Texture*> furnitureTextures;
    std::vector<sf::Texture> tabTextures;
    std::vector<sf::Font> tabFonts;
};
