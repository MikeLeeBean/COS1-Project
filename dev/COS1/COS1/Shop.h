#pragma once
#include <vector>
#include "Player.h"
#include "Prize.h"
class Shop
{
public:
	int Sell(Prize* prize, int quantity) { // returns an integer value and removes an item from
		if (prize->GetQuantity() >= quantity && prize->GetQuantity() > 0) { // checks if there is enough of the given item to sell
			int money = (prize->QualityValue()) * quantity;
			prize->TakePrize(quantity);
			return money;
		}
	}

	void SellMenu(Player& player) {
		bool sell = true;
		while (sell) {
			system("cls");
			//// FIRST: Pick a quality
			std::string prompt = "I'll buy literally anything no holds barred. It's a real problem.";
			std::cout << "Money: " << player.GetMoney() << std::endl;
			std::vector<std::string> choices{
				"CANCEL",
				"Trash",
				"Mundane",
				"Common",
				"Rare",
				"Unique"
			};
			int number = Helper::NumberedChoices(prompt, choices);

			Quality quality = TRASH;
			switch (number) {
			case 1:
				sell = false;
				break;
			case 2:
				quality = TRASH;
				break;
			case 3:
				quality = MUNDANE;
				break;
			case 4:
				quality = COMMON;
				break;
			case 5:
				quality = RARE;
				break;
			case 6:
				quality = UNIQUE;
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

			//// SECOND: Pick Prizes to Sell
			if (hasQuantity){
				prompt = "Hwat would you like to sell?";

				number = Helper::NumberedChoices(prompt, choices);

				switch (number) {
				// User: CANCEL
				case 1:
					sell = false;
					break;
				// User: Sell All
				case 2:
					for (Prize* prize : *inventory) { // loops through the inventory and sells all the prizes
						int quantity = prize->GetQuantity();
						
						int sale = Sell(prize, quantity); // gets the appropriate amount of money for the transaction
						player.SetMoney(player.GetMoney() + sale); // adds the sale money to the player's current money
					}
					break;
				// User: Individual Prize
				default: 
					Prize* prize = player.FindPrize(choices[number - 1], quality);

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

