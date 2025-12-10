#include "TileMap.h"

bool TileMap::load(const sf::Texture &tileset, const int* tiles, int width, int height){
    this->tileset = &tileset;
    this->tiledata.setPrimitiveType(sf::PrimitiveType::Triangles);
    this->tiledata.resize(width * height * 6);

    for(int y=0; y<height; y++){
        for(int x=0; x<width; x++){
            int tile = tiles[x + y*width];
            int size = tileset.getSize().x;
            int tu = tile % (tileset.getSize().x / TILE_SIZE);
            int tv = tile / (tileset.getSize().x / TILE_SIZE);
            tu += getVariant(tiles, x, y, width);

            sf::Vertex* quad = &this->tiledata[(x + y * width) * 6];
            quad[0].position = sf::Vector2f(x * TILE_SIZE, y * TILE_SIZE);
            quad[1].position = sf::Vector2f(x * TILE_SIZE, (y+1) * TILE_SIZE);
            quad[2].position = sf::Vector2f((x+1) * TILE_SIZE, (y+1) * TILE_SIZE);

            quad[3].position = sf::Vector2f(x * TILE_SIZE, y * TILE_SIZE);
            quad[4].position = sf::Vector2f((x+1) * TILE_SIZE, (y+1) * TILE_SIZE);
            quad[5].position = sf::Vector2f((x+1) * TILE_SIZE, y * TILE_SIZE);

            quad[0].texCoords = sf::Vector2f(tu * TILE_SIZE, tv * TILE_SIZE);
            quad[1].texCoords = sf::Vector2f(tu * TILE_SIZE, (tv+1) * TILE_SIZE);
            quad[2].texCoords = sf::Vector2f((tu+1) * TILE_SIZE, (tv+1) * TILE_SIZE);

            quad[3].texCoords = sf::Vector2f(tu * TILE_SIZE, tv * TILE_SIZE);
            quad[4].texCoords = sf::Vector2f((tu+1) * TILE_SIZE, (tv+1) * TILE_SIZE);
            quad[5].texCoords = sf::Vector2f((tu+1) * TILE_SIZE, tv * TILE_SIZE);
        }
    }
    return true;
}

int TileMap::getVariant(const int* tiles, int x, int y, int width){
    int variant = 0;
    if(tiles[x + y * width] == TEX_SAND){
        variant = getVarOffset(
            tiles[x + (y-1)*width] >= TEX_GRASS && tiles[x + (y-1)*width] < TEX_FOREST+16,
            tiles[x+1 + y*width] >= TEX_GRASS && tiles[x+1 + y*width] < TEX_FOREST+16,
            tiles[x + (y+1)*width] >= TEX_GRASS && tiles[x + (y+1)*width] < TEX_FOREST+16,
            tiles[x-1 + y*width] >= TEX_GRASS && tiles[x-1 + y*width] < TEX_FOREST+16);
    }
    else if(tiles[x + y * width] == TEX_WATER){
        variant = getVarOffset(
            tiles[x + (y-1)*width] == TEX_SAND,
            tiles[x+1 + y*width] == TEX_SAND,
            tiles[x + (y+1)*width] == TEX_SAND,
            tiles[x-1 + y*width] == TEX_SAND);
    }
    return variant;
}

int TileMap::getVarOffset(bool top, bool right, bool bottom, bool left){
    char var = 0 | top << 0 | right << 1 | bottom << 2 | left << 3;
    return var;
}

void TileMap::draw(sf::RenderTarget &target, sf::RenderStates states) const{
    states.transform *= getTransform();
    states.texture = this->tileset;
    target.draw(this->tiledata, states);
}