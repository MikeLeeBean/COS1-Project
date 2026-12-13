#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include "Enums.h"

namespace Helper {

	static void Print(std::string string, Color color = WHITE)
	{
		std::cout << string;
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
		int verifiedNumber = -1; // for some reason this function still returns a number even when errors are thrown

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
				verifiedNumber = number;
			}
		}
		catch (const std::size_t wrongCharacterLength) { // if the user enters in both numbers and letters
			system("cls");
			std::cout << "Try entering a number and only a number.\n";
			system("pause");
		}
		catch (const std::out_of_range&) { // in the case that the user puts in an absurdly large number
			system("cls");
			std::cout << "Whoa, that's far too big of a number, try entering a smaller one.\n";
			system("pause");
		}
		catch (int wrongNumber) { // triggered when the conditional in try throws 'number'
			system("cls");
			std::cout << "The number you provided: " << wrongNumber << " was outside the given range, Min: " << min << " Max: " << max << std::endl;
			std::cout << "Try again with a different number.\n";
			system("pause");
		}
		catch (...) { // in the case that the 'stoi' doesn't work / default
			system("cls");
			std::cout << "It would seem that you didn't enter a proper number, try entering a number.\n";
			system("pause");
		}

		return verifiedNumber;
	}

	static std::string GetString() {
		std::string input;
		std::getline(std::cin, input);

		if (input.empty()) { // if the user doesn't enter anything
			system("cls");
			std::cout << "Your input can't be empty, please try again.\n";
			system("pause");
		}

		return input;
	}
}