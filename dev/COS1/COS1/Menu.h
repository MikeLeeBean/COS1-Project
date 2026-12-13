#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "Screen.h"
#include "Helper.h"
#include "Prize.h"
#include "Player.h"
#include "Menu.h"
#include "Shop.h"

namespace Menu
{
	const int PRICE = 10;

	static void Game(Player& player) { // Main Game Loop
		//bool game = true;
		//while (game) {
		//	int roll = 0;
		//	Prize* prize = nullptr;

		//	system("cls");
		//	std::cout << "Come One, Come All\n";
		//	std::cout << "Money: " << player.GetMoney();
		//	std::vector<std::string> choices{
		//		"Insert 10 Money",
		//		"Exit"
		//	};
		//	int numIn = Helper::NumberedChoices("", choices);
		//	system("cls");

		//	switch (numIn) {
		//	case 1: // Take money from the player and dispense a Prize
		//		if (player.ChargeMoney(PRICE)) { // checks if the player has enough money
		//			// Roll a 100-sided dice and add the player's luck modifier to determine prize quality
		//			roll = (rand() % 100) + player.luck;
		//			if (roll <= 20) { // Trash
		//				std::cout << "Oh... that sucks\n";
		//				prize = player.RandomPrize(TRASH);
		//				player.luck += 10;
		//			}
		//			else if (roll > 20 && roll <= 50) { // Mundane
		//				std::cout << "Could technically be worse!\n";
		//				prize = player.RandomPrize(MUNDANE);
		//				player.luck += 5;
		//			}
		//			else if (roll > 50 && roll <= 70) { // Common
		//				std::cout << "That's worth a free play right there!\n";
		//				prize = player.RandomPrize(COMMON);
		//				player.luck++;
		//			}
		//			else if (roll > 70 && roll <= 99) { // Rare
		//				std::cout << "Woah! Now that's what the machine is for!\n";
		//				prize = player.RandomPrize(RARE);
		//				player.luck -= 10;
		//			}
		//			else if (roll > 99) { // Unique
		//				std::cout << "OH MY!!!\n";
		//				prize = player.RandomPrize(UNIQUE);
		//				player.luck = 0;
		//			}
		//			if (prize != nullptr) {
		//				prize->GivePrize(1); // Increments the prize's quantity by one
		//				Prize::PrintPrize(*prize);
		//			}
		//			system("pause");
		//			break;
		//		}
		//		else { // since there is no break statement in here it kicks the user out to the main menu
		//			std::cout << "Looks like you don't have enough money! What a shame, you could always sell what you've collected!\n";
		//			game = false;
		//			break;
		//		}
		//		
		//	default: // Main Menu
		//		game = false;
		//	};
		//}
	}

