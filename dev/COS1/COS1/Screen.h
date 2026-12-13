#pragma once
#include <string>
#include <vector>
#include "Enums.h"

class Screen // functions for printing out screens of various types
{
public:
	Screen(std::string prompt, std::vector<std::string>& choices, ScreenType screenType = LIST) 
	: _prompt(prompt) , _screenType(screenType) , _choices(&choices) {}
	Screen(std::string prompt, ScreenType screenType = ERROR) 
	: _prompt(prompt), _screenType(screenType) {}

	static void PrintScreen(Screen& screen); // prints out the screen to the console
private:
	ScreenType _screenType;
	std::string _prompt;
	std::vector<std::string>* _choices = nullptr;
};

