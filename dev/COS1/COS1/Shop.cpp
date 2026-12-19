#include "Shop.h"

int Shop::Sell(Prize* prize, int quantity)
{ // returns an integer value and removes an item from
	int money = (prize->QualityValue()) * quantity;
	prize->TakePrize(quantity);
	return money;
}

void Shop::SellMenu(Player& player)
{
	bool loop = true;
	while (loop) {
		//// FIRST: Pick a quality
		std::vector<std::string> choices{
			"CANCEL",
			"Trash",
			"Mundane",
			"Common",
			"Rare",
			"Unique"
		};
		Screen sellMain("I'll buy literally anything no holds barred. It's a real problem.", choices);
		sellMain.Update(player, true);
		int userInput = Helper::GetNumber(1 , (int)choices.size());

		Quality quality = TRASH;
		switch (userInput) {
		case 1:
			loop = false;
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
		std::vector<Prize*>* inventory = player.GetInventory(quality); // Gets the correct inventory based on the quality

		//// SECOND: Pick Prizes to Sell

		bool hasQuantity = false; // Makes sure that the inventory actually has prizes in it
		if (inventory->size() > 0) hasQuantity = true;

		if (hasQuantity) {
			choices.clear();
			choices.push_back("CANCEL");
			choices.push_back("Sell All");
			for (Prize* ptr : *inventory) { // adds the names to the choices vector
				if (ptr->GetQuantity() > 0) {
					hasQuantity = true;
					choices.push_back(ptr->GetName());
				}
			}

			while (loop) {	// Second screen loop
				Screen sellSecond("Hwat would you like to sell?", choices);
				sellSecond.Update(player, true);

				userInput = Helper::GetNumber(1, (int)choices.size());
				switch (userInput) {
					// User: CANCEL
				case 1:
					loop = false;
					break;
					// User: Sell All
				case 2:
					for (Prize* prize : *inventory) { // loops through the inventory and sells all the prizes
						int quantity = prize->GetQuantity();

						int sale = Sell(prize, quantity); // gets the appropriate amount of money for the transaction
						player.SetMoney(player.GetMoney() + sale); // adds the sale money to the player's current money
					}

					// resets the choices on the menu after selling
					choices.clear();
					choices.push_back("CANCEL");
					choices.push_back("Sell All");
					for (Prize* ptr : *inventory) { // adds the names to the choices vector
						if (ptr->GetQuantity() > 0) {
							hasQuantity = true;
							choices.push_back(ptr->GetName());
						}
					}
					break;
					// User: Individual Prize
				default:
					Prize* prize = player.FindPrize(choices[userInput - 1], quality);

					int quantity = Helper::GetNumberLoop("How Many?\n", 0, prize->GetQuantity());

					if (quantity > 0 && quantity <= prize->GetQuantity()) { // makes sure there is enough of that item to sell
						int sale = Sell(prize, quantity); // gets the appropriate amount of money for the transaction
						player.SetMoney(player.GetMoney() + sale); // adds the sale money to the player's current money
						
						// resets the choices on the menu after selling
						choices.clear();
						choices.push_back("CANCEL");
						choices.push_back("Sell All");
						for (Prize* ptr : *inventory) { // adds the names to the choices vector
							if (ptr->GetQuantity() > 0) {
								hasQuantity = true;
								choices.push_back(ptr->GetName());
							}
						}

						loop = false;
					}
					else if (quantity > prize->GetQuantity()) {
						Screen notEnoughOfItem("You don't have enough of that item to sell that much!");
						notEnoughOfItem.Update(player);
					}
					
					break;
				};
			}
		}
		else {
			Screen noPrizesError("You have no prizes of that type.");
			if (userInput != 1) noPrizesError.Update(player);
		}
	}
}
