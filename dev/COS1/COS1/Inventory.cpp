#include "Inventory.h"
//TRASH, // valueless
//MUNDANE,
//COMMON,
//RARE,
//UNIQUE // one-of-a-kind

void Inventory::PrintPool(std::vector<Prize*> pool, bool includeUnownedPrizes) const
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

void Inventory::PrintPrizes(bool includeUnownedPrizes) const
{
	system("cls");
	std::cout << "Trash: \n";
	PrintPool(_trash, includeUnownedPrizes);
	std::cout << "\nMundane: \n";
	PrintPool(_mundane, includeUnownedPrizes);
	std::cout << "\nCommon: \n";
	PrintPool(_common, includeUnownedPrizes);
	std::cout << "\nRare: \n";
	PrintPool(_rare, includeUnownedPrizes);
	std::cout << "\nUnique: \n";
	PrintPool(_unique, includeUnownedPrizes);	
	std::cout << std::endl;
	system("pause");
}

void Inventory::DefaultPrizes()
{
	// Certainly a better way of doing this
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
		_trash.push_back(new Prize(name, TRASH));
	}
	for (std::string name : mundaneNames) {
		_mundane.push_back(new Prize(name, MUNDANE));
	}
	for (std::string name : commonNames) {
		_common.push_back(new Prize(name, COMMON));
	}
	for (std::string name : rareNames) {
		_rare.push_back(new Prize(name, RARE));
	}
	for (std::string name : uniqueNames) {
		_unique.push_back(new Prize(name, UNIQUE));
	}
}

Prize* Inventory::FindPrize(std::string name, Quality quality)
{
	Prize* prize = nullptr;
	switch (quality) {
	case TRASH:
		for (Prize* ptr : _trash) {
			if (ptr->GetName() == name)
				prize = ptr;
		}
		break;
	case MUNDANE:
		for (Prize* ptr : _mundane) {
			if (ptr->GetName() == name)
				prize = ptr;
		}
		break;
	case COMMON:
		for (Prize* ptr : _common) {
			if (ptr->GetName() == name)
				prize = ptr;
		}
		break;
	case RARE:
		for (Prize* ptr : _rare) {
			if (ptr->GetName() == name)
				prize = ptr;
		}
		break;
	case UNIQUE:
		for (Prize* ptr : _unique) {
			if (ptr->GetName() == name)
				prize = ptr;
		}
		break;
	};

	return prize;
}

Prize* Inventory::RandomPrize(Quality quality)
{
	Prize* prize = nullptr;
	int index = 0;
	switch (quality) {
	case TRASH:
		index = rand() % (_trash.size() - 1);
		prize = _trash[index];
		break;
	case MUNDANE:
		index = rand() % (_mundane.size() - 1);
		prize = _mundane[index];
		break;
	case COMMON:
		index = rand() % (_common.size() - 1);
		prize = _common[index];
		break;
	case RARE:
		index = rand() % (_rare.size() - 1);
		prize = _rare[index];
		break;
	case UNIQUE:
		index = rand() % (_unique.size() - 1);
		prize = _unique[index];
		break;
	};
	return prize;
}

void Inventory::CreatePrize()
{
	system("cls");

	std::string prizeName;

	std::cout << "What will the new prize be called? : ";
	std::cin >> prizeName;

	std::cout << "What quality is the prize?\n 1. Trash\n 2. Mundane\n 3. Common\n 4. Rare\n 5. Unique\n";
	// user input
	char chIn = Helper::UserInput();
	int numIn = Helper::CharToChoice(chIn);

	switch (numIn) {
	case 1: // Trash
		_trash.push_back(new Prize(prizeName, TRASH));
		break;
	case 2: // Mundane
		_mundane.push_back(new Prize(prizeName, MUNDANE));
		break;
	case 3: // Common
		_common.push_back(new Prize(prizeName, COMMON));
		break;
	case 4: // Rare
		_rare.push_back(new Prize(prizeName, RARE));
		break;
	case 5: // Unique
		_unique.push_back(new Prize(prizeName, UNIQUE));
		break;
	default: // cancel
		std::cout << "Prize creation failed. Choose from the menu next time!\n";
		system("pause");
		break;
	};
}

std::string Inventory::GetName() const
{
	return _name;
}

int Inventory::GetMoney() const
{
	return _money;
}

void Inventory::SetName(std::string& name)
{
	_name = name;
}

void Inventory::SetMoney(int money)
{
	_money = money;
}
