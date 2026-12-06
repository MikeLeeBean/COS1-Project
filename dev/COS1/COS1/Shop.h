#pragma once
#include <vector>
#include "Prize.h"
#include "Inventory.h"
class Shop
{
public:
	int Sell(Prize& prize) {
		int money = prize.QualityValue();
		prize.TakePrize(1);
		return money;
	}

	void SellMenu(Inventory& player) {
		
	}
private:
	std::vector<Prize*> _shop;
};

