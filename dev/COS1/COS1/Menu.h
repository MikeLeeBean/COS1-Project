#pragma once
#include <iostream>
#include <vector>
#include "Helper.h"
#include "Prize.h"
#include "Inventory.h"
#include "Menu.h"

namespace Menu
{
	static void DevTools(Inventory& player) {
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

	static void ChangeName(Inventory& player) {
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
			std::cout << " 1. Give me a Prize!\n 2. Prize Pool\n 3. My Prizes\n 4. Change Name\n 5. Exit\n";
			std::cout << "Menu Choice: ";
			// Gets user input as an integer
			char chIn = Helper::UserInput();
			int numIn = Helper::CharToChoice(chIn);

			switch (numIn) {
			case 1: // Give a Prize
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
			default:
				system("cls");
				std::cout << "Not a vailid option. Please pick a number 1-4.\n";
			};
		}
	}
};

