/***********************************************************************
** File:      Game.cpp
** Project:   CMSC 202 Project 4, Fall 2024
** Author:    Christian Wilkins
** Date:      11/14/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Game class.
** This file contains the constructor, destructor, LoadMap (for reading
** and loading the data file), StartGame (for beginning the game
** loop), HeroCreation (for dynamically creating the hero), Look (to
** see the name and description of an area as well as current enemy), 
** Action (for the main game loop), RandomEnemy (to randomly create an
** enemy), ImproveWeapon (to increase weapon damage based on exp), Move
** (to move to the next area), Attack (to process damage between hero
** and enemy), Stats (to output the heros information), and
** ProcessAttack (to confirm if hero or enemy won the last battle).
**
**
***********************************************************************/


#include "Game.h"


using namespace std;


// Game - Overloaded Constructor
// Constructs Game and initializes variables to defaults
Game::Game(string filename)
{
  m_myHero = nullptr;
  m_curEnemy = nullptr;
  m_filename = filename;
  m_curArea = START_AREA;
}


// ~Game - Destructor
// Deallocates weapons, enemies, hero, and map
Game::~Game()
{
  unsigned int areaDestruc = m_myMap.size();   // Integer to compare iterator to size of m_myMap

  // Deleting m_myHero if it is not already set to nullptr
  if (m_myHero != nullptr)
  {
    delete m_myHero;
    m_myHero = nullptr;
  }

  // Deleting m_curEnemy if it is not already set to nullptr
  if (m_curEnemy != nullptr)
  {
    delete m_curEnemy;
    m_curEnemy = nullptr;
  }

  //Iterate through m_myArea and delete the area at the given index
  for (unsigned int it = 0; it<areaDestruc; it++)
  {
    delete m_myMap[it];
  } 
}


// Name: LoadMap()
// Dynamically creates areas and inserts them into the m_myMap vector.
void Game::LoadMap()
{
  const int INDEX = 0;              // Variable representing index of area index
  const int NAME = 1;               // Variable representing index of area name
  const int DESC = 2;               // Variable representing index of area description
  const int NORTH_ID = 3;           // Variable representing index of northern area ID
  const int EAST_ID = 4;            // Variable representing index of eastern area ID
  const int SOUTH_ID = 5;           // Variable representing index of southern area ID
  const int WEST_ID = 6;            // Variable representing index of western area ID

  string temp;                      // Temp variable for getlined
  int tempIndex;                    // Temp variable to store the index
  string tempName;                  // Temp variable to  store the name
  string tempDesc;                  // Temp variable to store the Description
  int tempNorth;                    // Temp variable to store the North ID
  int tempEast;                     // Temp variable to store the East ID
  int tempSouth;                    // Temp variable to store the South ID
  int tempWest;                     // Temp variable to store the West ID
  
  string temp2;                     // Temp variable to skip the newline
  ifstream areaFile;                // To open the area data file
  int dataIncr = 0;                 // To keep track of what index of data

  //Loading the file
  areaFile.open(m_filename);
  while (getline(areaFile, temp, DELIMITER))
  {

    //Loading and storing the index
    if (dataIncr == INDEX)
    {
      tempIndex = stoi(temp);
      dataIncr++;
    }

    // Loading and storing the area name
    else if (dataIncr == NAME)
    {
      tempName = temp;
      dataIncr++;
    }

    // Loading and storing the description
    else if (dataIncr == DESC)
    {
      tempDesc = temp;
      dataIncr++;
    }

    // Loading and storing the North ID
    else if (dataIncr == NORTH_ID)
    {
      tempNorth = stoi(temp);
      dataIncr++;
    }

    // Loading and storing the East ID
    else if (dataIncr == EAST_ID)
    {
      tempEast = stoi(temp);
      dataIncr++;
    }

    // Loading and storing the South ID
    else if (dataIncr == SOUTH_ID)
    {
      tempSouth = stoi(temp);
      dataIncr++;
    }

    // Loading and storing the West ID
    else if (dataIncr == WEST_ID)
    {
      tempWest = stoi(temp);
      dataIncr++;
  
      // Next delimiter is a newline because this is the last datapoint in the file
      getline(areaFile, temp2, '\n');
      temp2 = "null";

      // Create a new area with the stored information
      Area *newArea = new Area(tempIndex, tempName, tempDesc, tempNorth, tempEast, tempSouth, tempWest);

      // Add area to m_myMap vector
      m_myMap.push_back(newArea);
      dataIncr = 0;
    }
  }
  areaFile.close();
} 


// HeroCreation
// Populates m_myHero and asks name
void Game::HeroCreation()
{
  string heroName;        // User's choice of hero name

  cout << "Hero Name: "; 

  // Intake user's choice of hero name
  getline(cin, heroName, '\n');

  // If blank, default is James
  if (heroName=="")
  {
    heroName = "James";
  }
  
  // Dynamically create hero
  m_myHero = new Hero(heroName, HERO_HEALTH);
}


