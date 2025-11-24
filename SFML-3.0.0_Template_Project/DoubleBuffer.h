#pragma once
#include <SFML/Graphics.hpp>



class TwoDimensionalIntBuffer
{
	std::vector<std::vector<int>> buffer;
public:
	TwoDimensionalIntBuffer(int nx, int ny)
	{
		//initialise the buffers with zeros
		for (int i = 0; i < nx; i++)
		{
			std::vector<int> line(ny, 0); // vector constructor fixes length
			buffer.push_back(line);
		}
	}
	int get(int i, int j) { return buffer[i][j]; }
	void set(int i, int j, int value) { buffer[i][j] = value; }
};


class DoubleBuffer
{
	std::vector<TwoDimensionalIntBuffer> buffers;
	int curBuffer = 0;
public:
	DoubleBuffer() {}
	DoubleBuffer(int nx, int ny)
	{
		buffers.push_back(TwoDimensionalIntBuffer(nx, ny));
		buffers.push_back(TwoDimensionalIntBuffer(nx, ny));
	}
	int get(int i, int j) { return buffers[curBuffer].get(i, j); }
	void set(int i, int j, int value) { buffers[curBuffer ^ 1].set(i, j, value); }
	void flip() { curBuffer ^= 1; }
};