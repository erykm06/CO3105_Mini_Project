#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <memory>
#include <utility>
#include <algorithm>
#include <cctype>
#include "GameEntities.h"
using namespace std;

#define CLS "\033[2J\033[H"
//Note to self: In linux test add cls to program to see whether it provides cleaner outputs

//Symbols for the player and hidden loot / hidden enemies that'll be visible on the playable grid.
const char playerSymbol = '^';
const char hiddenSymbol = '?';
const char chestSymbol = 'C';

enum class FightResult {Won, Lost};

void returnMsg() {
	cout << "Press enter to return." << endl;
	string s;
	getline(cin, s);
}

void continueMsg() {
	cout << "Press enter to continue." << endl;
	string s;
	getline(cin, s);
}

void exitMsg() {
	cout << "Press enter to exit." << endl;
	string s;
	getline(cin, s);
}

void draw(const vector<string>& gridLayout, const pair<int,int>& playerPos, const map<pair<int,int>, unique_ptr<Enemy>>& enemies, 
    const set<pair<int, int>>& hiddenCells, const map<pair<int,int>, unique_ptr<Object>>& chest) {
    
    for(int row=0; row<static_cast<int>(gridLayout.size()); row++) {
        for(int col=0; col<static_cast<int>(gridLayout[row].size()); col++) {
            if(row == playerPos.first && col == playerPos.second) cout << playerSymbol;
            else {
                auto enemy = enemies.find({row, col});
                if (enemy != enemies.end()) {
                    if(hiddenCells.count({row, col}) > 0) {
                        cout << hiddenSymbol;
                    }
                    else {
                        cout << enemy->second->getSymbol();
                    }
                }
                else {
                    auto chests = chest.find({row, col});
                    if (chests != chest.end()) {
                        if(hiddenCells.count({row, col}) > 0) {
                            cout << hiddenSymbol;
                        }
                        else {
                            cout << chestSymbol;
                        }
                    }
                    else {
                        cout << gridLayout[row][col];
                    }
                }   
            } 
        }
        cout << endl;
    }
}

void playerMove(const vector<string>& gridLayout, pair<int,int>& playerPos, const string& keyPressed) {
    int newRow = playerPos.first;
    int newCol = playerPos.second;

    if(keyPressed == "w") newRow--;
    else if(keyPressed == "a") newCol--;
    else if(keyPressed == "s") newRow++;
    else if(keyPressed == "d") newCol++;
    else {
        cout << "Invalid Move." << endl;
        returnMsg();
        return;
    }

    if(newRow < 0 || newRow >= static_cast<int>(gridLayout.size()) || newCol < 0 || newCol >= static_cast<int>(gridLayout[newRow].size())) {
        cout << "Can't go that way!" << endl;
        returnMsg();
        return;
    }

    if(gridLayout[newRow][newCol] == '#') {
        cout << "You'd hit the wall... go back" << endl;
        returnMsg();
        return;
    }

    playerPos.first = newRow;
    playerPos.second = newCol;

}


unique_ptr<Fighter> characterBuilder(const string& className, int health, int power, const string& weaponName, int weaponDamage) {

    unique_ptr<Fighter> character = make_unique<Fighter>(className, health, power);
    unique_ptr<Weapon> weapon = make_unique<Weapon>(weaponName, weaponDamage);

    //Adds the initial weapon to the player's inventory and has them equip it just like in Part 1.
    character->pickup(std::move(weapon));
    character->use(weaponName);

    return character;
}

