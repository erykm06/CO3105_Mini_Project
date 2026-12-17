#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <memory>
#include <utility>
#include <algorithm>
#include <cctype>
#include <random>
#include "GameEntities.h"
using namespace std;

//Clearing the screen to make the gameplay smoother on the terminal
#define CLS "\033[2J\033[H";

//Symbols for the player and hidden loot / hidden enemies that'll be visible on the playable grid.
const char playerSymbol = '^';
const char hiddenSymbol = '.';
const char chestSymbol = 'C';

/*Random function so that stats such as player health and enemy damage aren't the exact same hardcoded into each run,
as it's a uniform distribution, all the values within the range are as equally likely to be generated*/
int randomRange(int low, int high) {
    static mt19937 engine(random_device{}());
    uniform_int_distribution<int> dist(low, high);
    return dist(engine);
}

//A fight in this game can only result in a win or loss
enum class FightResult {Won, Lost};

//Functions for slightly different confirmation messages depending on the situation, originally was just returnMsg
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

//Draw function that prints enemies, chests, and potentially some of the enemies and chests becoming hidden ('.') over the grid
void draw(const vector<string>& gridLayout, const pair<int,int>& playerPos, const map<pair<int,int>, unique_ptr<Enemy>>& enemies, 
    const set<pair<int, int>>& hiddenCells, const map<pair<int,int>, unique_ptr<Object>>& chest) {
    
    //Goes through the entire grid and draws each entity based on the positions they were declared in, in play()
    for(int row=0; row<static_cast<int>(gridLayout.size()); row++) {
        for(int col=0; col<static_cast<int>(gridLayout[row].size()); col++) {
            if(row == playerPos.first && col == playerPos.second) cout << playerSymbol;
            else {
                auto enemy = enemies.find({row, col});
                if (enemy != enemies.end()) {
                    //If a hidden cell was declared in the same position as an enemy, it'll draw the hidden cell over the enemy symbol
                    if(hiddenCells.count({row, col}) > 0) {
                        cout << hiddenSymbol;
                    }
                    else {
                        cout << enemy->second->getSymbol();
                    }
                }
                else {
                    auto chests = chest.find({row, col});
                    if (chests != chest.end()) cout << chestSymbol;
                    else {
                        cout << gridLayout[row][col];
                    }
                }   
            } 
        }
        //Retain the shape of the grid, without this after the elements were drawn, the grid wasn't uniform on the sides
        cout << endl;
    }
}

//Function that handles player movement within the game using wasd keys, also handles the capitalisation using the transform function in the play function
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

    //Below are out of bounds checks, for cases that player either would hit a wall or at the start, move backwards from the entry position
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

//Function that builds each playable character in the game, they have a weapon by default, the armour is accessible later from chest loot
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
    candidates.push_back(characterBuilder("Knight",randomRange(140,150),7,"Rusty Sword",randomRange(5,7)));
    candidates.push_back(characterBuilder("Archer",randomRange(95,105),10,"Damaged Bow",randomRange(7,9)));
    candidates.push_back(characterBuilder("Ninja",randomRange(53,60),22,"Blunt Shurikens",randomRange(11,15)));

    //Menu for character selection after the player chooses to play the game
    cout << CLS;
    cout << "------Choose Your Character------" << endl;
    cout << "\n";

    //Prints all relevant info about each class of player to choose from
    for(int i=0; i<static_cast<int>(candidates.size()); i++) {
        cout << i+1 << "." << candidates[i]->getName() << endl;
        cout << "\n";
        cout << "Health: " << candidates[i]->getMaxHealth() << endl;
        cout << "Attacking Power: " << candidates[i]->getAttackingPower() << endl;
        cout << "Weapon: " << candidates[i]->getInventory() << endl;
        cout << "\n";
    }

    cout << "FYI: Total damage per hit = attacking power + weapon damage value" << endl;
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
    /*Whichever character the player chose is passed back to play, with the inputted string converted to integer,
    and choice being -1 as the entries in the vector range from 0-2, actual choice was 1-3*/
    return std::move(candidates[stoi(choice)-1]);
}

