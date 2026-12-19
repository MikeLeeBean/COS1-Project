#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <Windows.h>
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

	static char* StringToCharArray(std::string string) {
		const int stringLength = string.length();

		char* array = new char[stringLength + 1]; // add one for null character
		strcpy_s(array, string.length() + 1, string.c_str()); // c_str accesses the character array of the string
		
		return array;
	}

	static std::string CharArrayToString(char* array, int size) {
		std::string string;

		string.resize(size);
		for (int i = 0; i < size; i++) {
			string[i] = array[i];
		}

		return string;
	}
}