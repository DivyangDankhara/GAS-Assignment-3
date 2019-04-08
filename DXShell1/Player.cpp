/*
*  FILE          : Player.cpp
*  PROJECT       : GAS assignment 2
*  PROGRAMMER    : Divyangbhai Dankhara
*  FIRST VERSION : 2019-02-21
*  DESCRIPTION   : this file contains all the method body of the player class, and it assign all the data member of the class in the constructor.
*
*/
#include "Player.h"


/*
*  FUNCTION      : myFirstFunction
*
*  DESCRIPTION   : This function calculates tax on a retail purchase in Ontario.
*
*  PARAMETERS    : double purchaseAmount : untaxed amount
*                  double hstTaxRate     : HST tax rate
*                  double pstTaxRate     : Provincial tax rate
*
*  RETURNS       : double : total tax amount (includes HST and Provincial sales tax)
*                           or a value of -1.00 on error
*/



/*
*  FUNCTION      : constructor
*  DESCRIPTION   : this method will assign the x and y to 0 as initial location.
*  PARAMETERS    : void
*  RETURNS       : none
*/
Player::Player()
{
	xPos = 0;
	yPos = 0;
}



/*
*  FUNCTION      : overloded constructor
*  DESCRIPTION   : this method will get the x and y in parameter and assign it to the class's data member
*  PARAMETERS    : int x: Xposition of the mouse
*					int y: y position of the mouse
*  RETURNS       : none
*/
Player::Player( int x, int y)
{
	xPos = x;
	yPos = y;
}




/*
*  FUNCTION      : distuctor of the player class
*  DESCRIPTION   : this methode will be called when program will close this mthode will release all the memory which is assign it to player object.
*  PARAMETERS    : none.
*  RETURNS       : void
*/
Player::~Player()
{
}
