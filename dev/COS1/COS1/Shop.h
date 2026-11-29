#pragma once
#include <vector>
#include "Prize.h"
class Shop
{
public:
	int Sell(Prize& prize) {
		int money = prize.QualityValue();
		prize.TakePrize(1);
		return money;
	}
private:
	std::vector<Prize*> _shop;
};

