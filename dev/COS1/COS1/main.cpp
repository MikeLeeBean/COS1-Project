#include <iostream>
#include <vector>
#include "Helper.h"
#include "Prize.h"
#include "Inventory.h"

Inventory player("Player", 100);

void Test() {
	bool test = true;
	while (test) {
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
			test = false;
	}
	
	}
}

void Menu() {
	bool run = true;
	while (run) {
		std::cout << "Welcome to the VERY COOL prize machine!\n";
		std::cout << " 1. Give me a Prize!\n 2. Prize Pool\n 3. My Prizes\n 4. Exit\n";
		std::cout << "Menu Choice: ";
		// Gets user input as an integer
		char chIn = Helper::UserInput();
		int numIn = Helper::CharToChoice(chIn);

		switch (numIn) {
		case 1: // Give a Prize
			system("cls");
			std::cout << "Here's your prize, hope you like it.\n";
			break;
		case 2: // Show the Prize Pool
			system("cls");
			std::cout << "Prize pool.\n";
			player.PrintPrizes(true);
			break;
		case 3: // Print User Prizes
			system("cls");
			std::cout << "User's prizes:\n";
			player.PrintPrizes(false);
			break;
		case 4: // Change Player Name
			break;
		case 5: // Exit
			system("cls");
			std::cout << "Thanks for playing!\n";
			run = false;
			break;
		case 9: //Tests & Cheats
			Test();
			break;
		default:
			system("cls");
			std::cout << "Not a vailid option. Please pick a number 1-4.\n";
		};
	}
}

int main()
{
	Menu();
}

