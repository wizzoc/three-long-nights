#include "Tile.h"
#include "Color.h"

Tile::Tile(TileType type) :
	discovered(false), hasResource(true), lastTickThatHadResource(0), tileType(type)
{ 
	if (type == Tile::Water)
	{
		symbol = '~';
		color = Color::Blue;
	}
	else if (type == Tile::Bush)
	{
		symbol = 'x';
		color = Color::DarkGreen;
	}
	else
	{
		symbol = '.';
		color = Color::Green;
	}
}

char Tile::getSymbol() const
{
	return symbol;
}

Color Tile::getColor() const
{
	return color;
}

bool Tile::isDiscovered() const
{
	return discovered;
}

void Tile::discover()
{
	discovered = true;
}

Tile::TileType Tile::getTileType() const
{
	return tileType;
}

bool Tile::getHasResource(int tick)
{
	if (tick >= lastTickThatHadResource + REPLENISH_TICKS)
		respawnResource();

	return hasResource;
}

void Tile::takeResource(int tick)
{
	hasResource = false;
	lastTickThatHadResource = tick;
}

void Tile::respawnResource()
{
	hasResource = true;
}