/**********************************************************************
** File:      Enemy.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Enemy class.
** This class is the parent class that Creeper, Mandarin, and 
** Mannequin inherit from. This file contains accessor and mutator
** functions, Attack, Special Attack, and the overloaded << operator.
** Attack and Special Attack are used by the child class to do damage,
** or do a special attack and overloaded << is for printing the details
** of the specific enemy.
**
**
***********************************************************************/


#include <iostream>
#include <string>
#include "Enemy.h"


using namespace std;


// Enemy - Overloaded Constructor
// Creates a new enemy and populates variables
Enemy::Enemy(string name, int hp, int damage, string desc)
{
  m_name = name;
  m_health = hp;
  m_damage = damage;
  m_desc = desc;
}


// ~Enemy - Destructor
// Virtual destructor for an enemy
Enemy:: ~Enemy()
{
}


// Attack
// Describes basic attack statements for Enemy 
int Enemy::Attack()
{
  cout << m_name << " attacks!" << endl;
  return m_damage;
}


// SpecialAttack
// Special Attack to be overridden by child classes
int Enemy::SpecialAttack()
{
  return 0;
}


// GetName
// Returns enemy name
string Enemy::GetName()
{
  return m_name;
}


// GetHealth
// Returns enemy health (used for battle)
int Enemy::GetHealth()
{
  return m_health;
}


// SetHealth
// Update enemy health (used for battle)
void Enemy::SetHealth(int health)
{
  m_health = health;
}


// GetDamage
// Returns enemy current damage (used for battle)
int Enemy::GetDamage()
{
  return m_damage;
}


// GetDesc
// Returns the description of the enemy (used in Look)
string Enemy::GetDesc()
{
  return m_desc;
}


// Overloaded <<
// Prints the details of an enemy
ostream &operator<< (ostream &output, Enemy &enem)
{
  //outputs the Enemy's Name, Description, and Damge
  output << "Name" <<  enem.GetName() << endl
	 << " Description: " << enem.GetDesc() << endl
	 << " Base Damage: " << enem.GetDamage() << endl;
  return output;
}
