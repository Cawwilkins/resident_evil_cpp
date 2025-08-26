/**********************************************************************
** File:      Hero.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Hero class.
** This file contains the constructor, destructor, several accessors,
** several mutators, RandomWeapon (to randomly allocate a weapon),
** ImproveWeapon (to increase weapon damage), SpecialAttack (to call
** the weapon's special attack), and the overloaded << operator (for
** outputting the hero's name and HP)
**
**
***********************************************************************/


#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include "Game.h"
#include "Hero.h"
#include "Weapon.h"
#include "Plank.h"
#include "Shotgun.h"
#include "Chainsaw.h"


using namespace std;


// Hero - Overloaded Constructor
// Constructs a new Hero, sets member variables, and calls RandomWeapon to allocate weapon
Hero::Hero(string name, int health)
{
  SetName(name);
  SetHealth(health);
  SetExperience(0);
  RandomWeapon();
}


// ~Hero - Destructor
// Deallocates weapon
Hero::~Hero()
{
  delete m_weapon;
  m_weapon = nullptr;
}


// Attack
// Returns damage from weapon's basic attack
int Hero::Attack()
{
  int attackDamage;          // The damage returned from the basic attack
  attackDamage = m_weapon->GetDamage();
  return attackDamage;
}


// GetName
// Returns the current name
string Hero::GetName()
{
  return m_name;
}


// SetName
// Updates m_name with a new name
void Hero::SetName(string name)
{
  m_name = name;
}


// GetHealth
// Returns the health of the hero
int Hero::GetHealth()
{
  return m_health;
}


// SetHealth
// Updates m_health of the hero
void Hero::SetHealth(int health)
{
  m_health = health;
}


// GetExperience()
// Returns the experience of the hero
int Hero::GetExperience()
{
  return m_experience;
}


// SetExperience
// Sets the Hero's experience
void Hero::SetExperience(int exp)
{
  m_experience = exp;
}


// RandomWeapon
// Creates and dynamically allocates one of three possible weapons
void Hero::RandomWeapon()
{
  int weaponType;           // The integer representing the specific type of weapon
  
  srand(time(NULL));

  // Randomly select integer to represent the weapon
  weaponType = (rand() % 2 + 1);

  // Depending on specific integer, allocate corresponding weapon
  if (weaponType == 2)
  {
    m_weapon = new Chainsaw(WEAPON_BASE);
    cout << "You start with a chainsaw!" << endl;
    cout << endl;
  }
  
  else if (weaponType == 1)
  {
    m_weapon = new Shotgun(WEAPON_BASE);
    cout << "You start with a shotgun!" << endl;
    cout << endl;
  }
  
  else if (weaponType == 0)
  {
    m_weapon = new Plank(WEAPON_BASE);
    cout << "You start with a plank!" << endl;
    cout << endl;
  }
}


// ImproveWeapon
// Improves m_weapon (1 damage for each 3 experience points) by calling the weapon's ImproveWeapon
void Hero::ImproveWeapon(int exp)
{
  int compare = 0;              // Integer for comparing cost of improvement
  int maxImprove = 0;           // Integer for incrementing the number of improvements possible
  int improveChoice = 99;       // User's choice of how much to improve weapon by

  // Setting compare equal to exp so that exp doesn't get changed
  compare = exp;

  // Not enough exp to improve
  if (compare < COST_IMPROVEMENT)
  {
    cout << "You don't have enough money to improve your weapon." << endl;
  }

  else
  {
    // Continue looping until compare is less than or equal to 0
    // So we can find out the maximum number of times the user can improve their weapon
    while (compare - COST_IMPROVEMENT > 0)
    {
      compare = compare - COST_IMPROVEMENT;
      maxImprove = maxImprove + 1;
    }

    // Input validation
    while (improveChoice > maxImprove)
    {
      cout << "How much would you like to improve your weapon? (max " << maxImprove << ")." << endl;
      cin >> improveChoice;
    }

    // Call improve weapon to change the base damage
    m_weapon->ImproveWeapon(improveChoice);
    cout << "You improved your weapon by " << improveChoice << " damage." << endl;
    // Reduce exp to reflect the amount it costed for that level of improvement
    exp = exp - improveChoice*COST_IMPROVEMENT;
    SetExperience(exp);
  }
}


// SpecialAttack
// Calls the weapon's special attack
int Hero::SpecialAttack()
{
  return m_weapon->SpecialAttack();
}


// GetWeaponName
// Returns the name of the weapon (plank, shotgun, or chainsaw)
string Hero::GetWeaponName()
{
  return m_weapon->GetName();
}


// Overloaded <<
// Prints the details of the hero (just name and health)
ostream& operator<<(ostream& output, Hero& myHero)
{
  output << "Name: " << myHero.GetName() << endl << "HP: " << myHero.GetHealth() << endl;
  return output;
}
