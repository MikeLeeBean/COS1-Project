#pragma once

#include "Prize.h"
#include <vector>
//TRASH, // valueless
//MUNDANE,
//COMMON,
//RARE,
//UNIQUE // one-of-a-kind

class Inventory // Is both the prize pool and the player inventory depending on the quantity of the prize.
{
public:
	Inventory(std::string name, int money) 
		: _name(name), _money(money) {}

	// prints one vector of prizes, can include or disclude the ones the player owns
	void PrintPool(std::vector<Prize*> pool, bool includeUnownedPrizes) const; 
	// prints all the vectors of prizes, can include or disclude the ones the player owns
	void PrintPrizes(bool includeUnownedPrizes) const; 
	// Guides the user through creating a new Prize. Then adds that prize to the correct vector
	void CreatePrize();

	//Getters
	std::string GetName() const;
	int GetMoney() const;

	//Setters
	void SetName(std::string& name);
	void SetMoney(int money);
private:
	std::string _name;
	int _money;

	std::vector<Prize*> _trash;
	std::vector<Prize*> _mundane;
	std::vector<Prize*> _common;
	std::vector<Prize*> _rare;
	std::vector<Prize*> _unique;
};

