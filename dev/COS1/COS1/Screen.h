#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Enums.h"
#include "Helper.h"
#include "Player.h"

class Screen // functions for printing out screens of various types
{
public:
	Screen(std::string prompt, std::vector<std::string>& choices, ScreenType screenType = LIST) 
	: _prompt(prompt) , _screenType(screenType) , _choices(&choices) {}
	Screen(std::string prompt, ScreenType screenType = ERROR_SCREEN) 
	: _prompt(prompt), _screenType(screenType) {}

	void Update(Player& player, bool includeMoney = false); // prints out the screen to the console based on screen type
private:
	ScreenType _screenType;
	std::string _prompt;
	std::vector<std::string>* _choices = nullptr;
};

