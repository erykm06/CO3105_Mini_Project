#What the game is and how to play it (completed after custom game implementation)

## Initial ideas of what game will feature
- Power-up system where specific items will affect things such as, temporarily boost player health, increase damage for a set amount of time, these will expire after a brief moment to balance the game and not make it too OP.

- Sort of progression where player will face stronger enemies, sort of a round / wave / level system, until they reach the end where they fight the final boss, rather than it being player vs player, (could implement both if there's enough time and have the 2 modes in the menu)

- A brief menu screen, (ASCII text based) where user can select what they want to do, i.e., Play, How to play, option (although doubt anything would be there for such a simple game), and Quit.

- Attacks in the game work with a sort of energy / mana refill system, where over time player and monster have their energy refilled so they can play a multitude of different attacks
--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

# Overview of the game implementation for Part 2

## Design changes since Week 10 Checkpoint submission

## 1. Initial setup and Menu (Play, How to Play and Quit Game)

To run the game for part 2 of this project, write ./Game instead of ./main in the terminal as you would've done for part 1. The menu should show up and run.

Upon running the game, the player will be welcomed with a Menu screen, 
where they have 3 choices, 1. to Play the game straight away, 2. read up on what the game is and how it's played, 
3. to Quit the game. Depending on which key the user enters (1-3) it'll take them to that section, 
if user selects a different key it'll reprompt them to select (1-3).

## 2. Game 

Once user selects 1, they'll be taken to a player class selection menu, where they'll have a choice,
Knight, Archer, or Ninja, each have their strengths and weaknesses, primarily the idea being that less health = more total damage and vice versa.
Each class also has a different starting weapon, which will affect what weapons they'll be able to find and use from chests,
and what potential power-ups they'll be able to use, e.g, (full idea to be finalised later).


After the user selects their character a grid will be printed, showing various things such as, 
the player (^), walls (#), enemies, treasure chests, empty cells, traps, and the exit.
The aim is to evade the traps, and beat all the enemies before the player is finally able to escape the grid maze.


