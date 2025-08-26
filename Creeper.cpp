/**********************************************************************
** File:      Creeper.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Creeper class.
** This class inherits from Enemy and overrides Enemy's SpecialAttack
** with Creeper's version.
**
**
***********************************************************************/


#include "Enemy.h"
#include "Creeper.h"


// Creeper - Overloaded Constructor
// Constructs a new Creeper and sets variables
Creeper::Creeper(string name, int health, int damage, string desc)
  :Enemy(name, health, damage, desc)
{
}


// SpecialAttack
// Defines the Creeper's special attack
int Creeper::SpecialAttack()
{
  cout << "A Creeper takes a larger bite out of you!" << endl;
  cout << "You take "<<CREEPER_SPECIAL<<" points of damage" << endl;
  return CREEPER_SPECIAL;
}
