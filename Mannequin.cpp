/**********************************************************************
** File:      Mannequin.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Mannequin class.
** This class inherits from Enemy and overrides Enemy's SpecialAttack
** with Mannequin's version.
**
**
***********************************************************************/


#include "Enemy.h"
#include "Mannequin.h"


// Mannequin - Overloaded Constructor
// Creates a new Mannequin
Mannequin::Mannequin(string name, int health, int damage, string desc)
  :Enemy(name, health, damage, desc)
{
}


// SpecialAttack
// Defines the Mannequin's special attack
int Mannequin::SpecialAttack()
{
  cout << "The mannequin smashes with their kick" << endl;
  cout << "You take " << MANNEQUIN_SPECIAL << " points of damage" << endl;
  return MANNEQUIN_SPECIAL;
}
