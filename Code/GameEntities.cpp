#include "GameEntities.h"
#include <stdexcept>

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

bool Object::isConsumed() const {
	return false;
}

std::ostream& operator<<(std::ostream& os, const Object& o) {
	os << o.print();
	return os;
}

// ------------------- Food class ----------------------

Food::Food(const string& name, int value) : Object(name, value) {
}

Food::~Food() {
}

string Food::getType() const {
	return "Food";
}

void Food::use(Player& player) {
	player.health_ += value_;
	if (player.health_ > player.maxHealth_) player.health_ = player.maxHealth_;
}

bool Food::isConsumed() const {
	return true;
}

// ------------------- Weapon class ----------------------

Weapon::Weapon(const string& name, int value) : Object(name, value) {
}

Weapon::~Weapon() {
}

string Weapon::getType() const {
	return "Weapon";
}

/*Using a new weapon replaces the one that's currently in use,
or equips the new weapon if it was empty. The old weapon stays in the inventory and can be 
reselected later, so only one weapon can be used at a time.*/
void Weapon::use(Player& player) {
	player.weapon_ = this;
}

// ------------------- Armour class ----------------------

Armour::Armour(const string& name, int value) : Object(name, value) {
}

Armour::~Armour() {
}

string Armour::getType() const {
	return "Armour";
}

//Same logic as already explained in Weapon::use
void Armour::use(Player& player) {
	player.armour_ = this;
}

// ------------------- Player class ----------------------

Player::Player(const string& name, int maxHealth) : name_(name), health_(maxHealth), maxHealth_(maxHealth) {
	
	if (maxHealth <= 0) throw std::invalid_argument("Health cannot be 0 or negative");
}

Player::~Player() {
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
	string inventoryText = "";

	for(const auto& entry : inventory_) {
		if(inventoryText != "") {
			inventoryText += "\n";
		}
		inventoryText += entry.second->print();
	}
	return inventoryText;
}

string Player::print() const {
	string armourName = "none";
	if (armour_ != nullptr) armourName = armour_->getName();

	//Health values need to be converted to strings when printing as they're integers by default so a compiler error shows up
	return "Name: "+name_+"\n"+"Type: "+getPlayerType()+"\n"+"Health: "+std::to_string(health_)+"/"+std::to_string(maxHealth_)+
	"\n"+"Armour in use: "+armourName;
}

std::ostream& operator<<(std::ostream& os, const Player& p) {
	os << p.print();
	return os;
}

void Player::pickup(unique_ptr<Object> p) {
	if (isDead()) throw std::logic_error("Player is already dead!"); 

	string itemName = p->getName();
	inventory_[itemName] = std::move(p);
}

//Finds the specific item in the inventory and once player uses it, it's removed from the inventory
bool Player::use(const string& name, Player& player) {
	if (isDead()) throw std::logic_error("Player is already dead!");

	auto entry = inventory_.find(name);
	if (entry == inventory_.end()) return false;

	entry->second->use(player);
	if (entry->second->isConsumed()) inventory_.erase(entry);

	return true;
}

bool Player::use(const string& name) {
	// This one is done for you
	return use(name, *this); // call the 2-paramater version above
}

bool Player::isDead() const {
	return health_ <= 0;
}

//Again as highlighted in the header file, only will be used for Part 2
string Player::getWeaponName() const {
	if(weapon_ != nullptr) return weapon_->getName();
	else return "none";
}

//return "none" is used because if it were to be empty, then it'd say that an empty weapon / piece of armour has been equipped
string Player::getArmourName() const {
	if(armour_ != nullptr) return armour_->getName();
	else return "none";
}

// ------------------- Fighter class ----------------------

Fighter::Fighter(const string& name, int maxHealth, int attackingPower) : Player(name, maxHealth), attackingPower_(attackingPower) {
	
	if (attackingPower <= 0) throw std::invalid_argument("Attacking power must be positive.");
}

Fighter::~Fighter() {
}

int Fighter::getAttackingPower() const {
	return attackingPower_;
}

void Fighter::attack(Player& other) {
	if (isDead()) throw std::logic_error("Player is already dead!");
	if (other.isDead()) throw std::logic_error("Stop! Stop! "+other.getName()+" is already dead.");

	/*Damage = attacking power + weapon damage value − target's armour value (min. 0), 
	then subtracted from the target's health (min. 0).*/
	int damage = attackingPower_;
	if(weapon_ != nullptr) damage += weapon_->getValue();
	if(other.armour_ != nullptr) damage -= other.armour_->getValue();
	//Stops strong armour actually healing the player when they're attacked.
	if(damage < 0) damage = 0;											

	other.health_ -= damage;
	//If damage received causes the player's health to go below zero, set it to 0 to pass test cases.
	if(other.health_ < 0) other.health_ = 0;							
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
	
	if (healingPower <= 0) throw std::invalid_argument("Healing power must be positive.");
}

Healer::~Healer() {
}

int Healer::getHealingPower() const {
	return healingPower_;
}

void Healer::heal(Player& other) {
	if (isDead()) throw std::logic_error("Player is already dead!");
	if (other.isDead()) throw std::logic_error("Stop! Stop! "+other.getName()+" is already dead.");

	int healingAmount = healingPower_;
	other.health_ += healingAmount;
	
	//If the heal caused the health to exceed the max health, then the health will be set to the max health
	if(other.health_ > other.maxHealth_) other.health_ = other.maxHealth_;
}

string Healer::getPlayerType() const {
	return "Healer";
}

// -------------------- Enemy class ----------------------

Enemy::Enemy(const string& name, int maxHealth, int attackingPower, char symbol) : Fighter(name, maxHealth, attackingPower), symbol_(symbol) {

	//Kept empty as fighter's and player's constructors already have the exceptions for if health and attacking power values aren't correct
}

Enemy::~Enemy() {	
}

string Enemy::getPlayerType() const {
	return "Enemy";
}

//Unlike with the player or chest, there are different symbols for enemies hence a separate member variable and function for returning it
char Enemy::getSymbol() const {
	return symbol_;
}