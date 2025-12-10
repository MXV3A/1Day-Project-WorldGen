#pragma once

#include <SFML/Graphics.hpp>

#define TILE_SIZE 16
#define CHUNK_SIZE 32
#define TEX_GRASS 0
#define TEX_FOREST 16
#define TEX_WATER 48
#define TEX_SAND 32
#define TEX_ROCK 64
#define TEX_STRUCT 80

class TileMap : public sf::Drawable, public sf::Transformable{
public:
    bool load(const sf::Texture &tileset, const int* tiles, int width, int height);
    virtual void draw(sf::RenderTarget &target, sf::RenderStates states) const;
    int getVariant(const int* tiles, int x, int y, int width);
    int getVarOffset(bool top, bool right, bool bottom, bool left);
    const sf::Texture *tileset;
    sf::VertexArray tiledata;
};