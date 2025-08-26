/**********************************************************************
** File:      Shotgun.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Shotgun class.
** This class inherits from Weapon and  overrides SpecialAttack
** with Shotgun's version. This file also has the accessor function
** GetName() to return its name.
**
**
***********************************************************************/


#include <cstdlib>
#include <ctime>
#include "Weapon.h"
#include "Shotgun.h"


// Shotgun - Overloaded Constructor
// Constructs a new Shotgun object
Shotgun::Shotgun(int damage)
  :Weapon(damage)
{
}


// SpecialAttack
// Special attack for Shotgun that deals two attacks with damage up to its base damage
int Shotgun::SpecialAttack()
{
  int attackDamage = GetDamage();         // Attack stat of the weapon
  
  srand(time(NULL));

  // Random damage from 1 to its attack stat
  attackDamage = (rand() % attackDamage+1);

  // Deals two "shots"
  attackDamage = attackDamage*2;
  cout << "You fire both barrels of the shotgun!" << endl;
  cout << "You do " << attackDamage << " points of damage" << endl;
  return attackDamage;
}


// GetName
// Returns the name of the weapon
string Shotgun::GetName()
{
  return "Shotgun";
}
