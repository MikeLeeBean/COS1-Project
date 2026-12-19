#pragma once
#include <string>
#include <vector>
#include <fstream>
#include "Prize.h"
#include "Player.h"
#include "Helper.h"

namespace FileIO {
	static bool FileOut(std::string fileName, Player& player) {
		bool successfulSave = false;
		/*
		File Order
		1a. Player name size
		1. Player Name (size first)
		2. Player Money
		3. LOOP ( Player Inventory )
			1. Inventory vector quality
			2. Inventory vector size // (size is written so the inventory can be correctly read later)
			3. LOOP ( Individual Prizes )
				1. Prize Name
				2. Prize Quantity
				( Prize Quality is the same as the vector quality )
		*/
		std::ofstream file(fileName, std::ios::binary); // opens the file

		if (file.is_open()) {
			int playerNameSize = (player.GetName().length() + 1);
			char* playerName = Helper::StringToCharArray(player.GetName()); // convert string to char array for saving
			int playerMoney = player.GetMoney();

			// 1st parameter: memory address of the data (cast to char pointer)
			// 2nd parameter: amount of bytes of data to write (using sizeof)
			
			file.write(reinterpret_cast<char*>(&playerNameSize), sizeof(playerNameSize));
			for (int i = 0; i < playerNameSize; i++) {
				file.write(reinterpret_cast<char*>(&playerName[i]), sizeof(char));
			}
			file.write(reinterpret_cast<char*>(&playerMoney), sizeof(playerMoney));

			for (int i = 0; i < 5; i++) { // loop through each inventory quality
				//TRASH, // valueless
				//MUNDANE,
				//COMMON,
				//RARE,
				//UNIQUE // one-of-a-kind
				Quality inventoryQuality = (Quality)i;
				std::vector<Prize*>& inventory = *(player.GetInventory(inventoryQuality));
				int inventorySize = (int)inventory.size();

				file.write(reinterpret_cast<char*>(&inventoryQuality), sizeof(inventoryQuality));
				file.write(reinterpret_cast<char*>(&inventorySize), sizeof(inventorySize));

				for (int o = 0; o < inventorySize; o++) { // loop through each prize in inventory
					Prize*& prize = inventory[o];

					int prizeNameSize = (prize->GetName().length() + 1);
					char* prizeName = Helper::StringToCharArray(prize->GetName());
					int prizeQuantity = prize->GetQuantity();

					file.write(reinterpret_cast<char*>(&prizeNameSize), sizeof(prizeNameSize));
					for (int p = 0; p < prizeNameSize; p++) {
						file.write(reinterpret_cast<char*>(&prizeName[p]), sizeof(char));
					}
					file.write(reinterpret_cast<char*>(&prizeQuantity), sizeof(prizeQuantity));
				}
			}

			successfulSave = true;
			std::string saveMessage = "File Name: " + fileName + " was successfully saved.\n";
			Helper::Print(saveMessage, BLUE);
		}

		file.close();
		return successfulSave;
	}

	static void FileIn(const std::string& fileName, Player& player) {
		/*
		File Order
		1a. Player Name size
		1. Player Name
		2. Player Money
		3. LOOP ( Player Inventory )
			1. Inventory vector quality
			2. Inventory vector size // (size is written so the inventory can be correctly read later)
			3. LOOP ( Individual Prizes )
				1. Prize Name
				2. Prize Quantity
				( Prize Quality is the same as the vector quality )
		*/
		std::ifstream file(fileName, std::ios::binary); // opens the file

		if (file.is_open()) {
			bool endFile = false;
			while (!endFile) { // loops until the end of the file
				int playerNameSize;
				int playerMoney;

				// 1st parameter: memory address of the data (cast to char pointer)
				// 2nd parameter: amount of bytes of data to write (using sizeof)
				file.read(reinterpret_cast<char*>(&playerNameSize), sizeof(playerNameSize));

				char* playerName = new char[playerNameSize];
				for (int i = 0; i < playerNameSize; i++) {
					file.read(reinterpret_cast<char*>(&playerName[i]), sizeof(char));
				}
				file.read(reinterpret_cast<char*>(&playerMoney), sizeof(playerMoney));

				std::string playerNameString = Helper::CharArrayToString(playerName, playerNameSize - 1);
				delete[] playerName;

				player.SetName(playerNameString);
				player.SetMoney(playerMoney);

				for (int i = 0; i < 5; i++) { // loop through each inventory quality
					//TRASH, // valueless
					//MUNDANE,
					//COMMON,
					//RARE,
					//UNIQUE // one-of-a-kind
					Quality inventoryQuality;
					int inventorySize;

					file.read(reinterpret_cast<char*>(&inventoryQuality), sizeof(inventoryQuality));
					file.read(reinterpret_cast<char*>(&inventorySize), sizeof(inventorySize));

					std::vector<Prize*>& inventory = *(player.GetInventory(inventoryQuality));
					inventory.resize(inventorySize);
					for (int o = 0; o < inventorySize; o++) { // loop through each prize in inventory
						int prizeNameSize;
						int prizeQuantity;

						file.read(reinterpret_cast<char*>(&prizeNameSize), sizeof(prizeNameSize)); // read the name size

						char* prizeName = new char[prizeNameSize];
						for (int p = 0; p < prizeNameSize; p++) { // read each character into the name
							file.read(reinterpret_cast<char*>(&prizeName[p]), sizeof(char));
						}

						file.read(reinterpret_cast<char*>(&prizeQuantity), sizeof(prizeQuantity)); // read the quantity
						
						std::string prizeNameString = Helper::CharArrayToString(prizeName, prizeNameSize - 1);
						delete[] prizeName;

						Prize* prize = new Prize(prizeNameString, inventoryQuality, prizeQuantity);
						// push back prize to vector
						inventory[o] = prize;
					}
				}
				endFile = true;
			}

		}
		file.close();
	}
}