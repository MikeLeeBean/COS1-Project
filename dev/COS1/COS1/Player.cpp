#include "Player.h"
//TRASH, // valueless
//MUNDANE,
//COMMON,
//RARE,
//UNIQUE // one-of-a-kind

void Player::DelVector(std::vector<Prize*>& vector) // Calls delete on each prize pointer in the vector
{
	for (Prize*& prize : vector) {
		delete prize;
		prize = nullptr;
	}
}

Player::~Player()
{
	// deletes the contents of each vector
	for (int i = 0; i < 5; i++) {
		DelVector(_vectors[i]);
	}
}

std::vector<Prize*>* Player::GetInventory(Quality quality) const
{
	std::vector<Prize*>* vector = nullptr;
	switch (quality) {
	case 0: // Trash
		vector = _trash;
		break;
	case 1: // Mundane
		vector = _mundane;
		break;
	case 2: // Common
		vector = _common;
		break;
	case 3: // Rare
		vector = _rare;
		break;
	case 4: // Unique
		vector = _unique;
		break;
	};
	return vector;
}

void Player::PrintPool(std::vector<Prize*> &pool, bool includeUnownedPrizes) const // prints one singular prize pool
{
	if (includeUnownedPrizes && pool.size() != 0) { // Prints all of the prizes regardless of player ownership
		for (Prize* prize : pool)
		{
			std::cout << prize->GetName() << " | Owned: " << prize->GetQuantity() << std::endl;
		}
	}
	else if (pool.size() != 0) { // Only prints if it is owned by the player
		for (Prize* prize : pool)
		{
			if (prize->GetQuantity() != 0) // Owned by player check
			std::cout << prize->GetName() << " | Owned: " << prize->GetQuantity() << std::endl;
		}
	}
	else {
		std::cout << "This prize pool is empty.\n";
	}
}

void Player::PrintPrizes(bool includeUnownedPrizes) const
{
	system("cls");
	std::cout << "Trash: \n";
	PrintPool(*_trash, includeUnownedPrizes);
	std::cout << "\nMundane: \n";
	PrintPool(*_mundane, includeUnownedPrizes);
	std::cout << "\nCommon: \n";
	PrintPool(*_common, includeUnownedPrizes);
	std::cout << "\nRare: \n";
	PrintPool(*_rare, includeUnownedPrizes);
	std::cout << "\nUnique: \n";
	PrintPool(*_unique, includeUnownedPrizes);	
	std::cout << std::endl;
	system("pause");
}

void Player::DefaultPrizes()
{
	std::vector<std::string> trashNames{
		"Bit of String", "Slobbery Dog Toy", "Coffee-Stained Tabloid", "Pint of Old Milk", "Owl Pellet" };
	std::vector<std::string> mundaneNames{
		"Random TV Remote", "Half-Spent Candle", "Tin of Budget Coffee", "Bootleg Action Figure", "Butter Knife" };
	std::vector<std::string> commonNames{
		"Jar of Small-Batch Honey", "2008 Sports Game", "Pocket Multi-Tool", "Duck Whistle", "Frog Statue"};
	std::vector<std::string> rareNames{
		"Grandma's Wedding Ring", "Potion that makes you green", "Vintage Handheld Game", "Cool Sword", "Manga Box Set"};
	std::vector<std::string> uniqueNames{
		"Bigfoot Butler", "Chalice of Youth", "Deed to a Castle", "An Extra Life", "World Peace"};

	// Adds each Prize to the correct vector
	for (std::string name : trashNames) {
		_trash->push_back(new Prize(name, TRASH));
	}
	for (std::string name : mundaneNames) {
		_mundane->push_back(new Prize(name, MUNDANE));
	}
	for (std::string name : commonNames) {
		_common->push_back(new Prize(name, COMMON));
	}
	for (std::string name : rareNames) {
		_rare->push_back(new Prize(name, RARE));
	}
	for (std::string name : uniqueNames) {
		_unique->push_back(new Prize(name, UNIQUE));
	}
}

bool Player::ChargeMoney(const int price)
{
	bool charge = false;
	if (_money >= 10) {
		_money -= price;
		charge = true;
	}

	return charge;
}

Prize* Player::FindPrize(std::string name, Quality quality)
{
	Prize* prize = nullptr;
	std::vector<Prize*>* inventory = GetInventory(quality); // gets an inventory pointer based on quality
	for (Prize* ptr : *inventory) {
		if (ptr != nullptr && ptr->GetName() == name) {
			prize = ptr;
		}
	}
	return prize;
}

Prize* Player::RandomPrize(Quality quality)
{
	std::vector<Prize*>* inventory = GetInventory(quality); // gets an inventory pointer based on quality
	int index = rand() % (inventory->size()); // gives a random index based on the size of the inventory
	Prize* prize = (*inventory)[index];

	return prize;
}

void Player::CreatePrize(Prize*& prize, Quality quality)
{
	if (prize != nullptr) {
		GetInventory(quality)->push_back(prize);
	}
}

std::string Player::GetName() const
{
	return _name;
}

int Player::GetMoney() const
{
	return _money;
}

void Player::SetName(std::string name)
{
	_name.resize(name.size());
	for (int i = 0; i < name.size(); i++) {
		_name[i] = name[i];
	}
}

void Player::SetMoney(int money)
{
	_money = money;
}
