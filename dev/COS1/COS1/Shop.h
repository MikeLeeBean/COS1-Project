#pragma once
#include <vector>
#include "Prize.h"
#include "Inventory.h"
class Shop
{
public:
	int Sell(Prize* prize, int quantity) { // returns an integer value and removes an item from
		int money = (prize->QualityValue()) * quantity;
		prize->TakePrize(quantity);
		return money;
	}

	void SellMenu(Inventory& player) {
		bool sell = true;
		while (sell) {
			system("cls");
			std::cout << "I'll buy literally anything no holds barred. It's a real problem.\n";
			std::cout << "Money: " << player.GetMoney() << std::endl;
			Quality quality = TRASH;
			std::vector<std::string> choices{
				"Trash",
				"Mundane",
				"Common",
				"Rare",
				"Unique",
				"CANCEL"
			};
			int numIn = Helper::NumberedChoices(choices);
			switch (numIn) {
			case 1:
				quality = TRASH;
				break;
			case 2:
				quality = MUNDANE;
				break;
			case 3:
				quality = COMMON;
				break;
			case 4:
				quality = RARE;
				break;
			case 5:
				quality = UNIQUE;
				break;
			default:
				system("cls");
				std::cout << "Alright, hwell nevermind then\n";
				system("pause");
				sell = false;
				break;
			};

			system("cls");
			std::vector<Prize*>* inventory = player.GetInventory(quality); // Gets the correct inventory based on the quality
			bool hasQuantity = false; // Makes sure that the inventory actually has prizes in it

			choices.clear();
			choices.push_back("CANCEL");
			choices.push_back("Sell All");
			for (Prize* ptr : *inventory) { // adds the names to the choices vector
				if (ptr->GetQuantity() > 0) {
					hasQuantity = true;
					choices.push_back(ptr->GetName());
				}
			}
			if (hasQuantity){
				std::cout << "Hwat would you like to sell?\n";
				numIn = Helper::NumberedChoices(choices);

				switch (numIn) {
				case 1: // Cancel
					sell = false;
					break;
				case 2: // Sell All
					for (Prize* prize : *inventory) { // loops through the inventory and sells all the prizes
						int quantity = prize->GetQuantity();
						
						int sale = Sell(prize, quantity); // gets the appropriate amount of money for the transaction
						player.SetMoney(player.GetMoney() + sale); // adds the sale money to the player's current money
					}
					break;
				default: // Individual Prize
					int index = numIn - 2; // adjusts the user input to correctly index the inventory
					Prize* prize= (*inventory)[index];

					std::cout << "How many? (Available " << prize->GetQuantity() << " )\n";
					int quantity = 0;
					std::cin >> quantity;

					int sale = Sell(prize, quantity); // gets the appropriate amount of money for the transaction
					player.SetMoney(player.GetMoney() + sale); // adds the sale money to the player's current money
					break;
				};
			}
			else {
				std::cout << "You have no prizes of that type.\n";
				system("pause");
			}
		}
	}
private:
	std::vector<Prize*> _shop;
};