	static void DevTools(Player& player) { // Cheater Menu
		//bool dev = true;
		//while (dev) {
		//	//// Main Cheater Menu
		//	system("cls");
		//	std::string title = "Cheaters Only";
		//	std::vector<std::string> choices{
		//		"Create a Prize",
		//		"Add Prize to Player",
		//		"Return to Main Menu"
		//	};
		//	int number = Helper::NumberedChoices(title, choices);
		//	std::string prompt;

		//	// Switch statement variables
		//	std::string prizeName;
		//	Prize* prize = nullptr;
		//	std::vector<Prize*>* inventory = nullptr;
		//	Quality quality = TRASH;

		//	switch (number) {

		//	// Create a Prize, add it to global inventory
		//	case 1:
		//		//// FIRST: Gets a Name for the Prize
		//		system("cls");
		//		prompt = "What will the new prize be called? : ";
		//		prizeName = Helper::GetString(prompt);

		//		//// SECOND: Gets a Quality for the Prize
		//		prompt = "What quality is the prize?\n";
		//		choices = {
		//			"CANCEL",
		//			"Trash",
		//			"Mundane",
		//			"Common",
		//			"Rare",
		//			"Unique"
		//		};
		//		number = Helper::NumberedChoices(prompt, choices);

		//		// User: CANCEL
		//		if (number == 1) {
		//			dev = false;
		//			break;
		//		}

		//		//// WRAP-UP
		//		// User: Picks a Quality
		//		quality = (Quality)(number - 2); // converts user input to quality
		//		prize = new Prize(prizeName, quality); //instantiates a new prize
		//		player.CreatePrize(prize, quality); // pushes back the prize to the appropriate vector

		//		player.PrintPrizes(true);
		//		break;

		//	// Add Prize to Player, free of charge
		//	case 2: 
		//		//// FIRST: Pick a quality
		//		prompt = "What type of prize do you want?";
		//		choices = {
		//			"CANCEL",
		//			"Trash",
		//			"Mundane",
		//			"Common",
		//			"Rare",
		//			"Unique"
		//		};
		//		number = Helper::NumberedChoices(prompt, choices);

		//		// User: CANCEL
		//		if (number == 1) {
		//			dev = false;
		//			break;
		//		}
		//		// User: Picks a quality
		//		quality = (Quality)(number - 2); // converts user input to quality
		//		inventory = player.GetInventory(quality);


		//		//// SECOND: Choose a prize
		//		prompt = "And which prize do you want?";
		//		// Adds all the prize names to the choices vector
		//		choices.clear();
		//		for (Prize* ptr : *inventory) {
		//			choices.push_back(ptr->GetName());
		//		}
		//		number = Helper::NumberedChoices(prompt, choices) - 1; // Converts the user choice to an index for the inventory vector
		//		
		//		//// WRAP-UP
		//		prize = (*inventory)[number];
		//		prize->GivePrize(1); // Increases the prize quantity by one

		//		// Display the prize the player chose
		//		system("cls");
		//		std::cout << "You got one " << prize->GetName() << ".\n";
		//		player.PrintPool(*inventory, false);
		//		break;
		//	case 3: // Main Menu
		//		dev = false;
		//	};
		//}
	}

	static void ChangeName(Player& player) { // Changes the Player's Name
		bool loop = true;
		while (loop) {
			// On every loop the screen updates
			std::string prompt = "What's your name?";
			Screen changeName(prompt, TYPE);
			changeName.Update(player);

			// Gets a name from the user's input, if it is the same as the old the function loops again
			std::string oldName = player.GetName();
			std::string name = Helper::GetString();
			if (name != oldName) {
				player.SetName(name);
				loop = false;
			}
			else {
				Screen sameNameError("Your name can't be the same as your old name.");
				sameNameError.Update(player);
			}
		}
		
	}

	static void ShopMain(Player& player) { // Main Shop Functions
		bool loop = true;
		while (loop) {
			Shop shop; // Instantiate the shop

			//// Main Shop Menu
			std::vector<std::string> choices{
				"Sell Prizes",
				"Browse Inventory",
				"Leave Shop"
			};

			Screen shopScreen("HO HO!Hwel - come to my Shop!", choices);
			shopScreen.Update(player, true);
			int userInput = Helper::GetNumber(1 , choices.size());

			switch (userInput) {
			case 1:
				shop.SellMenu(player);
				break;
			case 2:
				break;
			default:
				loop = false;
			};
		}
	}

	static void Main(Player& player) {

		if (player.GetName() == "tempname") { ChangeName(player); } // Asks for player name on startup

		bool run = true;
		while (run) { // Main Loop
			std::string title = "Welcome to the VERY COOL prize machine " + player.GetName() + "!";
			std::vector<std::string> choices{
				"Give me a prize!",
				"Prize Pool",
				"My Prizes",
				"Change Name",
				"Shop",
				"Exit",
				"CHEAT!!!"
			};
			Screen mainScreen(title, choices);
			mainScreen.Update(player, true); // prints the screen then asks for a user's input
			int userInput = Helper::GetNumber(1, choices.size());

			switch (userInput) {
			case 1: // Give a Prize
				Game(player);
				break;
			case 2: // Show the Prize Pool
				Helper::Print("Prize Pool.\n", BLUE);
				player.PrintPrizes(true);
				break;
			case 3: // Print User Prizes
				Helper::Print("User's Prizes:\n", BLUE);
				player.PrintPrizes(false);
				break;
			case 4: // Change Player Name
				ChangeName(player);
				break;
			case 5: // Shop
				ShopMain(player);
				break;
			case 6: // Exit
				system("cls");
				Helper::Print("Thanks for playing!\n", GREEN);
				run = false;
				break;
			case 7: //Tests & Cheats
				DevTools(player);
				break;
			};
		}
	}
};

