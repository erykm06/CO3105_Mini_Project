#ifndef GAMEENTITIES_H_
#define GAMEENTITIES_H_

#include <iostream>
#include <string>
#include <memory>
#include <map>
using std::string;
using std::unique_ptr;

class Player; // forward declaration so that Object can refer to Player

// ------------------ Object and its subclasses -------------------

class Object {
public:

	// Constructor, specifying the name and the value of an object
	Object(const string& name, int value);

	// Destructor
	virtual ~Object();

	// Return the name of the object
	string getName() const;

	// Return the value of the object
	int getValue() const;

	// Return a string giving details of the object
	string print() const;

	// Use this object on the given player
	virtual void use(Player& player);

	// Add any member functions if needed
	virtual string getType() const = 0;

	virtual bool isConsumed() const;		/*virtual so Player::use doesn't have to check item types, 
											and that new item types just override it*/

	// Add any protected/private member variables if needed
protected:
	string name_;
	int value_;

// Overloaded output stream redirection operator, printing the object to
// the output stream
friend std::ostream& operator<<(std::ostream& os, const Object& o);

// You can also "friend" other classes

};

class Food : public Object {
public:
	// Constructor
	Food(const string& name, int value);

	// Destructor
	~Food();

	// Add any member functions if needed
	string getType() const override;

	//Heals the player, if the heal exceeds the player's max health, health will be set to the max health
	void use(Player& player) override;

	//Returns true after a food item has been 'consumed' so then it's removed from the player's inventory
	bool isConsumed() const override;
	// Add any protected/private member variables if needed

};

class Weapon : public Object {
public:
	// Constructor
	Weapon(const string& name, int value);

	// Destructor
	~Weapon();

	// Add any member functions if needed
	string getType() const override;

	//Equips the weapon, if one is already equipped, it'll be replaced but not removed from the inventory unlike with food
	void use(Player& player) override;
	// Add any protected/private member variables if needed

};

class Armour : public Object {
public:
	// Constructor
	Armour(const string& name, int value);

	// Destructor
	~Armour();

	// Add any member functions if needed
	string getType() const override;

	//Equip armour, replaced by the new one equipped if the player already has armour on
	void use(Player& player) override;
	// Add any protected/private member variables if needed

};

// ----------------- Player and its subclasses --------------------

class Player {
public:

	// Constructor, specifying the name and max health of the player
	Player(const string& name, int maxHealth);

	// Destructor
	virtual ~Player();

	// Return the name of the player
	string getName() const;

	// Return the current health of the player
	int getHealth() const;

	// Return the max health of the player
	int getMaxHealth() const;

	// Return a string giving details of a player
	virtual string print() const;

	// Return a string listing all objects this player owns
	string getInventory() const;

	// Add the object pointed to by the unique pointer to the
	// inventory of objects this player carries.
	// As this is a unique pointer, it has to be "moved" into this
	// function using std::move().
	void pickup(unique_ptr<Object> obj);

	// Use the object with the given name
	bool use(const string& name, Player& player);
	bool use(const string& name);

	// Add any member functions if needed
	//Only fighter, healer (Part 1) and enemy (Part 2) can be created as its abstract
	virtual string getPlayerType() const = 0;

	//These will be only used for checking if player already has a certain weapon / armour equipped for the game in Part 2
	string getWeaponName() const;
	string getArmourName() const;

	bool isDead() const;						/*A check that is used in pickup, use, attack and heal, so I don't have to rewrite
												if health <= 0 everytime in those sections*/

	// Add any protected or private member variables
protected:
	string name_;
	int health_;
	int maxHealth_;

	/*The inventory will take care of freeing these once the player's object / item is removed, 
	so they shouldn't be manually deleted, in player and not fighter as any player can use weapons or armour*/
	Weapon* weapon_ = nullptr;
	Armour* armour_ = nullptr;

	std::map<string, unique_ptr<Object>> inventory_; 	/*Using a map instead of vector for the inventory for part 1 
														as items will be automatically sorted in alphabetical order instead of
														having to implement a lambda function for sorting*/

// Overloaded stream redirection operator, printing the player to
// the given output stream
friend std::ostream& operator<<(std::ostream& os, const Player& p);

// You can "friend" other classes
friend class Food;
friend class Weapon;
friend class Armour;

friend class Fighter; 	//Used for attack function
friend class Healer;	//Used for heal function
};

class Fighter : public Player {
public:
	// Constructor
	Fighter(const string& name, int maxHealth, int attackingPower);

	// Destructor
	~Fighter();

	// Return the attacking power of the player
	int getAttackingPower() const;

	// Attack the specified player, power + weapon value - target's armour = total damage for the attack
	void attack(Player& other);

	// Add any other functions if needed
	string getPlayerType() const override;

	string print() const override;			/*Used to print the weapon for the fighter,
											healers can't attack regardless whether they have 
											a weapon so it won't be printed for them*/

	// Add any protected/private member variables if needed
private:
	int attackingPower_;
};

class Healer : public Player {
public:
	// Constructor
	Healer(const string& name, int maxHealth, int healingPower);

	// Destructor
	~Healer();

	// Return the healing power of the player
	int getHealingPower() const;

	// Heal the specified player, capped to the player's max health
	void heal(Player& other);

	// Add any other functions if needed
	string getPlayerType() const override;

	// Add any protected/private member variables if needed
private:
	int healingPower_;
};

class Enemy : public Fighter {
public:
	//Constructor, bit different to the others as enemies will have their own symbol on the grid to identify them
	Enemy(const string& name, int maxHealth, int attackingPower, char symbol);

	//Destructor
	~Enemy();

	string getPlayerType() const override;

	char getSymbol() const;

private:
	char symbol_;
};

#endif /* GAMEENTITIES_H_ */
