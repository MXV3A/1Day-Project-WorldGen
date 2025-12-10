#include <SFML/Graphics.hpp>
#include "FastNoiseLite.h"
#include <vector>
#include <iostream>
#include "TileMap.h"

#define WORLD_HEIGHT 256
#define WORLD_WIDTH 256
#define VIEW_SPEED_PER_SECOND 64

sf::Image arrayToImage(int* tilemap){
    sf::Image image({WORLD_WIDTH, WORLD_HEIGHT}, sf::Color::White);
    for(int y=0; y<WORLD_HEIGHT; y++){
        for(int x = 0; x < WORLD_WIDTH; x++){
            sf::Color pixelColor;
            if(tilemap[x+y*WORLD_WIDTH] >= TEX_ROCK) pixelColor = sf::Color(150,150,150);
            else if(tilemap[x+y*WORLD_WIDTH] >= TEX_WATER) pixelColor = sf::Color(50,50,200);
            else if(tilemap[x+y*WORLD_WIDTH] >= TEX_SAND) pixelColor = sf::Color(200,200,0);
            else if(tilemap[x+y*WORLD_WIDTH] >= TEX_FOREST) pixelColor = sf::Color(0,100,0);
            else if(tilemap[x+y*WORLD_WIDTH] >= TEX_GRASS) pixelColor = sf::Color(80,200,80);
            image.setPixel({x,y}, pixelColor);
        }
    }
    return image;
}

void generateWorldAsArray(int* tilemap){
    FastNoiseLite biomeNoise;
    biomeNoise.SetNoiseType(FastNoiseLite::NoiseType::NoiseType_Perlin);
    biomeNoise.SetSeed(995615039);
    biomeNoise.SetFrequency(0.004); // smaller -> larger grid

    FastNoiseLite biomeFeat1Noise;
    biomeFeat1Noise.SetNoiseType(FastNoiseLite::NoiseType::NoiseType_Perlin);
    biomeFeat1Noise.SetSeed(831731269);
    biomeFeat1Noise.SetFrequency(0.15);

    FastNoiseLite biomeFeat2Noise;
    biomeFeat2Noise.SetNoiseType(FastNoiseLite::NoiseType::NoiseType_Perlin);
    biomeFeat2Noise.SetSeed(831731269);
    biomeFeat2Noise.SetFrequency(0.1);

    FastNoiseLite riverNoise;
    riverNoise.SetNoiseType(FastNoiseLite::NoiseType::NoiseType_Perlin);
    riverNoise.SetSeed(391950901);
    riverNoise.SetFrequency(0.02);

    FastNoiseLite detailNoise;
    detailNoise.SetNoiseType(FastNoiseLite::NoiseType::NoiseType_OpenSimplex2);
    detailNoise.SetSeed(600173719);
    detailNoise.SetFrequency(0.5);

    for(int y = 0; y < WORLD_HEIGHT; y++){
        for(int x = 0; x < WORLD_WIDTH; x++){
            float biome = biomeNoise.GetNoise((float)x,(float)y);
            biome = (biome + 1.0) * 0.5;

            //Woods and Lakes
            if(biome < 0.6){
                float biomeFeat = (biomeFeat1Noise.GetNoise((float)x,(float)y) + biomeFeat2Noise.GetNoise((float)x,(float)y)) / 2.0;
                biomeFeat = (biomeFeat + 1.0) * 0.5;
                if(biomeFeat < 0.3) tilemap[x + y*WORLD_WIDTH] = TEX_WATER;
                else if(biomeFeat < 0.4) tilemap[x + y*WORLD_WIDTH] = TEX_SAND;
                else if(biomeFeat < 0.5) tilemap[x + y*WORLD_WIDTH] = TEX_GRASS;
                else if(biomeFeat < 0.7) tilemap[x + y*WORLD_WIDTH] = TEX_FOREST;
                else tilemap[x + y*WORLD_WIDTH] = TEX_ROCK;

                float river = riverNoise.GetNoise((float)x,(float)y);
                river = abs(river);
                if(river < 0.05) tilemap[x + y*WORLD_WIDTH] = TEX_WATER;
                else if(river < 0.1) tilemap[x + y*WORLD_WIDTH] = TEX_SAND;
            }
            //Sea and Islands
            else if(biome > 0.6){
                float biomeFeat = biomeFeat1Noise.GetNoise((float)x,(float)y);
                biomeFeat = (biomeFeat + 1.0) * 0.5;
                if(biomeFeat < 0.7) tilemap[x + y*WORLD_WIDTH] = TEX_WATER;
                else if(biomeFeat < 0.8) tilemap[x + y*WORLD_WIDTH] = TEX_SAND;
                else if(biomeFeat < 0.9) tilemap[x + y*WORLD_WIDTH] = TEX_GRASS;
                else if(biomeFeat < 0.99) tilemap[x + y*WORLD_WIDTH] = TEX_FOREST;
                else tilemap[x + y*WORLD_WIDTH] = TEX_ROCK;
            }
            //Smooth transition
            if(biome >= 0.595 && biome <= 0.605) if(tilemap[x + y*WORLD_WIDTH] != TEX_WATER) tilemap[x + y*WORLD_WIDTH] = TEX_SAND;
            
            //Forest/Grass variations
            float detail = detailNoise.GetNoise((float)x,(float)y);
            detail = ((detail + 1.0) * 0.5) * 5.0;
            if(tilemap[x + y*WORLD_WIDTH] == TEX_FOREST || tilemap[x + y*WORLD_WIDTH] == TEX_GRASS){
                if(detail <= 4.0) tilemap[x + y*WORLD_WIDTH] += (int)detail;
                else{
                    if(detail < 4.02) tilemap[x + y*WORLD_WIDTH] = TEX_STRUCT;
                    else if(detail < 4.04) tilemap[x + y*WORLD_WIDTH] = TEX_STRUCT+1;
                    else if(detail < 4.06) tilemap[x + y*WORLD_WIDTH] = TEX_STRUCT+2;
                }
            }
        }   
    }
}

