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
	std::cout << "Mundane: \n";
	PrintPool(_mundane, includeUnownedPrizes);
	std::cout << "Common: \n";
	PrintPool(_common, includeUnownedPrizes);
	std::cout << "Rare: \n";
	PrintPool(_rare, includeUnownedPrizes);
	std::cout << "Unique: \n";
	PrintPool(_unique, includeUnownedPrizes);	
	system("pause");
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
