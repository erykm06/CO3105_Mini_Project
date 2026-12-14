#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include <time.h>
#include "GameEntities.h"
using namespace std;

#define CLS "\033[2J\033[H"

void pause() {
	cout << "Press enter to continue..." << endl;
	string s;
	getline(cin, s);
}

void menu() {

	bool running = true;
	while(running) {
		cout << CLS;
		cout << "Part 2 Game" << endl << "1 - Play Game" << endl << "2 - How to Play" << endl << "3 - Quit Game" << endl;
	}
}

int main() {

	srand(time(0));

}