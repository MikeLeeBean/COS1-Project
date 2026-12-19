#include "Player.h"
#include "Menu.h"
#include "FileIO.h"

// memory leak detection
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

// change from '-1' to break at that line
#define MEMORY_LEAK_LINE -1

int main()
{
	_CrtSetBreakAlloc(MEMORY_LEAK_LINE);

	Player player("tempname", 100); // Instantiates the player with 100 money
	
	FileIO::FileIn("SaveData.BIN", player);

	Menu::Main(player);
	
	//player.~Player(); // delete data BEFORE dumping the memory leaks
	//_CrtDumpMemoryLeaks();
	return 0;
}

