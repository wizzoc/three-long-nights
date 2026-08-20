#ifndef ANIMALS08475718
#define ANIMALS08475718
#include "Color.h"
#include "Tile.h"
#include <string>
#include <vector>

class Player;
 
class Animal
{
public:
	enum class Approach { Away, Toward };
protected:
	Color color;
	int x;
	int y;
	int HP;
	int foodValue;
	int runAwayTiles{ 0 };
	char symbol;
	bool alive{ true };
	bool beingAttacked{ false };

public:
	char getSymbol() const;
	Color getColor() const;
	int getX() const;
	int getY() const;
	bool isAlive() const;
	int getFoodValue() const;
	int getHP() const;
	void setAlive(bool b);
	void assignRunAwayTiles();
	virtual void takeTurn(std::vector<Tile>& world, Player& player, bool isDay, int tick, const std::vector<Animal*>& animals, std::string& messageLog) = 0;
	bool move(int x, int y, const std::vector<Tile>& world, const std::vector<Animal*>& animals);
	void takeBestMove(int targetX, int targetY, const std::vector<Tile>& world, const std::vector<Animal*>& animals, Approach approach);
	void takeDamage();
	Animal(int startingX, int startingY, char ascii, Color color, int startingHP, int foodValue);
};


class Bear : public Animal
{
	int homeX;
	int homeY;
	int aggroTiles{ 0 };
	int tilesToForage{ 0 };
	bool wasDay{ true };
	static constexpr int TERRITORY_RADIUS{ 2 };
public:
	void takeTurn(std::vector<Tile>& world, Player& player, bool isDay, int tick, const std::vector<Animal*>& animals, std::string& messageLog) override;
	void chase(const std::vector<Tile>& world, Player& player, const std::vector<Animal*>& animals);
	void wanderTerritory(const std::vector<Tile>& world, Player& player, const std::vector<Animal*>& animals);
	void forage(std::vector<Tile>& world, Player& player, int tick, const std::vector<Animal*>& animals);
	bool isInTerritory(int newX, int newY) const;
	std::vector<int> getNearestResourceTile(std::vector<Tile>& world, int tick) const;
	Bear(int startingX, int startingY);
};

class Chicken : public Animal
{
public:
	void takeTurn(std::vector<Tile>& world, Player& player, bool isDay, int tick, const std::vector<Animal*>& animals, std::string& messageLog) override;
	Chicken(int startingX, int startingY);
};

class Boar : public Animal
{
	const Bear& bear;
	int aggroTiles{ 0 };

public:
	void takeTurn(std::vector<Tile>& world, Player& player, bool isDay, int tick, const std::vector<Animal*>& animals, std::string& messageLog) override;
	void chase(const std::vector<Tile>& world, Player& player, const std::vector<Animal*>& animals);
	void roam(const std::vector<Tile>& world, const std::vector<Animal*>& animals);
	Boar(int startingX, int startingY, Bear& bear);
};

class Wolf : public Animal
{
	static int aggroTiles;
	static bool playerSpotted;
	int spawnRegion;
	int pathX;
	int pathY;
	int destinationX;
	int destinationY;

public:
	int getSpawnRegion() const;
	void setSpawnRegion(int region);
	void setDestination(int x, int y);
	void setInitialPath(int x, int y);
	void takeTurn(std::vector<Tile>& world, Player& player, bool isDay, int tick, const std::vector<Animal*>& animals, std::string& messageLog) override;
	void chase(std::vector<Tile>& world, Player& player, const std::vector<Animal*>& animals);
	void walk(const std::vector<Tile>& world, const std::vector<Animal*>& animals);

	Wolf(int startingX, int startingY);
};

#endif