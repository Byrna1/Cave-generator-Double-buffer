#pragma once
#include <SFML/Graphics.hpp>
#include "DoubleBuffer.h"
#include "TextureManager.h"

class Cave
{
public:
	int nx, ny;
	DoubleBuffer caveBuffer;
	Cave(int nx, int ny);
	void generateCave();
	int countNeighbours(int i, int j, int neighbourhoodSize);
	void draw(sf::RenderWindow& window, int pixelsPerCell);
};
