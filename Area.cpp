/**********************************************************************
** File:      Area.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Area class.
** This file contains the constructor, several accessors,
** CheckDirection (for confirming if a direction is valid or not),
** and PrintArea (for outputing which directions are able to be
** traversed.
**
**
***********************************************************************/


#include <iostream>
#include <string>
#include "Area.h"


using namespace std;


// Area = Overloaded Constructor
// Constructs a new area, sets member variables, and populates m_direction
Area::Area(int id, string name, string desc, int idNorth, int idEast, int idSouth, int idWest)
{
  m_ID = id;
  m_name = name;
  m_desc = desc;
  m_direction[N] = idNorth;
  m_direction[E] = idEast;
  m_direction[S] = idSouth;
  m_direction[W] = idWest;
}


// GetName
// Returns area name as string
string Area::GetName()
{
  return m_name;
}


// Name: GetID
// Returns area id as int
int Area::GetID()
{
  return m_ID;
}


// Name: GetDesc
// Returns area desc as string
string Area::GetDesc()
{
  return m_desc;
}


// CheckDirection
// Confirms whether a given area is able to be traveled or not 
int Area::CheckDirection(char myDirection)
{
  const int NON_DIRECTION = -1;   // Value representing area that can't be moved to
    
  // Switch statement to check which direction in enum direction matches with myDirection
  switch(myDirection)
  {
    
  case 'N':
  case 'n':
    // Use value from Enum as the index in m_direction to check the value at that index 
    // If the value is anything but -1, return that value (because it is a location)
    if (m_direction[N] == NON_DIRECTION)
    {
      return NON_DIRECTION;
    }
    else
    {
      return m_direction[N];
    }
    break;
    
  case 'E':
  case 'e':
    // Same as above
    if (m_direction[E] == NON_DIRECTION)
    {
      return NON_DIRECTION;
    }
    else
    {
      return m_direction[E];
    }
    break;
    
  case 'S':
  case 's':
    // Same as above
    if (m_direction[S] == NON_DIRECTION)
    {
      return NON_DIRECTION;
    }
    else
    {
      return m_direction[S];
    }
    break;
    
  case 'W':
  case 'w':
    // Same as above
    if (m_direction[W] == NON_DIRECTION)
    {
      return NON_DIRECTION;
    }
    else
    {
      return m_direction[W];
    }
    break;
  }

  // If nothing triggered, return -1 to be safe
  return NON_DIRECTION;
} 
  

// PrintArea
// Outputs the area name, area desc, then possible exits
void Area::PrintArea()
{
  const int NUM_DIRECTIONS = 4;     // Number of existing directions (and elems in m_direction)
  const int NON_DIRECTION = -1;     // Value representing direction that can't be moved
  
  // Print name and description on separate lines
  cout << endl << m_name << endl << m_desc << endl << "Possible Exits: ";

  // Loop through all four direcitons
  for (int i = 0; i < NUM_DIRECTIONS; i++)
  {
    
    // Only check the locations that are valid
    if (m_direction[i] != NON_DIRECTION)
    {
      
      // For every valid location in m_direction, print corresponding direction
      switch(i)
      {
      case N:
	cout << "N ";
	break;
      case E:
	cout << "E ";
	break;
      case S:
	cout << "S ";
	break;
      case W:
	cout << "W ";
	break;
      }
    }
  }
}

