/*
*  FILE          : Level1.cpp
*  PROJECT       : GAS assignment 2
*  PROGRAMMER    : Divyangbhai Dankhara
*  FIRST VERSION : 2019-02-21
*  DESCRIPTION   : this file contains the class for the level1 which we use to determine where all the images will be drawn on the screen.
*
*/
#pragma once
#include "GameLevel.h"
#include "Player.h"
#include<list>

struct screenSprite {
	int x;
	int y;
	SpriteSheet* ss;
};




class Level1 : public GameLevel
{
	bool backgroundSound;
	float Speed;
	int energy;
	int science;
	SpriteSheet* background;
	SpriteSheet* p1;	// planet 1
	SpriteSheet* p2;	// planet 2
	SpriteSheet* p3;	// planet 3
	SpriteSheet* s1;	// ship base
	SpriteSheet* s2;	// ship details
	SpriteSheet* enemy;
	bool startGame;
	std::list<screenSprite> planets;
	bool GameModeExploration;
	Player *player;
	bool gameOver;

public:
	void Load() override ;
	void Unload() override;
	void Update(Player *p) override; 
	void Render() override;
	void planetRandom();	
	void Level1::MoveShip(int destiX, int destiY, SpriteSheet *ship, bool enemyship =false);
	bool CollisionDetation();
	void Level1::resetGame(Player *p);
	void Level1::moveAllShips(Player *p);
	void Level1::ExplorationGameMode();
	bool Level1::CollisionDetationEnemy();
};
