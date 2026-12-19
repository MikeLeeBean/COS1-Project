#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "Screen.h"
#include "Helper.h"
#include "Prize.h"
#include "Player.h"
#include "Menu.h"
#include "Shop.h"
#include "FileIO.h"

namespace Menu
{
	const int PRICE = 10;

	static void ChangeName(Player& player) { // Changes the Player's Name
		bool loop = true;
		while (loop) {
			// On every loop the screen updates
			std::string prompt = "What's your name?";
			Screen changeName(prompt, TYPE);
			changeName.Update(player);

			// Gets a name from the user's input, if it is the same as the old the function loops again
			std::string oldName = player.GetName();
			std::string name = Helper::GetString();
			if (name != oldName) {
				player.SetName(name);
				loop = false;
			}
			else {
				Screen sameNameError("Your name can't be the same as your old name.");
				sameNameError.Update(player);
			}
		}

	}

	static void DefaultStart(Player& player) {
		ChangeName(player);
		player.DefaultPrizes(); // Generates a bunch of prizes

		Prize* ring = player.FindPrize("Grandma's Wedding Ring", RARE); // Gives the player a single wedding ring to pawn
		ring->GivePrize(1);
	}

	static void Restart(Player& player) {
		bool loop = true;
		while (loop) {
			system("cls");
			std::vector<std::string> choices = {
				"Yes, I will restart from scratch",
				"No I want to keep my save data"
			};
			Screen restart("Are you certain you want to restart (loose all data)?", choices);
			restart.Update(player);
			int userInput = Helper::GetNumber(1, (int)choices.size());
			switch (userInput) {
			case 1: // Restart
				for (int i = 0; i < 5; i++) {// loops through all inventories
					std::vector<Prize*>* inventory = player.GetInventory((Quality)i); // points to the inventory
					player.DelVector(*inventory); // deletes all the prizes
					inventory->clear();
				}

				player.SetMoney(100);
				player.SetName("tempname");
				
				DefaultStart(player);
				loop = false;
				break;
			default: // Cancel
				loop = false;
				break;
			};
		}
	}

	static void Game(Player& player) { // Main Game Loop
		bool loop = true;
		while (loop) {
			int roll = 0;
			Prize* prize = nullptr;

			std::vector<std::string> choices{
				"Insert 10 Money",
				"Exit"
			};
			Screen gameScreen("Come One, Come All", choices);
			gameScreen.Update(player, true);
			int userInput = Helper::GetNumber(1 , (int)choices.size());
			system("cls");

			switch (userInput) {
			case 1: // Take money from the player and dispense a Prize
				if (player.ChargeMoney(PRICE)) { // checks if the player has enough money
					// Roll a 100-sided dice and add the player's luck modifier to determine prize quality
					roll = (rand() % 100) + player.luck;
					if (roll <= 20) { // Trash
						std::cout << "Oh... that sucks\n";
						prize = player.RandomPrize(TRASH);
						player.luck += 10;
					}
					else if (roll > 20 && roll <= 50) { // Mundane
						std::cout << "Could technically be worse!\n";
						prize = player.RandomPrize(MUNDANE);
						player.luck += 5;
					}
					else if (roll > 50 && roll <= 70) { // Common
						std::cout << "That's worth a free play right there!\n";
						prize = player.RandomPrize(COMMON);
						player.luck++;
					}
					else if (roll > 70 && roll <= 99) { // Rare
						std::cout << "Woah! Now that's what the machine is for!\n";
						prize = player.RandomPrize(RARE);
						player.luck -= 10;
					}
					else if (roll > 99) { // Unique
						std::cout << "OH MY!!!\n";
						prize = player.RandomPrize(UNIQUE);
						player.luck = 0;
					}
					if (prize != nullptr) {
						prize->GivePrize(1); // Increments the prize's quantity by one
						Prize::PrintPrize(*prize);
					}
					system("pause");
					break;
				}
				else { // since there is no break statement in here it kicks the user out to the main menu
					std::cout << "Looks like you don't have enough money! What a shame, you could always sell what you've collected!\n";
					loop = false;
					break;
				}
				
			default: // Main Menu
				loop = false;
			};
		}
	}

