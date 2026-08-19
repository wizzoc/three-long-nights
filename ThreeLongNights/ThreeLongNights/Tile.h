#ifndef TILES0192949101
#define TILES0192949101

#include "Color.h"

class Tile
{
	Color color;
	int lastTickThatHadResource;
public:
	enum TileType
	{
		Grass, Bush, Water
	};
private:
	TileType tileType;
	bool discovered;
	bool hasResource;
	char symbol;
	static constexpr int REPLENISH_TICKS{ 50 };
	void respawnResource();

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