// Look
// Displays the current area's information and enemy description if one exists
void Game::Look()
{
  // Display area information
  m_myMap[m_curArea]->PrintArea();
  cout << endl;

  // Check if any enemy is allocated and if so, prints their information
  if (m_curEnemy != nullptr)
  {
    cout << m_curEnemy->GetDesc() << endl;
  }
  else
  {
    cout << "It is peaceful here." << endl;
  }
}


// StartGame
// Starts game loop by loading map, creating hero, allocating an enemy, etc.
void Game::StartGame()
{
  LoadMap();
  cout << endl << "Silent Hill 2 Remake" << endl;
  HeroCreation();
  RandomEnemy();
  Look();
  Action();
}


// Action
// Main Game loop that continues until player dies or quits
void Game::Action()
{
  int userAction = 0;             // User's menu choice

  // Enum defining the possible actions the user can make
  enum action{LOOK = 1, MOVE = 2, ATTACK = 3, IMPROVE_WEAP = 4, STATS = 5, QUIT = 6};
  
  // Continue loop until user selects 6 or their health drops to 0
  while (userAction != QUIT && m_myHero->GetHealth()>0)
  {
    cout << "What would you like to do?" << endl;
    cout << "1. Look" << endl;
    cout << "2. Move" << endl;
    cout << "3. Attack Enemy" << endl;
    cout << "4. Improve Weapon" << endl;
    cout << "5. Check Stats" << endl;
    cout << "6. Quit" << endl;
    cin >> userAction;

    // Run Look() if userAction is 1
    if (userAction == LOOK)
    {
      Look();
    }

    // Run Move() if userAction is 2
    else if (userAction == MOVE)
    {
      Move();
    }

    // Run Attack() if userAction is 3
    else if (userAction == ATTACK)
    {
      Attack();
    }

    // Run ImproveWeapon() if userAction is 4
    else if (userAction == IMPROVE_WEAP)
    {
      ImproveWeapon();
    }

    // Run Stats() if userAction is 5
    else if (userAction == STATS)
    {
      Stats();
    }
  }
  cout << "Thank you for playing Silent Hill 2 Remake" << endl;
}


// RandomEnemy
// Populates m_curEnemy or sets to nullptr if nothing
void Game::RandomEnemy()
{
  // Select a random number between 1 and 4 as the enemy
  int randEnemy = rand() % 4+1;      // Variable to represent which enemy will be chosen

  // Enum defining the id of each enemy type
  enum enemys{NONE = 1, CREEPER = 2, MANDARIN = 3, MANNEQUIN = 4};
  
  if (randEnemy == NONE)
  {
    m_curEnemy = nullptr;
  }

  else if (randEnemy == CREEPER)
  {
    m_curEnemy = new Creeper(CREEPER_NAME, CREEPER_HEALTH, CREEPER_DAMAGE, CREEPER_DESC);
  }

  else if (randEnemy == MANDARIN)
  {
    m_curEnemy = new Mandarin(MANDARIN_NAME, MANDARIN_HEALTH, MANDARIN_DAMAGE, MANDARIN_DESC);
  }

  else if (randEnemy == MANNEQUIN)
  {
    m_curEnemy = new Mannequin(MANNEQUIN_NAME, MANNEQUIN_HEALTH, MANNEQUIN_DAMAGE, MANNEQUIN_DESC);
  }
}


// ImproveWeapon
// Improves the weapon by the user's exp
void Game::ImproveWeapon()
{
  int exp;             // Hero's experience points

  // Set exp equal to Hero's current exp
  exp = m_myHero->GetExperience();

  // Run Hero's ImproveWeapon with current exp amount
  m_myHero->ImproveWeapon(exp);
}


// Move
// Can change Hero's location if it is a valid option
void Game::Move()
{
  const int NOT_DIRECTION = -1;       // Value for which user can't move in
  char userChoice = '0';              // User's option of direction
  int valid = NOT_DIRECTION;          // To check whether a value is valid or not

  // Loop until valid is a valid direction
  while (valid == NOT_DIRECTION)
  {
    // Loop for input validation
    while (userChoice != 'n' && userChoice != 'N' && userChoice != 'e' && userChoice != 'E' && userChoice != 's' && userChoice != 'S' && userChoice != 'w' && userChoice != 'W')
    {  
      cout << "Which direction? (N E S W)" << endl;
      cin >> userChoice;
    }

    // Check the given area to see if it is a valid direction in array
    valid = m_myMap[m_curArea]->CheckDirection(userChoice);
    userChoice = '0';
  }
  
  // Change to new area because direction is now valid
  m_curArea = valid;

  // Confirm if enemy is populated or not and make new one
  if (m_curEnemy != nullptr)
  {
    delete m_curEnemy;
    m_curEnemy = nullptr;
  }
  
  RandomEnemy();
  Look();
}