	static void DevTools(Player& player) { // Cheater Menu
		bool loop = true;
		while (loop) {
			//// Main Cheater Menu
			std::vector<std::string> choices{
				"Create a Prize",
				"Add Prize to Player",
				"Return to Main Menu"
			};
			Screen devScreen("Cheaters Only", choices);
			devScreen.Update(player);
			
			int userInput = Helper::GetNumber(1, (int)choices.size());
			
			// Switch statement variables
			Prize* prize = nullptr;
			std::vector<Prize*>* inventory = nullptr;
			Quality quality = TRASH;

			// Create a Prize, add it to global inventory
			if (userInput == 1) {
				//// FIRST: Gets a Name for the Prize
				Screen createPrizeName("What will the new prize be called?", TYPE);
				createPrizeName.Update(player);

				std::string prizeName;
				prizeName = Helper::GetString();

				//// SECOND: Gets a Quality for the Prize
				choices = {
					"CANCEL",
					"Trash",
					"Mundane",
					"Common",
					"Rare",
					"Unique"
				};
				Screen createPrizeQuality("What quality is the prize?", choices);
				createPrizeQuality.Update(player);
				userInput = Helper::GetNumber(0, (int)choices.size());

				// User: CANCEL
				if (userInput == 1) {
					loop = false;
					break;
				}

				//// WRAP-UP
				// User: Picks a Quality
				quality = (Quality)(userInput - 2); // converts user input to quality
				prize = new Prize(prizeName, quality); //instantiates a new prize
				player.CreatePrize(prize, quality); // pushes back the prize to the appropriate vector

				player.PrintPrizes(true);
			}
			// Add Prize to Player, free of charge
			else if (userInput == 2) {
				//// FIRST: Pick a quality
				choices = {
					"CANCEL",
					"Trash",
					"Mundane",
					"Common",
					"Rare",
					"Unique"
				};
				Screen getPrizeQuality("What type of prize do you want?", choices);
				getPrizeQuality.Update(player);

				userInput = Helper::GetNumber(0, (int)choices.size());

				// User: CANCEL
				if (userInput == 1) {
					loop = false;
					break;
				}
				// User: Picks a quality
				quality = (Quality)(userInput - 2); // converts user input to quality
				inventory = player.GetInventory(quality);


				//// SECOND: Choose a prize
				
				// Adds all the prize names to the choices vector
				choices.clear();
				for (Prize* ptr : *inventory) {
					choices.push_back(ptr->GetName());
				}
				Screen getPrizeName("And which prize do you want?", choices);
				getPrizeName.Update(player);
				userInput = Helper::GetNumber(1, (int)choices.size());

				std::string prizeChoice = choices[userInput - 1];

				//// WRAP-UP
				prize = player.FindPrize(prizeChoice, quality);
				prize->GivePrize(1); // Increases the prize quantity by one

				// Display the prize the player chose
				system("cls");
				std::cout << "You got one " << prize->GetName() << ".\n";
				player.PrintPool(*inventory, false);
			}
			else { // User: CANCEL
				loop = false;
			}
		}
	}

	static void ShopMain(Player& player) { // Main Shop Functions
		bool loop = true;
		while (loop) {
			Shop shop; // Instantiate the shop

			//// Main Shop Menu
			std::vector<std::string> choices{
				"Sell Prizes",
				"Browse Inventory",
				"Leave Shop"
			};

			Screen shopScreen("HO HO!Hwel - come to my Shop!", choices);
			shopScreen.Update(player, true);
			int userInput = Helper::GetNumber(1 , (int)choices.size());

			switch (userInput) {
			case 1:
				shop.SellMenu(player);
				break;
			case 2:
				break;
			default:
				loop = false;
			};
		}
	}

	static void Main(Player& player) {
		if (player.GetName() == "tempname") { DefaultStart(player); } // Asks for player name on startup

		bool run = true;
		while (run) { // Main Loop
			std::string title = "Welcome to the VERY COOL prize machine " + player.GetName() + "!";
			std::vector<std::string> choices{
				"Give me a prize!",
				"Prize Pool",
				"My Prizes",
				"Change Name",
				"Shop",
				"Save & Exit",
				"Restart",
				"CHEAT!!!"
			};
			Screen mainScreen(title, choices);
			mainScreen.Update(player, true); // prints the screen then asks for a user's input
			int userInput = Helper::GetNumber(1, (int)choices.size());

			switch (userInput) {
			case 1: // Give a Prize
				Game(player);
				break;
			case 2: // Show the Prize Pool
				Helper::Print("Prize Pool.\n", BLUE);
				player.PrintPrizes(true);
				break;
			case 3: // Print User Prizes
				Helper::Print("User's Prizes:\n", BLUE);
				player.PrintPrizes(false);
				break;
			case 4: // Change Player Name
				ChangeName(player);
				break;
			case 5: // Shop
				ShopMain(player);
				break;
			case 6: // Exit
				system("cls");
				FileIO::FileOut("SaveData.BIN", player);
				Helper::Print("Thanks for playing!\n", GREEN);
				run = false;
				break;
			case 7: // Restart
				Restart(player);
				break;
			case 8: //Tests & Cheats
				DevTools(player);
				break;
			};
		}
	}
};

