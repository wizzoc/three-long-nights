#include "Player.h"
#include "Animals.h"
#include "Color.h"
#include <iostream>

Player::Player(int startingX, int startingY, int startingHunger, int startingThirst) :
	x(startingX), y(startingY), health(10), hunger(startingHunger), thirst(startingThirst), symbol('@'), color(Color::Orange), mealsEaten(0), drinksTaken(0), stepsTaken(0)
{ };

int Player::getX() const
{
	return x;
}

int Player::getY() const
{
	return y;
}

char Player::getSymbol() const
{
	return symbol;
}

Color Player::getColor() const
{
	return color;
}

int Player::getHealth() const
{
	return health;
}

int Player::getHunger() const
{
	return hunger;
}

int Player::getThirst() const
{
	return thirst;
}

int Player::getMealsEaten() const
{
	return mealsEaten;
}

int Player::getDrinksTaken() const
{
	return drinksTaken;
}

int Player::getStepsTaken() const
{
	return stepsTaken;
}

void Player::setPos(int newX, int newY)
{
	x = newX;
	y = newY;
	stepsTaken++;
}

void Player::interactTile(Tile& tile, int tick, std::string& messageLog)
{

	if (tile.getTileType() == Tile::Water)
	{
		if (tile.getHasResource(tick))
		{
			messageLog += "You take a few sips from the water before you.\n";
			drink();
			tile.takeResource(tick);
		}
		else
		{
			messageLog += "There's hardly any water to drink. It'll have to refill.\n";
		}
	}
	else if (tile.getTileType() == Tile::Bush)
	{
		if (tile.getHasResource(tick))
		{
			messageLog += "You take some berries from the bush and eat them.\n";
			eat(1);
			tile.takeResource(tick);
		}
		else
		{
			messageLog += "The bush is bare.\n";
		}
	}
	else
	{
		messageLog += "You feel the grass. The grass almost seems like it's feeling back.\n";
	}
}

void Player::interactEntity(Animal& animal, std::string& messageLog)
{
	animal.takeDamage();
	messageLog += "You attack the animal with your bare fists! ";

	if (!animal.isAlive())
	{
		messageLog += "The animal dies, and you do what you must for sustenance.";
		eat(animal.getFoodValue());
	}

	std::cout << '\n';
}

void Player::takeDamage(int damage)
{
	health -= damage;

	if (health < 0)
		health = 0;
}

void Player::eat(int hungerValue)
{
	hunger += hungerValue;
	mealsEaten++;

	if (hunger > MAX_HUNGER)
		hunger = MAX_HUNGER;
}

void Player::drink()
{
	thirst += 2;
	drinksTaken++;

	if (thirst > MAX_THIRST)
		thirst = MAX_THIRST;
}

void Player::heal(int amount)
{
	health += amount;
	if (health > MAX_HEALTH)
		health = MAX_HEALTH;
}

void Player::getHungry()
{
	hunger -= 1;

	if (hunger < 0)
		hunger = 0;
}

void Player::getThirsty()
{
	thirst -= 1;

	if (thirst < 0)
		thirst = 0;
}