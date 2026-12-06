#pragma once
#include <vector>
#include "Prize.h"
#include "Enums.h"
//TRASH, // valueless
//MUNDANE,
//COMMON,
//RARE,
//UNIQUE // one-of-a-kind

class Inventory // Is both the prize pool and the player inventory depending on the quantity of the prize.
{
public:
	int luck = 0; // Increases on bad pulls and decreases on good ones

	Inventory(std::string name, int money)
		: _name(name), _money(money) {
		_trash = new std::vector<Prize*>;
		_mundane = new std::vector<Prize*>;
		_common = new std::vector<Prize*>;
		_rare = new std::vector<Prize*>;
		_unique = new std::vector<Prize*>;

	}

	std::vector<Prize*>* GetInventory(Quality quality) const;
	// Returns one of the vectors based on the quality

	// prints one vector of prizes, can include or disclude the ones the player owns
	void PrintPool(std::vector<Prize*> pool, bool includeUnownedPrizes) const; 
	// prints all the vectors of prizes, can include or disclude the ones the player owns
	void PrintPrizes(bool includeUnownedPrizes) const; 
	// generates default prizes at the start of the game
	void DefaultPrizes();
	
	bool ChargeMoney(const int price) {
		bool charge = false;
		if (_money >= 10) {
			_money -= price;
			charge = true;
		}
		
		return charge;
	}
	// returns true if the player has enough money to use the machine, if so it charges them, otherwise returns false
	
	Prize* FindPrize(std::string name, Quality quality);
	// returns a random prize of a given quality
	Prize* RandomPrize(Quality quality);
	
	// Player Menus:
	// Cheat Menu, guides the user through creating a new Prize. Then adds that prize to the correct vector.
	void CreatePrize();
	// Cheat Menu, prints the prize list and lets the user pick one and how many of that one they want added to their inventory.
	void GiftPrize();

	//Getters
	std::string GetName() const;
	int GetMoney() const;

	//Setters
	void SetName(std::string& name);
	void SetMoney(int money);
private:
	std::string _name;
	int _money;

	std::vector<Prize*>* _trash;
	std::vector<Prize*>* _mundane;
	std::vector<Prize*>* _common;
	std::vector<Prize*>* _rare;
	std::vector<Prize*>* _unique;
};