// Attack
// Loop for user and enemy to attack each other until there is one survivor
bool Game::Attack()
{
  const int PUNCH = 1;         // User's punch menu option
  const int WEAPON = 2;        // User's weapon menu option
  const int ENEMY_SPECIAL = 4; // What random has to equal for Enemy special atk
  int userAttack = 0;          // User's attack choice
  int userDamage;              // Damage dealt by user
  int enemyDamage;             // Damage dealt by enemy
  int randAttack;              // Random chance of enemy special attack
  bool alive = true;           // If Hero has more than 0 HP
  bool enemyAlive = true;      // If Enemy has more than 0 HP

  // Input validation for if there is no enemy
  if(m_curEnemy == nullptr)
  {
    cout << "No enemy" << endl;
  }

  // If there is a valid enemy
  else
  {
    // Loop as long as both hero and enemy are alive
    while (m_curEnemy->GetHealth() > 0 && m_myHero->GetHealth() > 0)
    {

      // Input validation for a proper attack choice
      while (userAttack != PUNCH && userAttack != WEAPON)
      {
	cout << "1. Punch Enemy" << endl;
	cout << "2. Use " << m_myHero->GetWeaponName() << endl;
	cin >> userAttack;
      }

      // User chooses to punch
      if (userAttack == PUNCH)
      {
	// Set userDamage to Hero's base attack and reduce enemy health accordingly
	userDamage = m_myHero->Attack();
	m_curEnemy->SetHealth(m_curEnemy->GetHealth()-userDamage);

	// Check which attack enemy will do
	randAttack = rand() % 4+1;
	if (randAttack != ENEMY_SPECIAL)
	{
	  enemyDamage = m_curEnemy->Attack();
	}
	
	else
	{
	  enemyDamage = m_curEnemy->SpecialAttack();
        }

	// Reduce hero health accordingly
        m_myHero->SetHealth(m_myHero->GetHealth()-enemyDamage);

	// Check if Hero still alive, if so print their name and health
	if (m_myHero->GetHealth() > 0)
	{
	  cout << m_myHero->GetName() << " Health: " << m_myHero->GetHealth() << endl;
	}

	// Check if Enemy still alive, if so print their name and health
	if (m_curEnemy->GetHealth() > 0)
	{
	  cout << m_curEnemy->GetName() << ": Health: " << m_curEnemy->GetHealth() << ": Damage: " << enemyDamage << endl;
	}

	// Reset userAttack
	userAttack = 0;
      }

      // If user chose to use their weapon to deal damage
      else
      {
	// Set userDamage to Hero's special attack and reduce enemy health accordingly
        userDamage = m_myHero->SpecialAttack(); 
        m_curEnemy->SetHealth(m_curEnemy->GetHealth()-userDamage);

	// Check which attack enemy will do
	randAttack = rand() % 4+1;
	if (randAttack != ENEMY_SPECIAL)
        {
          enemyDamage = m_curEnemy->Attack();
        }
        else
        {
          enemyDamage = m_curEnemy->SpecialAttack();
        }

	// Reduce Hero Health accordingly
	m_myHero->SetHealth(m_myHero->GetHealth()-enemyDamage);

	// Check if Hero still alive, if so print name and health
	if (m_myHero->GetHealth() > 0)
	{
	  cout << m_myHero->GetName() << " Health: " << m_myHero->GetHealth() << endl;
	}

	// Check if Enemy still alive, if so print name and health
	if (m_curEnemy->GetHealth() > 0)
	{
	  cout << m_curEnemy->GetName() << ": Health: " << m_curEnemy->GetHealth() << ": Damage: " << enemyDamage << endl;
	}

	// Reset userAttack
	userAttack = 0;
      }
    }

    // Set alive to False if Hero has 0 or less hp
    if (m_myHero->GetHealth() <= 0)
    {
      alive = false;
    }

    // Set enemyAlive to False if Enemy has 0 or less hp
    if (m_curEnemy->GetHealth() <= 0)
    {
      enemyAlive = false;
    }

    // Call ProcessAttack to determine the winner and give exp if necessary
    return ProcessAttack(enemyAlive, alive);
  }
  
  return true;
}


// Stats
// Displays the information about the hero (name, health, xp)
void Game::Stats()
{
  // Outputs name and health using overloaded << operator
  cout << *m_myHero;
  cout << "Experience points: " << m_myHero->GetExperience() << endl;
}


// ProcessAttack
// Displays who won and returns a bool value based on if hero is still alive
bool Game::ProcessAttack(bool enemyAlive, bool alive)
{
  // If Hero is alive
  if (alive)
  {
    cout << "You have defeated the " << m_curEnemy->GetName() << "." << endl;
    cout << "You have earned " << EXPERIENCE_WIN << " experience points." << endl;

    // Reset Hero's health
    m_myHero->SetHealth(HERO_HEALTH);

    // Give experience points
    m_myHero->SetExperience(m_myHero->GetExperience()+EXPERIENCE_WIN);
    return true;
  }

  // If both hero and enemy died
  else if (!alive && !enemyAlive)
  {
    cout << "You defeated each other at the same time!" << endl;
  }

  // Hero was killed by enemy
  else
  {
    cout << "You have been defeated. Try again!" << endl;
  }
  
  return false;
}
