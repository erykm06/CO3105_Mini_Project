# Overview of the game implementation for Part 2

## 1. Initial setup and Menu (Play and Quit Game)

To run the game for part 2 of this project, write ./Game instead of ./main in the terminal making sure you're in the directory with all the files in,
as you would've done for part 1. The menu should show up first.

Upon running the game, the player will be welcomed with a Menu screen, 
where they have 2 choices, 1. to Play the game straight away and 2. to Quit the game. 
If user selects a different key it'll reprompt them to select (1 or 2).

## 2. Game 

Once user selects 1, they'll be taken to a player class selection menu, where they'll have a choice to choose from,
Knight, Archer, or Ninja, each have their strengths and weaknesses, primarily the idea being that less health = more total damage and vice versa.
Each class also has a different starting weapon, but they'll be able to collect and use different ones from chests,
by default, the player you choose only has the starting weapon, they'll be able to find new weapons, armour, and food to heal,
throughout playing the game, via. chests.

After the user selects their character a grid will be printed, showing various things such as, 
the player (^), walls (#), enemies (M,b,B,F), treasure chests (C), empty cells (.), traps and the exit after F.
The aim is to navigate around the grind for loot and to beat the final boss in order to escape the grid (dungeon).




## Design comparison to Week 10 Checkpoint submission:

- PvE template retained, where you control the player and fight the computer
- Advance through stages, the map is one big stage but the player must advance through different types of enemies including
the final boss in order to escape and win the game
- There's a menu but it didn't add the how to play and controls as described below in the potential implementations section.
- Power-ups not implemented specifically but there are multiple items added in order to assist the player in beating the game.
- Also no timed duration to them as it is a turn based game, so it'd be rather a power-up for a no. turns.
- No specific save feature.

##Further potential future implementations:

-How to Play and control menus, not many controls in this game and are already printed once you're in the game, also how to play, this README already
serves as that so didn't find a need to add these for the current state of the game.

-Adding randomness to the game, such as classes having random ranges of stats, enemies and chests spawning on random cells,
critical hits, chances of missing an attack, etc.

Wasn't added due to limited time remaining in the coursework, and there's a lot more complexity involved where for example
new testing and balancing to see what ranges of stats are possible for the game to still be beatable / not too easy (damage can't be too high)

Depending on the randomness, it could go as far as deciding how the entire grid should be laid out so checking that a wall and chest can't be placed on the same cell for example.

-Changing the chest type from a map to a map of vectors in order to allow multiple items to be stored in chests.

-Healer type, already implemented in part 1 so just a case of adding a physical one into the grid.
Decided not to for this version of the game as the healer would likely make it too easy to prep against the final boss.

-Enemy drops in addition to chests, again given the size of the game it wasn't so necessary to provide the player with even more items.

- Ability to save the game, makes more sense had the game included multiple stages / waves of enemies, for example
the grid would be redrawn on the next level, with different enemies and chests, then a save feature would be more necessary.