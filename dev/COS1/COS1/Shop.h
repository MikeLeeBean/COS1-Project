#pragma once
#include <vector>
#include "Player.h"
#include "Prize.h"
#include "Screen.h"

class Shop
{
public:
	int Sell(Prize* prize, int quantity); // returns an integer value and removes an item from

	void SellMenu(Player& player);
private:
	std::vector<Prize*> _shop;
};

