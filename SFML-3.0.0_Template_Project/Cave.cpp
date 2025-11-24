#pragma once
#include "Cave.h"
#include <random>

Cave::Cave(int nx, int ny) : nx(nx), ny(ny)
{
    caveBuffer = DoubleBuffer(nx, ny);
	generateCave();
}

void Cave::generateCave()
{
    // random number generator
    std::mt19937 rng = std::mt19937(std::random_device()());
    std::uniform_real_distribution<float> dist(0, 1);
    float p = 0.5f;
    int M = 1;
    int n = 5;
    int T = 5;
    for (int i = 0; i < nx; i++)
    {
        for (int j = 0; j < ny; j++)
        {
            //ternary operator to set val as either 1 or 0 based on whether the random number is less than p
            int val = dist(rng) < p ? 1 : 0;

            //set the current cell in the buffer to val
            caveBuffer.set(i, j, val);
        }
    }
    caveBuffer.flip();

    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < nx; i++)
            for (int j = 0; j < ny; j++)
                if (countNeighbours(i, j, M) >= T)
                    caveBuffer.set(i, j, 1);
        caveBuffer.flip();
    }

    // load all the textures
    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 0 * 32, 4 * 32 }, { 32, 32 }), "1101");
    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 0 * 32, 5 * 32 }, { 32, 32 }), "1001");
    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 0 * 32, 6 * 32 }, { 32, 32 }), "1011");

    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 1 * 32, 4 * 32 }, { 32, 32 }), "1100");
    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 1 * 32, 5 * 32 }, { 32, 32 }), "0000");
    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 1 * 32, 6 * 32 }, { 32, 32 }), "0011");

    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 2 * 32, 4 * 32 }, { 32, 32 }), "1110");
    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 2 * 32, 5 * 32 }, { 32, 32 }), "0110");
    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 2 * 32, 6 * 32 }, { 32, 32 }), "0111");

    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 3 * 32, 5 * 32 }, { 32, 32 }), "0010");
    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 3 * 32, 6 * 32 }, { 32, 32 }), "0100");

    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 4 * 32, 5 * 32 }, { 32, 32 }), "0001");
    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 4 * 32, 6 * 32 }, { 32, 32 }), "1000");

    TextureManager::instance().addTexture("assets/grass.png", sf::IntRect({ 6 * 32, 2 * 32 }, { 32, 32 }), "1111");
}

int Cave::countNeighbours(int i, int j, int neighbourhoodSize)
{
    int neighbourOneCount = 0;
    for (int k = i - neighbourhoodSize; k <= i + neighbourhoodSize; k++)
    {
        for (int l = j - neighbourhoodSize; l <= j + neighbourhoodSize; l++)
        {
            if (k >= 0 && k < nx && l >= 0 && l < ny && caveBuffer.get(k, l) == 1) neighbourOneCount++;
        }
    }
    return neighbourOneCount;
}

void Cave::draw(sf::RenderWindow& window, int pixelsPerCell)
{
    for (int i = 0; i < nx; i++)
    {
        for (int j = 0; j < ny; j++)
        {
            string textureName;
            int value = caveBuffer.get(i, j);
            /*if (value == 1)
            {*/
                textureName = "0000";
                if (i + 1 < nx && j + 1 < ny && caveBuffer.get(i + 1, j + 1) == 1)
                    textureName[2] = '1';
                if (caveBuffer.get(i, j) == 1)
                    textureName[0] = '1';
                if (j + 1 < ny && caveBuffer.get(i, j + 1) == 1)
                    textureName[3] = '1';
                if (i + 1 < nx && caveBuffer.get(i + 1, j) == 1)
                    textureName[1] = '1';



                /*if (i + 1 < nx && j + 1 < ny && caveBuffer.get(i, j + 1) == 0 && caveBuffer.get(i + 1, j) == 0)
                    textureName[2] = '1';
                if (i - 1 >= 0 && j - 1 >= 0 && caveBuffer.get(i, j - 1) == 0 && caveBuffer.get(i - 1, j) == 0)
                    textureName[0] = '1';
                if (i - 1 >= 0 && j + 1 < ny && caveBuffer.get(i, j + 1) == 0 && caveBuffer.get(i - 1, j) == 0)
                    textureName[3] = '1';
                if (i + 1 < nx && j - 1 >= 0 && caveBuffer.get(i, j - 1) == 0 && caveBuffer.get(i + 1, j) == 0)
                    textureName[1] = '1';*/
            /*}
            else
            {
                textureName = "1111";
                if (i + 1 < nx && j + 1 < ny && caveBuffer.get(i, j + 1) == 1 && caveBuffer.get(i + 1, j) == 1)
                    textureName[2] = '0';
                if (i - 1 >= 0 && j - 1 >= 0 && caveBuffer.get(i, j - 1) == 1 && caveBuffer.get(i - 1, j) == 1)
                    textureName[0] = '0';
                if (i - 1 >= 0 && j + 1 < ny && caveBuffer.get(i, j + 1) == 1 && caveBuffer.get(i - 1, j) == 1)
                    textureName[3] = '0';
                if (i + 1 < nx && j - 1 >= 0 && caveBuffer.get(i, j - 1) == 1 && caveBuffer.get(i + 1, j) == 1)
                    textureName[1] = '0';
            }*/

            sf::Sprite spr(TextureManager::instance().getSprite(textureName));
            spr.setScale(sf::Vector2f((float)pixelsPerCell / 32, (float)pixelsPerCell / 32));
            spr.setPosition(sf::Vector2f(i * pixelsPerCell, j * pixelsPerCell));
            window.draw(spr);
        }
    }
}