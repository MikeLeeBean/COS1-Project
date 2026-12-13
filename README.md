## Cursed Prize Machine
This is a C++ console game where the player collects various prizes and is able to make money by selling them. There are a variety of prizes ranging from Trash, to Unique and each rarity level is worth even more than the last rarity.

## Main Menu
The main menu allows the player to either hop right into the game, go to the shop, or display the prizes they have. The player can also access the cheat menu from here.

## Game
The player must enter 10 of their money to spin up the machine. The player starts with 100 money and a default prize in their inventory to sell in case they run out of money.

## Shop
The player can sell all of their prizes here to get more money to continue the endless vicious cycle of gambling for prizes.

## Cheat
The player can create new prizes or simply give themselves any of the default prizes from the prize pool.

## Project Stand Ups
Week 1:
	This last week I got the basics of my game fleshed out. Currently the player is able to dispense several random objects that each have their own rarity. I added a luck variable so that when the player keeps getting junk their odds of getting something better increases the next time they play the game. I made the silly mistake of deleting 'pragma once' on a few of my headers without knowing what it does. The compiler threw me all sorts of errors. It was an easy fix once I knew what the issue was. I learned you can use system commands with iostream. For instance ‘system(“cls”)’ clears the console window and ‘system(“pause”)’ pauses the program until the user presses a key. The latter was useful when displaying information like the prizes in the prize pool. Next week I want to properly include a Pawn Shop mechanic. I already have some of the base code down I just need to implement it fully.
	
Week 2:
	This week I finished implementing the Shop. The player can now sell all of their prizes that they win at the shop to continue gambling in the prize machine. I added input validation as well. Since all the menu's use a numbered list system I made a general method for handling all of the menus that just takes in a vector of strings (options), prints them out in a numbered list, and then gets the user's input and handles exceptions. I also made a method for getting a string from the user which mostly is used at the start of the game when they input their name. I couldn't figure out how to make a vector of vectors so I just turned the inventory vectors into pointers and made methods to handle them. I think this is a much more elegant approach anyways. Next week I want to make the menu's look nicer and implement some artifacts for the user to improve their odds.
Week 3:
	This week I fixed several bugs and refactored much of the program. As far as bugs are concerned I fixed a bug regarding the shop and fixed many visual bugs with the menus. Refactoring the menus fixed the visual bugs. Before having a mess of code made fixing the issues harder and now there is a standard process for formatting and writing stuff to the console. I didn't get around to implementing artifacts or colors for the text but I made it pretty easy for myself to include that next week or in the future. Lastly I worked out my memory management and fixed lots of leaks. One issue I ran into was that I was dumping the logs before the program ended and the destructors were called, so that left me scratching my head for a while but it was a simple fix.











