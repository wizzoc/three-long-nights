#include <iostream>
#include <cstdlib>
#include <limits>
#include "GameHelpers.h"
#include "Animals.h"

bool isActionValid(const std::vector<char>& actions, char input)
{
	bool found{ false };

	for (char action : actions)
	{
		if (input == action)
		{
			found = true;
			break;
		}
	}

	return found;
}

// char input validation
char getValidatedPlayerAction(const std::string& prompt, const std::vector<char>& actions)
{
	char input{};

	while (true)
	{
		std::cout << prompt;
		std::cin >> input;

		if (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input.\n";
			continue;
		}

		bool found{ isActionValid(actions, input) };

		if (!found)
		{
			std::cout << "Invalid character. Please choose from the ones selected.\n";
			continue;
		}

		return input;
	}
}

// translation between x, y coords and grid index
int cellIndex(int xCoord, int yCoord)
{
	return yCoord * WIDTH + xCoord;
}

// main world generation
std::vector<Tile> createWorld()
{
	std::vector<Tile> world{};

	for (int i{ 0 }; i < WIDTH * HEIGHT; i++)
	{
		int rng = rand() % 100 + 1;

		if (rng <= 5)
			world.push_back(Tile{ Tile::Water });
		else if (rng <= 90)
			world.push_back(Tile{ Tile::Grass });
		else
			world.push_back(Tile{ Tile::Bush });
	}

	return world;
}

bool isDay(int tick)
{
	return ((tick - 1) % 100 < 50);
}

// check if tile even exists
bool isInBounds(int x, int y)
{
	return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

// check if the grid tile it's trying to reach is accessible (not water)
bool canEnter(int x, int y, const std::vector<Tile>& world)
{
	return isInBounds(x, y)
		&& world[cellIndex(x, y)].getTileType() != Tile::Water;
}

// logic moved from main
// takes input and applies properly
void applyOffsets(char input, int& x, int& y)
{
	if (input == 'W' || input == 'w')
		y -= 1;
	else if (input == 'A' || input == 'a')
		x -= 1;
	else if (input == 'S' || input == 's')
		y += 1;
	else if (input == 'D' || input == 'd')
		x += 1;
}

std::vector<int> getValidStartingCoordinates(const std::vector<Tile>& world, const Player& player)
{
	int randomX{ rand() % WIDTH };
	int randomY{ rand() % HEIGHT };

	int distance{ abs(randomX - player.getX()) + abs(randomY - player.getY()) };
	while (!canEnter(randomX, randomY, world) || distance <= 3)
	{
		randomX = rand() % WIDTH;
		randomY = rand() % HEIGHT;
		distance = abs(randomX - player.getX()) + abs(randomY - player.getY());
	}

	return std::vector<int>{randomX, randomY};
}

// manhattan distance for non-diagonal distance calculations
int manhattanDistance(int x1, int y1, int x2, int y2)
{
	return abs(x1 - x2) + abs(y1 - y2);
}

bool otherAnimalInTile(const Animal& animalCalling, int xCandidate, int yCandidate, const std::vector<Animal*>& animals)
{
	for (Animal* animal : animals)
	{
		if (animal == &animalCalling)
			continue;

		if (animal->isAlive() && animal->getX() == xCandidate && animal->getY() == yCandidate)
		{
			return true;
		}
	}

	return false;
}

void spawnWolves(const std::vector<Animal*>& animals, std::vector<Wolf*>& wolves, const std::vector<Tile>& world)
{
	// 1 = north, 2 = west, 3 = south and 4 = east
	int randomSpawnRegion{ rand() % 4 + 1 };
	int upperLimit{};
	int randSpawnX{ 0 };
	int randSpawnY{ 0 };

	if (randomSpawnRegion == 1 || randomSpawnRegion == 3)
		upperLimit = WIDTH;
	else if (randomSpawnRegion == 2 || randomSpawnRegion == 4)
		upperLimit = HEIGHT;

	// generate random spawn coordinate (either x or y)
	if (randomSpawnRegion == 1)
	{
		randSpawnX = rand() % upperLimit;
	}
	else if (randomSpawnRegion == 2)
	{
		randSpawnY = rand() % upperLimit;
	}
	else if (randomSpawnRegion == 3)
	{
		randSpawnX = rand() % upperLimit;
		randSpawnY = HEIGHT - 1;
	}
	else if (randomSpawnRegion == 4)
	{
		randSpawnY = rand() % upperLimit;
		randSpawnX = WIDTH - 1;
	}

	for (Wolf* wolf : wolves)
	{
		if (wolf->getHP() <= 0)
			continue;

		wolf->setSpawnRegion(randomSpawnRegion);
		wolf->setAlive(true);

		if (randomSpawnRegion == 1 || randomSpawnRegion == 3)
		{
			while (!wolf->move(randSpawnX, randSpawnY, world, animals))
			{
				randSpawnX++;

				if (randSpawnX >= WIDTH)
					randSpawnX = 0;
			}
		}
		else if (randomSpawnRegion == 2 || randomSpawnRegion == 4)
		{
			while (!wolf->move(randSpawnX, randSpawnY, world, animals))
			{
				randSpawnY++;

				if (randSpawnY >= HEIGHT)
					randSpawnY = 0;
			}
		}

		if (randomSpawnRegion == 1)
		{
			wolf->setDestination(randSpawnX, HEIGHT - 1);
			wolf->setInitialPath(randSpawnX, 1);
		}
		else if (randomSpawnRegion == 2)
		{
			wolf->setDestination(WIDTH - 1, randSpawnY);
			wolf->setInitialPath(0, randSpawnY);
		}
		else if (randomSpawnRegion == 3)
		{
			wolf->setDestination(randSpawnX, 0);
			wolf->setInitialPath(randSpawnX, HEIGHT - 1);
		}
		else if (randomSpawnRegion == 4)
		{
			wolf->setDestination(0, randSpawnY);
			wolf->setInitialPath(WIDTH - 1, randSpawnY);
		}
	}
}

int countTilesDiscovered(const std::vector<Tile>& world)
{
	int count{ 0 };
	for (const Tile& tile : world)
	{
		if (tile.isDiscovered())
			count++;
	}

	return count;
}