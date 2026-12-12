#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include "Enums.h"

namespace Helper {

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

	static int GetNumber(const std::string& prompt, int min, int max) { // Good for getting quantities, or menus
		while (true) { // Loops until a number is returned
			std::cout << prompt; // Writes out instructions to the user
			std::string input;
			std::getline(std::cin, input); // puts the user input into the input string

			try {
				std::size_t processedCharacters = 0;
				int number = std::stoi(input, &processedCharacters);

				if (processedCharacters != input.length()) { // processedCharacters is the size of the string above
					throw processedCharacters;
				}
				if (number < min || number > max) { // if the number is outside the parameters
					throw number;
				}

				return number;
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
				std::cout << "The number you provided: " << wrongNumber <<" was outside the given range, Min: " << min << " Max: " << max << std::endl;
				std::cout << "Try again with a different number.\n";
				system("pause");
			}
			catch (...) { // in the case that the 'stoi' doesn't work / default
				system("cls");
				std::cout << "It would seem that you didn't enter a proper number, try entering a number.\n";
				system("pause");
			}
		}
	}

	static std::string GetString(const std::string& prompt) {
		std::string input;
		bool loop = true;
		while (loop) {
			system("cls");
			std::cout << prompt << std::endl;

			std::getline(std::cin, input);

			if (input.empty()) { // if the user doesn't enter anything
				system("cls");
				std::cout << "Your input can't be empty, please try again.\n";
				system("pause");
			}
			else { // exits the loop to return the string
				loop = false;
				break;
			}
		}
		return input;
	}

	static int NumberedChoices(const std::string& prompt, const std::vector<std::string>& choices) { // lists out choices and then calls GetNumber
		// User instructions
		std::cout << prompt << std::endl;
		// Writes each choice with a number before it
		int index = 1;
		for (std::string choice : choices) {
			std::cout << "\t" << index << ". " << choice << std::endl;
			index++;
		}
		// User input
		int size = (int)choices.size();
		int number = GetNumber("\nMenu Choice: ", 1, size);
		return number;
	}
}