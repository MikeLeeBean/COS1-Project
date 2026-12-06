#pragma once
#include <iostream>
#include <vector>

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
	
	static int NumberedChoices(std::vector<std::string> choices) {
		int index = 1;
		for (std::string choice : choices) {
			std::cout << "\t" << index << ". " << choice << std::endl;
			index++;
		}
		std::cout << "Menu Choice: ";
		char chIn = UserInput();
		int numIn = CharToChoice(chIn);
		return numIn;
	}
}