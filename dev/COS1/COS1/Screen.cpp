#include "Screen.h"

void Screen::Update(Player& player, bool includeMoney)
{
	int number = 0;
	if (_screenType == ERROR_SCREEN) {
		system("cls");
		Helper::Print(_prompt, RED);
		std::cout << std::endl;
		system("pause");
	}
	else if (_screenType == LIST) {
		system("cls");
		Helper::Print(_prompt, BLUE);
		std::cout << std::endl;
		if (includeMoney == true) std::cout << "Money: " << player.GetMoney() << std::endl;
		// Writes each choice with a number before it
		int index = 1;
		for (std::string choice : *_choices) {
			std::cout << "\t" << index << ". " << choice << std::endl;
			index++;
		}
	}
	else if (_screenType == TYPE) {
		system("cls");
		Helper::Print(_prompt, BLUE);
		std::cout << std::endl;
		if (includeMoney == true) std::cout << "Money: " << player.GetMoney() << std::endl;
	}
}
