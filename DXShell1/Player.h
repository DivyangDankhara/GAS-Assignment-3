/*
*  FILE          : Player.h
*  PROJECT       : GAS assignment 2
*  PROGRAMMER    : Divyangbhai Dankhara
*  FIRST VERSION : 2019-02-21
*  DESCRIPTION   : this file contains the class which i made to store the players mouse button click. and pass it to rander function.
*    
*/

#pragma once
class Player 
{
public:
	int xPos; // to store the x value
	int yPos;	// to store y value
	bool gameModeExploration;
	int selectedOption;
	Player();	// constructor of the class
	Player(int x, int y);	// overloded constructor
	~Player();	// destructor for this class.

};