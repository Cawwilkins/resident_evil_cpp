/**********************************************************************
** File:      Weapon.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Weapon class.
** This class is the parent class that Plank, Chainsaw, and Shotgun
** inherit from. This file contains two accessor functions, Attack,
** Special Attack, and improve weapon which are all to be used by the
** child class to do damage, do a special attack, or to improve the
** weapon's base damage.
**
**
***********************************************************************/


#include <iostream>
#include <string>
#include "Weapon.h"
#include "Hero.h"


using namespace std;


// Weapon - Overloaded constructor
Weapon::Weapon(int damage)
{
  m_damage = damage;
}


// ~Weapon - Virtual Destructor
// Required because child classes exist
Weapon::~Weapon()
{  
}


// Attack
// Basic attack that does base damage
int Weapon::Attack()
{
  cout << "You punch and do " << WEAPON_BASE << " to the enemy." << endl;
  return WEAPON_BASE;
}


// GetDamage
// Returns the damage stat
int Weapon::GetDamage()
{
  return m_damage;
}


// ImproveWeapon
// Increases the base damage by the amount passed
void Weapon::ImproveWeapon(int increase)
{
  m_damage += increase;
}


// SpecialAttack
// Based on a weapon's parameters, returns the damage of a special attack (to be overriden by child class)
int Weapon::SpecialAttack()
{
  return 0;
}


// GetName
// Return's the weapon's name (to be overridden by the child classes)
string Weapon::GetName()
{
  return "null";
}
