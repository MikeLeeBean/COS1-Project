#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "Helper.h"
#include "Prize.h"
#include "Player.h"
#include "Menu.h"
#include "Shop.h"

namespace Menu
{
	const int PRICE = 10;

	static void Game(Player& player) { // Main Game Loop
		bool game = true;
		while (game) {
			system("cls");
			int roll = 0;
			Prize* prize = nullptr;

			std::cout << "Come One, Come All\n";
			std::cout << "Money: " << player.GetMoney() << std::endl;
			std::vector<std::string> choices{
				"Insert 10 Money",
				"Exit"
			};
			int numIn = Helper::NumberedChoices(choices);
			system("cls");

			switch (numIn) {
			case 1: // Take money from the player and dispense a Prize
				if (player.ChargeMoney(PRICE)) { // checks if the player has enough money
					// Roll a 100-sided dice and add the player's luck modifier to determine prize quality
					roll = (rand() % 100) + player.luck;
					if (roll <= 20) { // Trash
						std::cout << "Oh... that sucks\n";
						prize = player.RandomPrize(TRASH);
						player.luck += 10;
					}
					else if (roll > 20 && roll <= 50) { // Mundane
						std::cout << "Could technically be worse!\n";
						prize = player.RandomPrize(MUNDANE);
						player.luck += 5;
					}
					else if (roll > 50 && roll <= 70) { // Common
						std::cout << "That's worth a free play right there!\n";
						prize = player.RandomPrize(COMMON);
						player.luck++;
					}
					else if (roll > 70 && roll <= 99) { // Rare
						std::cout << "Woah! Now that's what the machine is for!\n";
						prize = player.RandomPrize(RARE);
						player.luck -= 10;
					}
					else if (roll > 99) { // Unique
						std::cout << "OH MY!!!\n";
						prize = player.RandomPrize(UNIQUE);
						player.luck = 0;
					}
					if (prize != nullptr) {
						prize->GivePrize(1); // Increments the prize's quantity by one
						Prize::PrintPrize(*prize);
					}

					break;
				}
				else { // since there is no break statement in here it kicks the user out to the main menu
					std::cout << "Come back when you're a little, mmm... richer...\n";
				}
				
			default: // Main Menu
				game = false;
			};
			system("pause");
		}
	}

	static void DevTools(Player& player) { // Cheater Menu (Input 9 in Main Menu to Access)
		bool dev = true;
		while (dev) {
			system("cls");

			std::cout << "Cheaters Only\n";
			std::vector<std::string> choices{
				"Create a Prize",
				"Add Prize to Player",
				"Return to Main Menu"
			};
			int numIn = Helper::NumberedChoices(choices);
			choices.clear();

			std::string prizeName;
			Prize* prize = nullptr;
			Quality quality = TRASH;
			switch (numIn) {
			case 1: // Create a Prize, add it to global inventory
				system("cls");

				std::cout << "What will the new prize be called? : ";
				std::cin >> prizeName;

				std::cout << "What quality is the prize?\n";
				choices = {
					"CANCEL",
					"Trash",
					"Mundane",
					"Common",
					"Rare",
					"Unique"
				};
				numIn = Helper::NumberedChoices(choices);

				quality = (Quality)(numIn - 2); // converts user input to quality
				if (numIn == 1) { // CANCEL
					dev = false;
				}
				else if (numIn >= 2 && numIn <= 6) { // Choose from the list
					prize = new Prize(prizeName, quality); //instantiates a new prize
				}
				else {
					std::cout << "You didn't choose a proper number from the list\n";
				}
				player.CreatePrize(prize, quality); // pushes back the prize to the appropriate vector
				break;
			case 2: // Add Prize to Player, free of charge
				system("cls");
				std::cout << "What type of prize do you want?\n";
				choices = {
					"CANCEL",
					"Trash",
					"Mundane",
					"Common",
					"Rare",
					"Unique"
				};
				numIn = Helper::NumberedChoices(choices);

				quality = (Quality)(numIn - 2); // converts user input to quality
				if (numIn == 1) { // CANCEL
					dev = false;
				}
				else if (numIn >= 2 && numIn <= 6) { // Choose from the list
					std::vector<Prize*>* inventory = player.GetInventory(quality);
					choices.clear();
					for (Prize* ptr : *inventory) { // Adds all the prize names to the choices vector
						choices.push_back(ptr->GetName());
					}
					// Choose a prize
					
					system("cls");
					std::cout << "And which prize do you want?\n";
					numIn = Helper::NumberedChoices(choices) - 1; // Converts the user choice to an index for the inventory vector
					if (numIn >= 0 && numIn < choices.size()) { // Try
						prize = (*inventory)[numIn];
						prize->GivePrize(1); // Increases the prize quantity by one

						// Display the prize the player chose
						system("cls");
						std::cout << "You got one " << prize->GetName() << ".\n";
						player.PrintPool(*inventory, false);
						system("pause");
					}
					else { // Catch
						std::cout << "You didn't choose a proper number from the list\n";
					}
				}
				else { // Catch
					std::cout << "You didn't choose a proper number from the list\n";
				}
				break;
			default: // Main Menu
				dev = false;
			};
		}
	}

	static void ChangeName(Player& player) { // Changes the Player's Name
		system("cls");
		std::cout << "What's your name? : ";
		std::string name;
		std::cin >> name;
		player.SetName(name);
	}

	static void ShopMenu(Player& player) { // Shop Functions
		bool trading = true;
		while (trading) {
			Shop shop; // Instantiate the shop

			system("cls");
			std::cout << "HO HO! Hwel-come to my Shop!\n";
			std::vector<std::string> choices{
				"Sell Stuff",
				"Browse Inventory",
				"Leave Shop"
			};
			int numIn = Helper::NumberedChoices(choices);

			switch (numIn) {
			case 1:
				shop.SellMenu(player);
				break;
			case 2:
				break;
			default:
				trading = false;
			};
		}
	}

	static void MainMenu(Player& player) {

		if (player.GetName() == "tempname") { ChangeName(player); } // Asks for player name on startup

		bool run = true;
		while (run) { // Main Loop
			system("cls");
			std::cout << "Welcome to the VERY COOL prize machine " << player.GetName() << "!\n";
			std::cout << "Money: " << player.GetMoney() << std::endl;
			std::vector<std::string> choices{
				"Give me a prize!",
				"Prize Pool",
				"My Prizes",
				"Change Name",
				"Shop",
				"Exit"
			};
			int numIn = Helper::NumberedChoices(choices);

			switch (numIn) {
			case 1: // Give a Prize
				Game(player);
				break;
			case 2: // Show the Prize Pool
				std::cout << "Prize pool.\n";
				player.PrintPrizes(true);
				break;
			case 3: // Print User Prizes
				std::cout << "User's prizes:\n";
				player.PrintPrizes(false);
				break;
			case 4: // Change Player Name
				ChangeName(player);
				break;
			case 5: // Shop
				ShopMenu(player);
				break;
			case 6: // Exit
				system("cls");
				std::cout << "Thanks for playing!\n";
				run = false;
				break;
			case 9: //Tests & Cheats
				DevTools(player);
				break;
			};
		}
	}
};

