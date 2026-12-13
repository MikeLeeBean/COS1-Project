#pragma once
#include <vector>
#include "Prize.h"
#include "Enums.h"
//TRASH, // valueless
//MUNDANE,
//COMMON,
//RARE,
//UNIQUE // one-of-a-kind

class Player // Is both the prize pool and the player inventory depending on the quantity of the prize.
{
public:
	int luck = 0; // Increases on bad pulls and decreases on good ones

	Player(std::string name, int money)
		: _name(name), _money(money) {
	}

	void DelVector(std::vector<Prize*>& vector);

	~Player();

	// Returns one of the vectors based on the quality
	std::vector<Prize*>* GetInventory(Quality quality) const;

	// prints one vector of prizes, can include or disclude the ones the player owns
	void PrintPool(std::vector<Prize*> &pool, bool includeUnownedPrizes) const; 
	// prints all the vectors of prizes, can include or disclude the ones the player owns
	void PrintPrizes(bool includeUnownedPrizes) const; 
	// generates default prizes at the start of the game
	void DefaultPrizes();
	// returns true if the player has enough money to use the machine, if so it charges them, otherwise returns false
	bool ChargeMoney(const int price);
	// charges the player when they use the machine
	Prize* FindPrize(std::string name, Quality quality);
	// returns a random prize of a given quality
	Prize* RandomPrize(Quality quality);

	// Pushes back a prize to the vector of the given quality
	void CreatePrize(Prize*& prize, Quality quality);
	// increments the prize by the given quantity
	void GivePrize(Prize*& prize, Quality quality);

	//Getters
	std::string GetName() const;
	int GetMoney() const;

	//Setters
	void SetName(std::string& name);
	void SetMoney(int money);
private:
	std::string _name;
	int _money;

	std::vector<Prize*> _vectors[5];

	std::vector<Prize*>* _trash = &_vectors[0];
	std::vector<Prize*>* _mundane = &_vectors[1];
	std::vector<Prize*>* _common = &_vectors[2];
	std::vector<Prize*>* _rare = &_vectors[3];
	std::vector<Prize*>* _unique = &_vectors[4];
};

