#pragma once
#include <iostream>
#include <vector>
#include "Helper.h"
#include "Prize.h"
#include "Inventory.h"
#include "Menu.h"

namespace Menu
{
	const int PRICE = 10;

	static void Game(Inventory& player) { // Main Game Loop
		bool game = true;
		while (game) {
			system("cls");
			int roll = 0;
			Prize* prize = nullptr;

			std::cout << "Come One, Come All\n";
			std::cout << "Money: " << player.GetMoney() << std::endl;
			std::cout << " 1. Put 10 Money in the Machine\n 2. Leave\n";
			std::cout << "Menu Choice: ";

			char chIn = Helper::UserInput();
			int numIn = Helper::CharToChoice(chIn);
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

	static void DevTools(Inventory& player) { // Cheater Menu (Input 9 in Main Menu to Access)
		bool dev = true;
		while (dev) {
			system("cls");

			std::cout << "Cheaters Only\n";
			std::cout << " 0. Return to Main Menu\n 1. Create a Prize\n 2. Add Prize to Player\n";
			char chIn = Helper::UserInput();
			int numIn = Helper::CharToChoice(chIn);

			switch (numIn) {
			case 1: // Create a Prize, add it to global inventory
				player.CreatePrize();
				break;
			case 2: // Add Prize to Player, free of charge
				
				break;
			default: // Main Menu
				dev = false;
			}

		}
	}

	static void ChangeName(Inventory& player) { // Changes the Player's Name
		system("cls");
		std::cout << "What's your name? : ";
		std::string name;
		std::cin >> name;
		player.SetName(name);

	}

	static void MainMenu(Inventory& player) {

		if (player.GetName() == "tempname") { ChangeName(player); } // Asks for player name on startup

		bool run = true;
		while (run) { // Main Loop
			system("cls");
			std::cout << "Welcome to the VERY COOL prize machine " << player.GetName() << "!\n";
			std::cout << "Money: " << player.GetMoney() << std::endl;
			std::cout << " 1. Give me a Prize!\n 2. Prize Pool\n 3. My Prizes\n 4. Change Name\n 5. Exit\n";
			std::cout << "Menu Choice: ";
			// Gets user input as an integer
			char chIn = Helper::UserInput();
			int numIn = Helper::CharToChoice(chIn);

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
			case 5: // Exit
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

