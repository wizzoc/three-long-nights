#ifndef PLAYER5837191
#define PLAYER5837191

#include "Tile.h"
#include "Color.h"
#include <string>

class Animal;

class Player {
	int x;
	int y;
	int health;
	int hunger;
	int thirst;
	Color color;
	int mealsEaten;
	int drinksTaken;
	int stepsTaken;
	static const int MAX_HUNGER{ 10 };
	static const int MAX_THIRST{ 10 };
	static const int MAX_HEALTH{ 10 };
	char symbol;

public:
	int getX() const;
	int getY() const;
	char getSymbol() const;
	Color getColor() const;
	int getHealth() const;
	int getHunger() const;
	int getThirst() const;
	int getMealsEaten() const;
	int getDrinksTaken() const;
	int getStepsTaken() const;
	void setPos(int newX, int newY);
	void interactEntity(Animal& animal, std::string& messageLog);
	void interactTile(Tile& tile, int tick, std::string& messageLog);
	void takeDamage(int damage);
	void eat(int hungerValue);
	void drink();
	void getHungry();
	void getThirsty();
	void heal(int amount);
	Player(int startingX, int startingY, int startingHunger, int startingThirst);
};

#endif