//Function to handle all the logic once player goes on a cell that has an enemy on it which initiates the fight
FightResult fightTurns(Fighter& mainChar, Enemy& enemyChar) {

    cout << "You've stumbled upon the "<<enemyChar.getName()<<"!" << endl;
    continueMsg();
    //Print a head to head matchup that contains the health of both the player and enemy, value is updated and printed every turn
    while (!mainChar.isDead() && !enemyChar.isDead()) {
        cout << CLS;
        cout << mainChar.getName()+"("+::to_string(mainChar.getHealth())+"/"+::to_string(mainChar.getMaxHealth())+")" << endl;
        cout << "vs" << endl;
        cout << enemyChar.getName()+"("+::to_string(enemyChar.getHealth())+"/"+::to_string(enemyChar.getMaxHealth())+")" << endl;

        //User gets a selection of what to do per turn in combat rather than just automatically exchanging attacks with the enemy
        cout << "1. Attack" << endl;
        cout << "2. Swap gear / eat food (Hint: Make sure to equip armour here as it won't be auto equipped)" << endl;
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
            
            /*Check if the weapon that was inputted by the user to use is already equipped or not, 
            so that user can't accidentally say they want to use an item that's already equipped which would lose them a turn 
            and lose health*/ 
            if(itemName == mainChar.getWeaponName()) {
                cout << mainChar.getWeaponName()+" is already equipped!" << endl;
                continueMsg();
                continue;
            }
            
            //Same as the weapon equipped check above but for armour
            if(itemName == mainChar.getArmourName()) {
                cout << mainChar.getArmourName()+" is already equipped!" << endl;
                continueMsg();
                continue;
            }
            
            //If user inputted an item that's not in their inventory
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

    //Grid layout for the game, won't change and it'll only have characters such as enemies and chests printed on top of the empty cells
    vector<string>gridLayout = {
        "#################.##",
        "#..............#...#",
        "#####..######.##..##",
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

    //The enemy positions that'll be drawn on the grid
    map<pair<int,int>, unique_ptr<Enemy>> enemies;
    enemies[{5,1}] = make_unique<Enemy>("Minion",randomRange(25,35),randomRange(2,5),'M');
    enemies[{8,6}] = make_unique<Enemy>("Minion",randomRange(35,50),randomRange(5,9),'M');
    enemies[{8,15}] = make_unique<Enemy>("Minion",randomRange(35,50),randomRange(5,9),'M');

    enemies[{1,3}] = make_unique<Enemy>("Small Brute",randomRange(80,95),randomRange(10,13),'b');
    enemies[{5,4}] = make_unique<Enemy>("Small Brute",randomRange(80,90),randomRange(11,13),'b');
    enemies[{6,10}] = make_unique<Enemy>("Small Brute",randomRange(70,80),randomRange(9,12),'b');
    enemies[{6,16}] = make_unique<Enemy>("Small Brute",randomRange(75,85),randomRange(11,13),'b');

    enemies[{1,13}] = make_unique<Enemy>("Large Brute",randomRange(100,125),randomRange(13,15),'B');
    enemies[{4,18}] = make_unique<Enemy>("Large Brute",randomRange(100,125),randomRange(13,15),'B');
    enemies[{3,16}] = make_unique<Enemy>("Large Brute",randomRange(115,130),randomRange(15,17),'B');

    enemies[{1,17}] = make_unique<Enemy>("Final Boss",randomRange(370,390),randomRange(29,31),'F');

    //The positions of chests, that'll contain loot
    map<pair<int, int>, unique_ptr<Object>> chest;
    chest[{7,3}] = make_unique<Food>("Apple",randomRange(35,45));
    chest[{3,3}] = make_unique<Weapon>("Dagger",randomRange(11,13));
    chest[{8,18}] = make_unique<Weapon>("Spear",randomRange(11,13));
    chest[{1,1}] = make_unique<Armour>("Chainmail Vest",4);
    chest[{4,12}] = make_unique<Food>("Protein Bar",randomRange(55,75));
    chest[{5,16}] = make_unique<Food>("Noodle Soup",randomRange(75,95));
    chest[{1,14}] = make_unique<Weapon>("Katana",randomRange(32,36));
    chest[{3,18}] = make_unique<Armour>("Iron Plates",14);
    chest[{5,3}] = make_unique<Food>("Shawarma",randomRange(50,70));
    chest[{2,17}] = make_unique<Food>("Meatballs",randomRange(50,70));

    //The positions of hidden enemies
    set<pair<int, int>> hiddenCells;
    hiddenCells.insert({5,4});
    hiddenCells.insert({4,18});
    hiddenCells.insert({8,15});

    //Main game loop
    while(playing) {
        cout << CLS;
        draw(gridLayout, playerPos, enemies, hiddenCells, chest);
        cout << "Move (W/A/S/D), P to print current player stats or press Q to Quit" << endl;
        string keyPressed;
        getline(cin, keyPressed);

        //convert input to lowercase so for example 'W' and 'w' both work
        transform(keyPressed.begin(), keyPressed.end(), keyPressed.begin(), ::tolower); 

        //pressing q quits the game while the player is already in the game on the grid
        if(keyPressed == "q") playing = false;

        /*pressing p will print out the current player stats for convenience, such as their current health, and inventory
        using the << operator overloaded from part 1 to print out the information*/
        else if(keyPressed == "p") {
            cout << CLS;
            cout << *mainCharacter << endl;
            cout << "Inventory: " << endl << mainCharacter->getInventory() << endl;
            continueMsg();
        }

        else {
            //So while the user hasn't quit the game the things below will be what happens during the playthrough.
            playerMove(gridLayout, playerPos, keyPressed);
            if(playerPos == exitPos) {
                cout << CLS;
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
                    //The enemy is removed from the grid after it has been defeated and replaced with a '.' by default
                    enemies.erase(enemyFound);
                    continueMsg();
                }
                else {
                    cout << CLS;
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
                //Same as with the enemy, after player has looted the chest, it's also removed from the grid
                chest.erase(chestFound);
                cout << "You found: "+itemName+"!" << endl;
                continueMsg();
            }
        }
    }
}

void menu() {

	bool running = true;
	while(running) {
        //Title + menu screen with option selection
        cout << CLS;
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