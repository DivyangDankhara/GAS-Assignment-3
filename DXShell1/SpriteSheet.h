/*
*  FILE          : SpriteSheet.h
*  PROJECT       : GAS assignment 2
*  PROGRAMMER    : Divyangbhai Dankhara
*  FIRST VERSION : 2019-02-21
*  DESCRIPTION   : this file contains the SpriteSheet class which we use to get the .bmp files and draw it to the game bord on the screen.
*
*/
#pragma once

#include <wincodec.h> //This is the WIC codec header - we need this to decode image files
#include "Graphics.h" //This includes both Windows and D2D libraries
//Remember to add "windowscodecs.lib" to your Linker/Input/AdditionalDependencies

class SpriteSheet
{
	Graphics* gfx; //Reference to the Graphics class
	ID2D1Bitmap* bmp; //This will hold our loaded and converted Bitmap file
public:
	float xPos;
	float yPos;
	float rotate;

	//Constructor
	SpriteSheet(wchar_t* filename, Graphics* gfx, int numRows = 9, int numColumns = 9 );

	//Destructor
	~SpriteSheet();

	//Draw bitmap to the render target
	void Draw(int xPos, int yPos, bool shouldChroma, bool enemyShip = false, float rotation = 0);

};