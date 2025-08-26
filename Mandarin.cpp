/**********************************************************************
** File:      Mandarin.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Mandarin class.
** This class inherits from Enemy and overrides Enemy's SpecialAttack
** with Mandarin's version. 
**
**
***********************************************************************/


#include "Enemy.h"
#include "Mandarin.h"


// Mandarin - Overloaded Constructor
// Creates a new Mandarin and sets variables
Mandarin::Mandarin(string name, int health, int damage, string desc)
  :Enemy(name, health, damage, desc)
{
}


// SpecialAttack
// Defines the Mandarin's special attack
int Mandarin::SpecialAttack()
{
  cout << "A Mandarin hammers you with their large arms!" << endl;
  cout << "You take " << MANDARIN_SPECIAL << " points of damage." << endl;
  return MANDARIN_SPECIAL;
}
