/**********************************************************************
** File:      Plank.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Plank class.
** This class inherits from Weapon and has overrides SpecialAttack
** with Planks's version. This file also has the accessor function
** GetName() to return its name.
**
**
***********************************************************************/


#include <ctime>
#include <cstdlib>
#include "Weapon.h"
#include "Plank.h"


// Plank - Overloaded Constructor
// Creates a new Plank object
Plank::Plank(int damage)
  :Weapon(damage)
{
}


// SpecialAttack
// Does two attacks of between 1 and its damage stat
int Plank::SpecialAttack()
{
  int attackDamage;                     // Attack damage of plank

  srand(time(NULL));

  // Random damage between 1 and plank's attack stat
  attackDamage = (rand() % GetDamage()+1);
  // Repeats random damage and increments attack damage to represent two separate attacks
  attackDamage += (rand() % GetDamage()+1);
  
  cout << "You bash twice with your plank!" << endl;
  cout << "You do " << attackDamage << " points of damage" << endl;

  return attackDamage;
}


// GetName
// Returns name of the weapon
string Plank::GetName()
{
  return "Plank";
}
