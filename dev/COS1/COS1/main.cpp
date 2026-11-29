#include "Inventory.h"
#include "Menu.h"

int main()
{
	Inventory player("tempname", 100); // Instantiates the player with 100 money
	player.DefaultPrizes(); // Generates a bunch of prizes

	Prize* ring = player.FindPrize("Grandma's Wedding Ring", RARE); // Gives the player a single wedding ring to pawn
	ring->GivePrize(1);

	Menu::MainMenu(player);
}

