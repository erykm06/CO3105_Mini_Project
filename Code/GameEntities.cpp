#include "GameEntities.h"
#include <stdexcept>
#include <chrono>			//Library to use timed durations of some effects that'll be implemented in the game

// -------------------- Object class ----------------------

Object::Object(const string& name, int value) : name_(name), value_(value) {

	if (value <= 0) throw std::invalid_argument("Value cannot be 0 or negative");
}

Object::~Object() {
}

string Object::getName() const {
	return name_;
}

int Object::getValue() const {
	return value_;
}

string Object::print() const {
	return name_+","+' '+"type: "+getType()+","+' '+"value: "+std::to_string(value_);
}

void Object::use(Player& player) {
}

std::ostream& operator<<(std::ostream& os, const Object& o) {
	os << o.print();
	return os;
}

// ------------------- Food class ----------------------

Food::Food(const string& name, int value) : Object(name, value) {
}

Food::~Food() {
	// IMPLEMENT ME

}

string Food::getType() const {
	return "Food";
}

// ------------------- Weapon class ----------------------

Weapon::Weapon(const string& name, int value) : Object(name, value) {
}

Weapon::~Weapon() {
	// IMPLEMENT ME

}

string Weapon::getType() const {
	return "Weapon";
}

// ------------------- Armour class ----------------------

Armour::Armour(const string& name, int value) : Object(name, value) {
	// IMPLEMENT ME

}

Armour::~Armour() {
	// IMPLEMENT ME

}

string Armour::getType() const {
	return "Armour";
}

// ------------------- Player class ----------------------

Player::Player(const string& name, int maxHealth) : name_(name), health_(maxHealth), maxHealth_(maxHealth) {
	
	if (maxHealth <= 0) throw std::invalid_argument("Health cannot be 0 or negative");

}

Player::~Player() {
	// IMPLEMENT ME

}

string Player::getName() const {
	return name_;
}

int Player::getHealth() const {
	return health_;
}

int Player::getMaxHealth() const {
	return maxHealth_;
}

string Player::getInventory() const {
	// IMPLEMENT ME

	return ""; // dummy
}

string Player::print() const {
	string armourName = "none";
	if (armour_ != nullptr) armourName = armour_->getName();

	return "Name: "+name_+"\n"+"Type: "+getPlayerType()+"\n"+"Health: "+std::to_string(health_)+"/"+std::to_string(maxHealth_)+
	"\n"+"Armour in use: "+armourName;
}

std::ostream& operator<<(std::ostream& os, const Player& p) {
	os << p.print();
	return os;
}

void Player::pickup(unique_ptr<Object> p) {
	// IMPLEMENT ME

}

bool Player::use(const string& name, Player& player) {
	// IMPLEMENT ME

	return false; // dummy
}

bool Player::use(const string& name) {
	// This one is done for you
	return use(name, *this); // call the 2-paramater version above
}

string Player::getPlayerType() const {
	return "Player";
}


// ------------------- Fighter class ----------------------

Fighter::Fighter(const string& name, int maxHealth, int attackingPower) : Player(name, maxHealth), attackingPower_(attackingPower) {
	
	if (maxHealth <= 0 && attackingPower <= 0) throw std::invalid_argument("Health and attacking power must be positive.");

}

Fighter::~Fighter() {
	// IMPLEMENT ME

}

int Fighter::getAttackingPower() const {
	return attackingPower_;
}

void Fighter::attack(Player& other) {
	// IMPLEMENT ME

}

string Fighter::getPlayerType() const {
	return "Fighter";
}

string Fighter::print() const {
	string weaponName = "none";
	if (weapon_ != nullptr) weaponName = weapon_->getName();
	return Player::print()+"\n"+"Weapon in use: "+weaponName;
}

// ------------------- Healer class ----------------------

Healer::Healer(const string& name, int maxHealth, int healingPower) : Player(name, maxHealth), healingPower_(healingPower) {
	
	if (maxHealth <= 0 && healingPower <= 0) throw std::invalid_argument("Health and healing power must be positive.");

}

Healer::~Healer() {
	// IMPLEMENT ME

}

int Healer::getHealingPower() const {
	return healingPower_;
}

void Healer::heal(Player& other) {
	// IMPLEMENT ME

}

string Healer::getPlayerType() const {
	return "Healer";
}