unique_ptr<Fighter> chooseCharacter() {

    vector<unique_ptr<Fighter>> candidates;

    //Making 3 different initial character classes for the user to choose from, each having their own strengths and weaknesses.
    candidates.push_back(characterBuilder("Knight",145,7,"Rusty Sword",6));
    candidates.push_back(characterBuilder("Archer",90,10,"Damaged Bow",8));
    candidates.push_back(characterBuilder("Ninja",45,22,"Blunt Shurikens",13));

    //Menu for character selection after the player chooses to play the game
    cout << "------Choose Your Character------" << endl;
    cout << "\n";

    for(int i=0; i<static_cast<int>(candidates.size()); i++) {
        cout << i+1 << "." << candidates[i]->getName() << endl;
        cout << "\n";
        cout << "Health: " << candidates[i]->getMaxHealth() << endl;
        cout << "Attacking Power: " << candidates[i]->getAttackingPower() << endl;
        cout << "Weapon: " << candidates[i]->getInventory() << endl;
        cout << "\n";
    }

    cout << "FYI: The total damage the character you choose will deal is the Attacking Power + Weapon Value" << endl;
    cout << "i.e., 8 + 22 = 30 total for Ninja" << endl;
    cout << "\n";
    
    string choice;
    bool entryValid = false;

    while(!entryValid) {
        cout << "Choose 1, 2 or 3: " << endl;
        getline(cin, choice);
        if(choice == "1" || choice == "2" || choice == "3") entryValid = true;
        else {
            cout << "Invalid Choice!" << endl;
        }
    }
    return std::move(candidates[stoi(choice)-1]);
}

FightResult fightTurns(Fighter& mainChar, Enemy& enemyChar) {

    cout << "You've stumbled upon the "<<enemyChar.getName()<<"!" << endl;
    cout << "\n";
    while (!mainChar.isDead() && !enemyChar.isDead()) {
        cout << mainChar.getName()+"("+::to_string(mainChar.getHealth())+"/"+::to_string(mainChar.getMaxHealth())+")" << endl;
        cout << "vs" << endl;
        cout << enemyChar.getName()+"("+::to_string(enemyChar.getHealth())+"/"+::to_string(enemyChar.getMaxHealth())+")" << endl;

        //User gets a selection of what to do per turn in combat rather than just automatically exchanging attacks with the enemy
        cout << "1. Attack" << endl;
        cout << "2. Use item / power-up" << endl;
        string choice;
        getline(cin, choice);

        if(choice == "1") {
            mainChar.attack(enemyChar);
            cout << mainChar.getName()+" attacks "+enemyChar.getName()+"!" << endl;
        }
        else if(choice == "2") {
            string inventory = mainChar.getInventory();

            if(inventory.empty()) {
                cout << "You have no items." << endl;
                continueMsg();
                continue;
            }
            cout << inventory << endl;
            cout << "\n";
            cout << "Which item do you want to use?" << endl;
            string itemName;
            getline(cin, itemName);
            
            if(itemName == mainChar.getWeaponName()) {
                cout << mainChar.getWeaponName()+" is already equipped!" << endl;
                continueMsg();
                continue;
            }

            if(itemName == mainChar.getArmourName()) {
                cout << mainChar.getArmourName()+" is already equipped!" << endl;
                continueMsg();
                continue;
            }
            
            if(!mainChar.use(itemName)) {
                cout << "You don't have that item!" << endl;
                continueMsg();
                continue;
            }

            cout << "You used "+itemName+"." << endl;
        }
        else {
            cout << "Invalid choice." << endl;
            returnMsg();
            continue;
        }


        //It's the enemy's turn to attack after the player had their move
        if(!enemyChar.isDead()) {
            enemyChar.attack(mainChar);
            cout << enemyChar.getName()+" attacks back!" << endl;
            continueMsg();
        }
    }

    if (mainChar.isDead()) return FightResult::Lost;
    else return FightResult::Won;
}

