/**********************************************************************
** File:      Chainsaw.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Chainsaw class.
** This class inherits from Weapon and overrides SpecialAttack
** with Chainsaw's version. This file also has the accessor function
** GetName() to return its name.
**
**
***********************************************************************/


#include "Weapon.h"
#include "Chainsaw.h"
#include <cstdlib>
#include <ctime>


// Chainsaw - Overloaded Constructor
// Constructs a new Chainsaw object
Chainsaw::Chainsaw(int damage)
  :Weapon(damage)
{
}


// SpecialAttack
// Does an attack dealing damage between 2.5x and .5x its attack damage
int Chainsaw::SpecialAttack()
{
  const float attackMultiplierMax = 2.5;            // Max multiplier for the attack
  const float attackMultiplierMin = .5;             // Minimum multiplier for the attack
  int attackDamage = GetDamage();                   // Base attack stat
  int attackMax = attackDamage*attackMultiplierMax; // Maximum attack damage
  int attackMin = attackDamage*attackMultiplierMin; // Minimum attack damage

  srand(time(NULL));

  // Random damage between the min and max possible
  attackDamage = (rand() % (attackMax + 1 - attackMin))+attackMin;
  cout << "Your chainsaw shreds the enemy!" << endl;
  cout << "You do " << attackDamage << " points of damage" << endl;
  return attackDamage;
}
  
  
// GetName
// Returns the name of the weapon
string Chainsaw::GetName()
{
  return "Chainsaw";
}
