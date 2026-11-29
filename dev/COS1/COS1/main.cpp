#include "Inventory.h"
#include "Menu.h"

int main()
{
	Inventory player("tempname", 100);
	Menu::MainMenu(player);
}

