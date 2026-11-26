#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include "Tile.h"
#include "Player.h"
#include "Animals.h"
#include "GameHelpers.h"
#include "Color.h"
#define NOMINMAX
#include <Windows.h>

void narrate(const std::string& message, int seconds)
{
	std::cout << message << '\n' << std::flush;
	std::this_thread::sleep_for(std::chrono::seconds(seconds));
}

// play the intro cutscene to the game before starting main's other logic
void playIntro()
{
	narrate("You're on a flight over the American wilderness.", 3);
	narrate("The blades of the helicopter whir around you as you lean out of the door to view the world beneath you.", 3);
	narrate("Beautiful rivers, batches of trees, and even a bear or two can be seen living their lives among the forest floor.", 5);

	narrate("", 1);
	narrate("Suddenly, a loud clang is heard from above you, blood and feathers splattering all over your face. A bird flew into the blades!", 3);
	narrate("The helicopter loses control as the blades spin randomly, out of its usual rhythm to keep you hovering. You begin spinning down!", 3);
	narrate("The helicopter flings you out before it hits the ground, and a thick treeline breaks your fall from being fatal.", 3);
	narrate("After a few harsh branch-bounces, your body slams against the forest floor. You're knocked unconscious.", 5);

	narrate("", 1);
	narrate("You awaken, surrounded by a thick, impenetrable treeline.", 3);
	narrate("You can see smoke above the treeline. That must be where your helicopter landed.", 3);
	narrate("You remember that the helicopter had an SOS signal. You hope somebody pressed it on your way down.", 3);
	narrate("Even if they did, rescue is going to be three days away. You're going to have to survive Three Long Nights.", 5);
}

// prints the grid as passed to it with divisions between layers and labels the tick
// also determines which tiles have been discovered
void renderView(std::vector<Tile>& world, int tick, const Player& player, std::vector<Animal*>&animals, std::string& messageLog)
{
	// clear screen
	std::cout << "\033[2J\033[H";

	std::string timeOfDay { isDay(tick) ? "Day" : "Night"};
	int radius{ isDay(tick) ? 3 : 2 };

	std::cout << "Tick " << tick << " - " << timeOfDay << " | HP: " << player.getHealth() << "/10 | Hunger: " << player.getHunger() << "/10 | Thirst : " << player.getThirst() << "/10\n";
	// nested for loop to print rows (which come first, y) and columns (second, x)
	for (int y{ player.getY() - radius}; y <= player.getY() + radius; y++)
	{
		for (int x{ player.getX() - radius}; x <= player.getX() + radius; x++)
		{
			if (isInBounds(x, y))
			{
				Tile& cell{ world[cellIndex(x, y)] };
				cell.discover();

				bool animalFound{ false };
				for (Animal* animal : animals)
				{
					if (x == animal->getX() && y == animal->getY() && animal->isAlive())
					{
						std::cout << colorCode(animal->getColor()) << ' ' << animal->getSymbol() << ' ' << COLOR_RESET;
						animalFound = true;
						break;
					}
				}

				if (!animalFound)
				{
					if (x == player.getX() && y == player.getY())
						std::cout << colorCode(player.getColor()) << ' ' << player.getSymbol() << ' ' << COLOR_RESET;
					else
						std::cout << colorCode(cell.getColor()) << ' ' << cell.getSymbol() << ' ' << COLOR_RESET;
				}
			}
			else
			{
				std::cout << colorCode(Color::DeepForest) <<  " # " << COLOR_RESET;
			}
		}

		std::cout << '\n';
	}

	// paste damage messages, "you can't go there" messages, etc here
	// below screen and above action prompt
	std::cout << messageLog << '\n';
}

int getRandomHungerTickInterval()
{
	return rand() % 10 + 20;
}
int getRandomThirstTickInterval()
{
	return rand() % 7 + 13;
}


