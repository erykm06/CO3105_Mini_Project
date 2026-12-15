#include <iostream>
#include <vector>
#include <memory>
#include <utility>
#include <cstdlib>
#include <time.h>
#include "GameEntities.h"
using namespace std;

#define CLS "\033[2J\033[H"

void pause() {
	cout << "Press enter to return." << endl;
	string s;
	getline(cin, s);
}

void draw(const vector<string>& gridLayout, const pair<int,int>& playerInitialPos) {
    
    for(int i=0; i<gridLayout.size();i++) {
        
    }
}

void play() {
    vector<string>gridLayout = {
        "##################.#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#.##################"
    };
    pair<int,int> playerInitialPos = {9,1};
}

void howToPlay() {
    cout << "S00N" << endl;
    pause();
}

void menu() {

	bool running = true;
	while(running) {
		cout << "Part 2 Game" << endl << "\n" << "1 - Play Game" << endl << "2 - How to Play" << endl << "3 - Quit Game" << endl;
		cout << "\n" << "Enter your choice: ";
		
		string choice;
		getline(cin, choice);

		if(choice == "1") play();
		else if(choice == "2") howToPlay();
		else if(choice == "3") running = false;
		else {
			cout << "Invalid Choice!" << endl;
			pause();
		}
	}
}

int main() {

	srand(time(0));
	menu();

}