void play() {
    bool playing = true;

    unique_ptr<Fighter> mainCharacter = chooseCharacter();

    vector<string>gridLayout = {
        "#################.##",
        "#..............#...#",
        "#####..#####..##..##",
        "##.......###.....#.#",
        "#..###....##....##.#",
        "#.#....#...#...#...#",
        "#..##..##..#.......#",
        "#...######...#######",
        "#..........#.......#",
        "#.##################"
    };

    //The initial player position that'll be drawn on the grid
    pair<int,int> playerPos = {9,1};

    //Exit position, where if player crosses that they win, won't change
    pair<int, int> exitPos = {0,17};

    //The enemy positions that'll be drawn on the grid (later to be randomised)
    map<pair<int,int>, unique_ptr<Enemy>> enemies;
    enemies[{5,1}] = make_unique<Enemy>("Minion",30,3,'M');
    enemies[{8,6}] = make_unique<Enemy>("Minion",45,7,'M');
    enemies[{8,15}] = make_unique<Enemy>("Minion",45,7,'M');
    enemies[{1,3}] = make_unique<Enemy>("Small Brute",85,11,'b');
    enemies[{5,3}] = make_unique<Enemy>("Small Brute",85,11,'b');
    enemies[{6,10}] = make_unique<Enemy>("Small Brute",85,11,'b');
    enemies[{6,16}] = make_unique<Enemy>("Small Brute",85,11,'b');
    enemies[{1,13}] = make_unique<Enemy>("Large Brute",110,13,'B');
    enemies[{4,18}] = make_unique<Enemy>("Large Brute",110,13,'B');
    enemies[{1,17}] = make_unique<Enemy>("Final Boss",240,20,'F');

    //The positions of chests, that'll contain loot and or power-ups (later will be randomised)
    map<pair<int, int>, unique_ptr<Object>> chest;
    chest[{7,3}] = make_unique<Food>("Apple",30);
    chest[{3,3}] = make_unique<Weapon>("Dagger",18);
    chest[{8,18}] = make_unique<Armour>("Spear",18);
    chest[{1,1}] = make_unique<Armour>("Chainmail Vest",4);
    chest[{4,12}] = make_unique<Food>("Protein Bar",50);
    chest[{5,16}] = make_unique<Food>("Noodle Soup",70);
    chest[{3,18}] = make_unique<Weapon>("Katana",30);
    chest[{1,14}] = make_unique<Armour>("Iron Plates",9);




    //The positions of hidden items, can be enemies or chests (later will be randomised)
    set<pair<int, int>> hiddenCells;
    //hiddenCells.insert({7,3});
    //hiddenCells.insert({8,7});

    //Main game loop
    while(playing) {
        draw(gridLayout, playerPos, enemies, hiddenCells, chest);
        cout << "Move (W/A/S/D), P to print current player stats or press Q to Quit" << endl;
        string keyPressed;
        getline(cin, keyPressed);

        transform(keyPressed.begin(), keyPressed.end(), keyPressed.begin(), ::tolower); //convert input to lowercase so for example 'W' and 'w' both work

        //pressing q quits the game while the player is already in the game on the grid
        if(keyPressed == "q") playing = false;

        /*pressing p will print out the current player stats for convenience, such as their current health, and inventory
        using the << operator overloaded from part 1 to print out the information*/
        else if(keyPressed == "p") {
            cout << *mainCharacter << endl;
            cout << "Inventory: " << endl << mainCharacter->getInventory() << endl;
            continueMsg();
        }

        else {
            //So while the user hasn't quit the game the things below will be what happens during the playthrough.
            playerMove(gridLayout, playerPos, keyPressed);
            if(playerPos == exitPos) {
                cout << "You won!" << endl;
                exitMsg();
                playing = false;
            }
            auto enemyFound = enemies.find(playerPos);
            //If an enemy is found, there's a fight between the player and enemy, and either player wins or loses the fight
            if(enemyFound != enemies.end()) {
                FightResult result = fightTurns(*mainCharacter, *enemyFound->second);

                if (result == FightResult::Won) {
                    cout << "You defeated the "+enemyFound->second->getName()+"!" << endl;
                    enemies.erase(enemyFound);
                    continueMsg();
                }
                else {
                    cout << "Game over!" << endl;
                    exitMsg();
                    playing = false;
                }
            }

            auto chestFound = chest.find(playerPos);
            /*If a chest is found, the name of the item will be retrieved, and the player will pick the item up, 
            and the chest symbol / hidden symbol will be removed from the grid*/
            if(chestFound != chest.end()) {
                string itemName = chestFound->second->getName();
                mainCharacter->pickup(::move(chestFound->second));
                chest.erase(chestFound);
                cout << "You found a "+itemName+"!" << endl;
                continueMsg();
            }
        }
    }


}
void menu() {

	bool running = true;
	while(running) {
		cout << "Dungeon Escape" << endl << "\n" << "1 - Play Game" << endl << "2 - Quit Game" << endl;
		cout << "\n" << "Enter your choice (1 to Play, 2 to Quit): ";
		
		string choice;
		getline(cin, choice);

		if(choice == "1") play();
		else if(choice == "2") running = false;
		else {
			cout << "Invalid Choice!" << endl;
			returnMsg();
		}
	}
}

int main() {
	menu();
}