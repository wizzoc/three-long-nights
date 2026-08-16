#ifndef TILES0192949101
#define TILES0192949101

#include "Color.h"

class Tile
{
	char symbol;
	Color color;
	bool discovered;
	bool hasResource;
	int lastTickThatHadResource;
	static constexpr int REPLENISH_TICKS{ 50 };
	void respawnResource();
public:
	enum TileType
	{
		Grass, Bush, Water
	};
private:
	TileType tileType;

public:
	char getSymbol() const;
	Color getColor() const;
	bool isDiscovered() const;
	void discover();
	TileType getTileType() const;
	bool getHasResource(int tick);
	void takeResource(int tick);
	Tile(TileType type);
};

#endif