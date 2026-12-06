> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
→   Cursed Prize Machine
  
**What does your program currently do? (1–3 sentences)**   
→  This program is a game where the player collects prizes from a prize machine. The player has a limited pool of money to start the game with, and they use this money to spin the machine up. Each prize is a random rarity, and based upon rarity the prize can be sold for more money.

---
## 🔍 Current Progress Check  
  
**What is working right now?**   
→   The game keeps track of the prizes the player has, and the player can get prizes from the prize machine.
  
**What is NOT working or incomplete?**   
→   The game doesn't deduct money when the player uses it. There is no way to sell the prizes that the player gets from the machine.
  
**What feels confusing or messy in your code?**   
→   There is a lot of repetitive code relating to the inventory system since there are 5 vectors that hold the prizes. (One for each rarity level)

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
→   Shop
  
**What does this feature do?**   
→   Allows the player to sell their prizes to get more money.
  
**Why is this feature important?**   
→  If the player can't get money back they can't continue to play the game after they run out of money.
  
---
### Feature 2  
**Name:**   
→   Trinkets
  
**What does this feature do?**   
→   You can buy trinkets from the shop that increase your odds or change how the game works in some way.
  
**Why is this feature important?**   
→  Adds more dynamic play to the game and makes it more fun. Allows the user to get much better prizes more easier.  
  
---
  
### Feature 3 (optional)  
**Name:**   
→   Colorful text
  
**What does this feature do?**   
→   Prizes could have colorful text that tells the user at first glance what rarity their prize is
  
**Why is this feature important?**   
→   Makes the program prettier for sure but also helps visually impaired users. Also gives better feedback from the game.
  
---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**   
→   I need to make a trinket class to hold all the properties of the trinkets.
  
**Will you modify any existing classes? How?**   
→   I need to modify the inventory vectors to be able act on each one without calling them explicitly each time 5 times in a row. I also need to fully implement the shop class
  
**What data structures will you use (vectors, 2D vectors, etc.)?**   
→   I can change the inventory vectors to be vector pointers and make methods that take in a vector pointer to act on them.
  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. Program starts →   Main Menu a variety of options
2. User chooses →   One of the menus, main two being the Game and the Shop
3. Program responds →   Game distributes prizes and the Shop lets you Sell and Buy things.
4. Loop/next step →   Back to the Main Menu or continue using given menu
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
- Clearer prompts:   
→   Giving better feedback based on the input the user gives
  
- Better error handling:   
→  Using try and catch to handle any extraneous prompts the user will feed in  
  
- Improved menu/navigation:   
→   Creating methods to generalize the most common input prompts
  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
→   Fixing the inventory system because I'll have to go back through the code and rework a lot of things
  
**What is your plan if you get stuck?**   
→   I want to try making a vector of 5 vectors but I can also try making the vectors into vector pointers instead.
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
→   Adding better user feedback
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
→   Having my roommate test my program out and seeing how they interact with it
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
  
- [x]   Rework inventory vectors
- [x]   Create a method to cheat items into the player's inventory
- [x]   Add a shop
- [x]   Make user input method(s)
  
---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [x] Do I know what I’m building this week?   
- [x] Do I know where to start?   
- [x] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> Plan it now… or debug it later.