// main game loop
int main()
{
	// Turn on ANSI escape code support for this console window
	HANDLE console{ GetStdHandle(STD_OUTPUT_HANDLE) };
	DWORD mode{};

	if (!GetConsoleMode(console, &mode) ||
		!SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
	{
		std::cout << "This console can't display the game.\n"
			"Try running it in Windows Terminal. Press Enter to exit.";
		std::cin.get();
		return 1;
	}

	playIntro();

	srand(static_cast<unsigned>(time(nullptr)));

	std::string messageLog{};

	int startingHunger{ rand() % 2 == 0 ? 7 : 8 };
	int startingThirst{ rand() % 2 == 0 ? 7 : 8 };
	Player player{ 2, 3, startingHunger, startingThirst };

	
	int tick{ 1 };
	std::vector<char> validActionChars{ 'w', 'a', 's', 'd', 'x'};
	std::vector <Tile> world {createWorld()};

	int hungerTick{ getRandomHungerTickInterval()};
	int thirstTick{ getRandomThirstTickInterval()};

	std::vector<int> bearStartingCoords{ getValidStartingCoordinates(world, player) };
	Bear bear{ bearStartingCoords[0], bearStartingCoords[1]};

	std::vector<int> chickenStartingCoords{ getValidStartingCoordinates(world, player) };
	Chicken chicken{ chickenStartingCoords[0], chickenStartingCoords[1] };

	std::vector<int> boarStartingCoords{ getValidStartingCoordinates(world, player) };
	Boar boar(boarStartingCoords[0], boarStartingCoords[1], bear);

	Wolf wolf1(0, 0);
	Wolf wolf2(0, 1);
	Wolf wolf3(0, 2);

	std::vector<Animal*> animals{&bear, &chicken, &boar, &wolf1, &wolf2, &wolf3};
	std::vector<Wolf*> wolves{ &wolf1, &wolf2, &wolf3 };

	// game ends after 300 ticks (3 days)
	while (tick <= 300 && player.getHealth() > 0)
	{
		bool dayCycleChanged{ isDay(tick - 1) != isDay(tick) };
		if (dayCycleChanged)
		{
			if (isDay(tick))
			{
				messageLog += "The sun rises over the horizon and darkness flees from the land.\n";
			}
			else
			{
				messageLog += "The sun disappears beyond the treeline, shrouding the forest in night.\n";
			}
		}

		if ((tick - 1) % 50 == 0 && tick != 1 && (tick - 1) % 100 != 0)
		{
			bool wolfStillOnMap{ false };

			for (Wolf* wolf : wolves)
			{
				if (wolf->isAlive())
				{
					wolfStillOnMap = true;
					break;
				}
			}

			if (!wolfStillOnMap)
				spawnWolves(animals, wolves, world);
		}

		int newX{ player.getX()};
		int newY{ player.getY()};
		renderView(world, tick, player, animals, messageLog);
		messageLog = "";

		char playerInput{ getValidatedPlayerAction("Type w/a/s/d for movement, or x to open the interact options.", validActionChars)};
		bool playerTriedToMove{ playerInput != 'x' && playerInput != 'X'};

		if (playerTriedToMove)
		{
			applyOffsets(playerInput, newX, newY);

			if (canEnter(newX, newY, world))
			{
				player.setPos(newX, newY);
			}
			else
			{
				messageLog += "You can't go that way.\n";
			}
		}
		else
		{
			playerInput = getValidatedPlayerAction("Type w/a/s/d respectively to interact with the tile or entity in that direction, or type 'x' to interact with the tile you're in.\nInteracting with a tile with an entity on it will always prioritize the entity.\n", validActionChars);

			applyOffsets(playerInput, newX, newY);

			if (isInBounds(newX, newY))
			{
				bool animalFound{ false };
				for (Animal* animal : animals)
				{
					if (animal->getX() == newX && animal->getY() == newY && animal->isAlive())
					{
						player.interactEntity(*animal, messageLog);
						animalFound = true;
						break;
					}
				}

				if (!animalFound)
					player.interactTile(world[cellIndex(newX, newY)], tick, messageLog);
			}
			else
			{
				messageLog += "There is no valid tile to interact with!\n";
			}
		}

		for (Animal* animal : animals)
		{
			if (animal->isAlive())
				animal->takeTurn(world, player, isDay(tick), tick, animals, messageLog);
		}

		if (tick >= hungerTick)
		{
			player.getHungry();
			hungerTick = tick + getRandomHungerTickInterval();
		}

		if (tick >= thirstTick)
		{
			player.getThirsty();
			thirstTick = tick + getRandomThirstTickInterval();
		}

		if (player.getHunger() == 0 || player.getThirst() == 0)
		{
			if (player.getHunger() == 0)
			{
				messageLog += "You're starving... \n";
			}

			if (player.getThirst() == 0)
			{
				messageLog += "You're dying of dehydration... \n";
			}
			player.takeDamage(1);
		}

		tick++;
	}

	if (player.getHealth() > 0)
	{
		std::cout << "You have survived three long nights.\n";
	}
	else
	{
		if (player.getX() == bear.getX() && player.getY() == bear.getY() && bear.isAlive())
		{
			std::cout << "You were mauled to death.\n";
		}
		else if (player.getHunger() == 0 && player.getThirst() == 0)
		{
			std::cout << "You died of both starvation and dehydration. Malnourished to the highest degree.\n";
		}
		else if (player.getHunger() == 0)
		{
			std::cout << "You died of starvation.\n";
		}
		else if (player.getThirst() == 0)
		{
			std::cout << "You died of dehydration.\n";
		}
		else
		{
			std::cout << "The wilderness claimed you.\n";
		}
	}

	std::cout << '\n';

	// begin stat celebration
	int tilesDiscovered{ countTilesDiscovered(world) };

	std::cout << "Meals eaten: " << player.getMealsEaten() << '\n';
	std::cout << "Drinks taken: " << player.getDrinksTaken() << '\n';
	std::cout << "Steps taken: " << player.getStepsTaken() << '\n';
	std::cout << "Original tiles discovered: " << tilesDiscovered << "/" << WIDTH * HEIGHT << '\n';

	std::this_thread::sleep_for(std::chrono::seconds(3));

	std::cin.get();
	return 0;
}