int main(){
    std::cout << "Starting Generation" << std::endl;

    //Generate
    sf::Texture tileset;
    tileset.loadFromFile("Tilemap.png");
    TileMap map;
    int tilemap[WORLD_WIDTH * WORLD_HEIGHT];
    generateWorldAsArray(tilemap);
    map.load(tileset, tilemap, WORLD_WIDTH, WORLD_HEIGHT);

    //Minimap
    sf::Image minimap = arrayToImage(tilemap);
    sf::Texture minimaptex;
    minimaptex.loadFromImage(minimap);
    sf::Sprite minimapsprite(minimaptex);
    sf::CircleShape minimappos;
    minimappos.setRadius(3);
    minimappos.setFillColor(sf::Color::Red);
    minimappos.setOrigin({3,3});

    //Render
    std::cout << "Finished Generation, Starting Render" << std::endl;
    auto window = sf::RenderWindow(sf::VideoMode({1920u, 1080u}), "World Generation");
    window.setFramerateLimit(60);
    sf::Image ico;
    ico.loadFromFile("worldgen.png");
    window.setIcon(ico);

    float zoomLevel = 1.0;
    sf::View view(sf::FloatRect({WORLD_WIDTH*TILE_SIZE/2,WORLD_HEIGHT*TILE_SIZE/2},{WORLD_WIDTH, WORLD_HEIGHT}));
    sf::Clock clock;
    window.setKeyRepeatEnabled(true);
    float windowAspect = window.getSize().x / float(window.getSize().y);
    float worldAspect = WORLD_WIDTH / float(WORLD_HEIGHT);

    if (windowAspect > worldAspect) {
        // Window is wider -> adjust view width
        float newWidth = WORLD_HEIGHT * windowAspect;
        view.setSize({newWidth, WORLD_HEIGHT});
    } else {
        // Window is taller -> adjust view height
        float newHeight = WORLD_WIDTH / windowAspect;
        view.setSize({WORLD_WIDTH, newHeight});
    }

    bool upPressed = false;
    bool downPressed = false;
    bool leftPressed = false;
    bool rightPressed = false;

    while (window.isOpen()){
        float dt = clock.restart().asSeconds();
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()){
                window.close();
            }

            if (event->is<sf::Event::MouseWheelScrolled>()) {
                const sf::Event::MouseWheelScrolled *scrollEvent = event->getIf<sf::Event::MouseWheelScrolled>();
                if (scrollEvent->delta > 0) {
                    zoomLevel *= 0.9f;
                    view.zoom(0.9f);
                } else {
                    zoomLevel *= 1.1f;
                    view.zoom(1.1f);
                }
            }

            if(event->is<sf::Event::KeyPressed>()){
                const sf::Event::KeyPressed *keyEvent = event->getIf<sf::Event::KeyPressed>();
                if(keyEvent->code == sf::Keyboard::Key::Up) upPressed = true;
                if(keyEvent->code == sf::Keyboard::Key::Down) downPressed = true;
                if(keyEvent->code == sf::Keyboard::Key::Left) leftPressed = true;
                if(keyEvent->code == sf::Keyboard::Key::Right) rightPressed = true;
            }
            if(event->is<sf::Event::KeyReleased>()){
                const sf::Event::KeyReleased *keyEvent = event->getIf<sf::Event::KeyReleased>();
                if(keyEvent->code == sf::Keyboard::Key::Up) upPressed = false;
                if(keyEvent->code == sf::Keyboard::Key::Down) downPressed = false;
                if(keyEvent->code == sf::Keyboard::Key::Left) leftPressed = false;
                if(keyEvent->code == sf::Keyboard::Key::Right) rightPressed = false;
            }
        }
         // Move camera with arrow keys
        const float moveSpeed = 1.0 * zoomLevel;
        if (leftPressed) view.move({-moveSpeed * dt * VIEW_SPEED_PER_SECOND, 0});
        if (rightPressed) view.move({moveSpeed * dt * VIEW_SPEED_PER_SECOND, 0});
        if (upPressed) view.move({0, -moveSpeed * dt * VIEW_SPEED_PER_SECOND});
        if (downPressed) view.move({0, moveSpeed * dt * VIEW_SPEED_PER_SECOND});

        sf::Vector2f pos = view.getCenter();
        minimapsprite.setScale({zoomLevel*0.15, zoomLevel*0.15});
        minimapsprite.setPosition({view.getCenter().x - view.getSize().x/2 ,view.getCenter().y-view.getSize().y/2});
        minimappos.setScale({zoomLevel*0.4, zoomLevel*0.4});
        minimappos.setPosition({view.getCenter().x - (view.getSize().x/2) + ((view.getCenter().x/TILE_SIZE)*zoomLevel*0.15) ,view.getCenter().y-view.getSize().y/2 + ((view.getCenter().y/TILE_SIZE)*zoomLevel*0.15)});

        window.setView(view);
        window.clear(sf::Color::White);
        window.draw(map);
        window.draw(minimapsprite);
        window.draw(minimappos);
        window.display();
    }
}
