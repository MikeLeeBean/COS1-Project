#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <Windows.h>
#include <fstream>
#include "Player.h"
#include "Prize.h"
#include "Enums.h"

namespace Helper {

	static void Print(std::string string, Color color = WHITE)
	{
		HANDLE consoleColor = GetStdHandle(STD_OUTPUT_HANDLE);
		switch (color) {
		case WHITE:
			SetConsoleTextAttribute(consoleColor, 15);
			break;
		case RED:
			SetConsoleTextAttribute(consoleColor, 12);
			break;
		case GREEN:
			SetConsoleTextAttribute(consoleColor, 10);
			break;
		case BLUE:
			SetConsoleTextAttribute(consoleColor, 11);
			break;
		};

		std::cout << string;
		SetConsoleTextAttribute(consoleColor, 15); // resets back to white
		// TODO: implement colors
	}

	static bool FileOut(std::string fileName, Player& player) {
		bool successfulSave = false;
		/*
		File Order
		1. Player Name
		2. Player Money
		3. LOOP ( Player Inventory )
			1. Inventory vector quality
			2. Inventory vector size // (size is written so the inventory can be correctly read later)
			3. LOOP ( Individual Prizes )
				1. Prize Name
				2. Prize Quantity
				( Prize Quality is the same as the vector quality )
		*/
		std::ofstream file(fileName, std::ios::binary); // opens the file

		if (file.is_open()) {
			while (!file.eof()) { // eof means "end of file"
				std::string playerName = player.GetName();
				int playerMoney = player.GetMoney();

				// 1st parameter: memory address of the data (cast to char pointer)
				// 2nd parameter: amount of bytes of data to write (using sizeof)
				file.write(reinterpret_cast<char*>(&playerName), sizeof(playerName));
				file.write(reinterpret_cast<char*>(&playerMoney), sizeof(playerMoney));

				for (int i = 0; i < 5; i++) { // loop through each inventory quality
					//TRASH, // valueless
					//MUNDANE,
					//COMMON,
					//RARE,
					//UNIQUE // one-of-a-kind
					Quality inventoryQuality = (Quality)i;
					std::vector<Prize*> &inventory = *(player.GetInventory(inventoryQuality));
					int inventorySize = (int)inventory.size();

					file.write(reinterpret_cast<char*>(&inventoryQuality), sizeof(inventoryQuality));
					file.write(reinterpret_cast<char*>(&inventorySize), sizeof(inventorySize));

					for (int o = 0; o < inventorySize; o++) { // loop through each prize in inventory
						Prize*& prize = inventory[i];

						std::string prizeName = prize->GetName();
						int prizeQuantity = prize->GetQuantity();

						file.write(reinterpret_cast<char*>(&prizeName), sizeof(prizeName));
						file.write(reinterpret_cast<char*>(&prizeQuantity), sizeof(prizeQuantity));
					}
				}

				successfulSave = true;
				std::string saveMessage = "File Name: " + fileName + " was successfully overwritten.";
				Print(saveMessage, BLUE);
			}
		}

		file.close();
		return successfulSave;
	}

	static void FileIn(const std::string& fileName, Player& player) {
		/*
		File Order
		1. Player Name
		2. Player Money
		3. LOOP ( Player Inventory )
			1. Inventory vector quality
			2. Inventory vector size // (size is written so the inventory can be correctly read later)
			3. LOOP ( Individual Prizes )
				1. Prize Name
				2. Prize Quantity
				( Prize Quality is the same as the vector quality )
		*/
		std::fstream file(fileName, std::ios::binary); // opens the file

		if (file.is_open()) {
			while (!file.eof()) { // loops until the end of the file

			}
		}

		file.close();
	}

	static char UserInput() { // Gets user's input as a char
		char userInput;
		std::cin >> userInput;
		return userInput;
	}

	static int CharToChoice(char& character) { // Converts char to integer for the purposes of menu choice.
		int number = 0;
		if (isdigit(character)) {
			number = character - '0';
		}
		// If it isn't an integer it just returns zero.
		return number;
	}

	static int GetNumber(int min, int max) { // Good for getting quantities, or menus
		std::string input;
		std::getline(std::cin, input); // puts the user input into the input string

		try {
			std::size_t processedCharacters = 0;
			int number = std::stoi(input, &processedCharacters);

			if (processedCharacters != input.length()) { // processedCharacters is the size of the string above
				throw processedCharacters;
			}
			else if (number < min || number > max) { // if the number is outside the parameters
				throw number;
			}
			else {
				return number;
			}
		}
		catch (const std::size_t) { // if the user enters in both numbers and letters
			system("cls");
			Print("Try entering a number and only a number.\n",RED);
			system("pause");
		}
		catch (const std::out_of_range&) { // in the case that the user puts in an absurdly large number
			system("cls");
			Print("Whoa, that's far too big of a number, try entering a smaller one.\n", RED);
			system("pause");
		}
		catch (int) { // triggered when the conditional in try throws 'number'
			system("cls");
			Print("The number you provided was either too big or too small. Please try again.\n", RED);
			system("pause");
		}
		catch (...) { // in the case that the 'stoi' doesn't work / default
			system("cls");
			Print("It would seem that you didn't enter a proper number, try entering just a number.\n", RED);
			system("pause");
		}
	}

	static int GetNumberLoop(std::string prompt, int min, int max) { // Good for getting quantities, or menus
		bool loop = true;
		while (loop) {
			system("cls");
			Print(prompt);

			std::string input;
			std::getline(std::cin, input); // puts the user input into the input string

			try {
				std::size_t processedCharacters = 0;
				int number = std::stoi(input, &processedCharacters);

				if (processedCharacters != input.length()) { // processedCharacters is the size of the string above
					throw processedCharacters;
				}
				else if (number < min || number > max) { // if the number is outside the parameters
					throw number;
				}
				else {
					return number;
				}
			}
			catch (const std::size_t) { // if the user enters in both numbers and letters
				system("cls");
				Print("Try entering a number and only a number.\n", RED);
				system("pause");
			}
			catch (const std::out_of_range&) { // in the case that the user puts in an absurdly large number
				system("cls");
				Print("Whoa, that's far too big of a number, try entering a smaller one.\n", RED);
				system("pause");
			}
			catch (int) { // triggered when the conditional in try throws 'number'
				system("cls");
				Print("The number you provided was either too big or too small. Please try again.\n", RED);
				system("pause");
			}
			catch (...) { // in the case that the 'stoi' doesn't work / default
				system("cls");
				Print("It would seem that you didn't enter a proper number, try entering just a number.\n", RED);
				system("pause");
			}
		}
	}

	static std::string GetString() {
		std::string input;
		std::getline(std::cin, input);

		if (input.empty()) { // if the user doesn't enter anything
			system("cls");
			Print("Your input can't be empty, please try again.\n", RED);
			system("pause");
		}

		return input;
	}
}