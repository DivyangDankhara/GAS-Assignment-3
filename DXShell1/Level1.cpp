/*
*  FILE          : level1.cpp
*  PROJECT       : GAS assignment 2
*  PROGRAMMER    : Divyangbhai Dankhara
*  FIRST VERSION : 2019-02-21
*  DESCRIPTION   : this file contains all the method body of the level1 class and we got this code from the GAS class as a exmple and starting position for this assignment.
*
*/
#include "GameController.h"
#include "Graphics.h"
#include "Level1.h"
#include "Player.h"
#include <time.h>
#include <string>

const float PI = 3.1415927;			// pi value as the constant.
const int shipArea = 50;
/*
*  FUNCTION      : constructor
*  DESCRIPTION   : this method will get intilize all the data members of the class.
*  PARAMETERS    : none
*  RETURNS       : none
*/

void Level1::Load() 
{
	gameOver = false;
	backgroundSound = false;
	srand(time(0));
	energy = rand() % 300;
	science = 0;
	Speed = 2.0f;
	GameModeExploration = false;
	background = new SpriteSheet(L"SectorBackground.bmp", gfx, 0, 0); //This is where we can specify our file system object!
	p1 = new SpriteSheet(L"Planet1.bmp", gfx);
	p2 = new SpriteSheet(L"Planet2.bmp", gfx);
	p3 = new SpriteSheet(L"Planet3.bmp", gfx);
	s1 = new SpriteSheet(L"ShipBase.bmp", gfx);
	s2 = new SpriteSheet(L"ShipDetail.bmp", gfx);
	enemy = new SpriteSheet(L"EnemyShip.bmp", gfx);
	s1->xPos = s2->xPos = 0.0f;
	s1->yPos = s2->yPos = gfx->GetRenderTarget()->GetSize().height / 2;
	enemy->xPos = gfx->GetRenderTarget()->GetSize().width - 102;
	enemy->yPos = gfx->GetRenderTarget()->GetSize().height / 2;
	startGame = false;
	planetRandom();
}



/*
*  FUNCTION      : Unload
*  DESCRIPTION   :this methode will unload all the imagies from the screen
*  PARAMETERS    : none
*  RETURNS       : none
*/
void Level1::Unload()
{
	delete enemy;
	delete p1;
	delete p2;
	delete p3;
	delete s1;
	delete s2;
	delete background;
}



/*
*  FUNCTION      : Update
*  DESCRIPTION   :this methode will unload all the imagies from the screen
*  PARAMETERS    : player *p : here update function will get the player object where destination data is stored.
*  RETURNS       : none
*/
void Level1::Update(Player *p)
{
	player = p;
	
	if (GameModeExploration == true && p->gameModeExploration==false)
	{
		backgroundSound = false;
		planetRandom();
	}

	GameModeExploration = p->gameModeExploration;
	
	if (!backgroundSound)
	{
		PlaySound(NULL, 0, 0);
		backgroundSound = true;
		int soundtrack = (rand() % 2) + 1;
		
		switch(soundtrack){
		case 1:
			PlaySound(TEXT("War.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
			break;
		case 2:
			PlaySound(TEXT("War3.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
			break;
		}
 	}

	if (player->selectedOption != 0)
	{

		switch (player->selectedOption)
		{
		case 1:
			energy += rand() % 300;
			break;
		case 2:
			science += rand() % 100;
			break;
		}
		player->selectedOption = 0;
	}


	if (CollisionDetationEnemy())
	{
		resetGame(p);
		planetRandom();
		PlaySound(TEXT("explo.wav"), NULL, SND_FILENAME | SND_ASYNC);
		backgroundSound = false;
		Sleep(1500);
		if (energy > 0)
		{
			energy -= 300;
		}
		else
		{
			gameOver = true;
		}
	}

	if (CollisionDetation() && startGame)
	{
		player->gameModeExploration = GameModeExploration = true;
		resetGame(p);
		srand(time(0));


	}

	if (!startGame)
	{
		if (p->xPos != 0 && p->yPos != 0) startGame = true;
	}
	moveAllShips(p);
}




/*
*  FUNCTION      : resetGame
*  DESCRIPTION   : this method is used to move the anime ship
*  PARAMETERS    : Player *p : player object referance to access default parameter
*  RETURNS		 : none
*/
void Level1::moveAllShips(Player *p)
{
	MoveShip(p->xPos, p->yPos, s1);
	MoveShip(p->xPos, p->yPos, s2);
	MoveShip(s1->xPos, s1->yPos, enemy, true); // here we pass true because this is the enamy ship
}





/*
*  FUNCTION      : resetGame
*  DESCRIPTION   : this methode will use to reset the game.
*  PARAMETERS    : Player *p : player object referance to access default parameter
*  RETURNS		 : none
*/
void Level1::resetGame(Player *p)
{
	s1->xPos = s2->xPos = 0.0f;
	s1->yPos = s2->yPos = gfx->GetRenderTarget()->GetSize().height / 2;
	enemy->xPos = gfx->GetRenderTarget()->GetSize().width - 102;
	enemy->yPos = gfx->GetRenderTarget()->GetSize().height / 2;
	startGame = false;
	p->xPos = 0;
	p->yPos = 0;
	s1->rotate = 0;
	s2->rotate = 0;
	enemy->rotate = 0;
}



/*
*  FUNCTION      : Update
*  DESCRIPTION   : this methode will unload all the imagies from the screen
*  PARAMETERS    : int destiX: destinations x position
*					int destiY: destination y position
*					SpriteSheet *ship: ship class.
*					bool enamyship: indentify the this ship is enamy or not
* RETURNS       : none
*/
void Level1::MoveShip(int destiX,int destiY, SpriteSheet *ship , bool enemyship)
{	
	if (startGame)
	{
		float x = ship->xPos;
		float y = ship->yPos;
		bool rotate = false;
		// here we set the new position where we draw next time so we can see that image is moving smoothly
		if (destiX - ship->xPos < Speed && destiX - ship->xPos > 0) { ship->xPos = destiX; }
		else if (ship->xPos > destiX) { ship->xPos -= Speed; rotate = true; }
		else if (ship->xPos < destiX) { ship->xPos += Speed; rotate = true; }

		//
		if (destiY - ship->yPos < Speed && destiY - ship->yPos > 0) { ship->yPos = destiY; }
		else if (ship->yPos > destiY) { ship->yPos -= Speed; rotate = true;		}
		else if (ship->yPos < destiY) { ship->yPos += Speed; rotate = true;		}

	

		
		/* here we are adding enamy ship fast moveing code when it two block away
		if (enemyship)
		{
			if (destiX - ship->xPos < Speed && destiX - ship->xPos > 0) { ship->xPos = destiX; }
			else if (ship->xPos > destiX) { ship->xPos -= Speed; rotate = true; }
			else if (ship->xPos < destiX) { ship->xPos += Speed; rotate = true; }

			//
			if (destiY - ship->yPos < Speed && destiY - ship->yPos > 0) { ship->yPos = destiY; }
			else if (ship->yPos > destiY) { ship->yPos -= Speed; rotate = true; }
			else if (ship->yPos < destiY) { ship->yPos += Speed; rotate = true; }
		}
		*/





		// here we find the angle from ship to destination so we can rotate the image of ship towards destination point.
		if (rotate)
		{		float angle = atan2(destiY - y, destiX - x);
				ship->rotate = (angle * 180 / PI);
		
		} // END rotate*/

	} // end move ship

}




/*
*  FUNCTION      : Render
*  DESCRIPTION   : this methode will rander all the images to the screen
*  PARAMETERS    : none
* RETURNS       : none
*/
void Level1::Render()
{
	if (GameModeExploration)
	{
		gfx->ClearScreen(0.0f, 0.0f, 0.0f);
		ExplorationGameMode();
		

	}
	else
	{


		
		background->Draw(0, 0, false, false);
		s1->Draw(s1->xPos, s1->yPos, true, false, s1->rotate);		// drawing the player shipbase
		s2->Draw(s2->xPos, s2->yPos, true, false, s2->rotate);		// drawing player ship details
		enemy->Draw(enemy->xPos, enemy->yPos, true, true, enemy->rotate);		// drawing enamy ship

		p1->Draw(p1->xPos, p1->yPos, true);
		p2->Draw(p2->xPos, p2->yPos, true);
		p3->Draw(p3->xPos, p3->yPos, true);

		std::wstring strEnergy = L"Energy: " + std::to_wstring(energy);
		gfx->DrawScreenText(strEnergy.c_str(), 0, 30, 200, 20, D2D1::ColorF(1, 0, 0), 20);

		std::wstring strScience = L"Science: " + std::to_wstring(science);
		gfx->DrawScreenText(strScience.c_str(), 0, 70, 200, 20, D2D1::ColorF(0, 0, 1), 20);
	}

}



/*
*  FUNCTION      : ExplorationGameMode
*  DESCRIPTION   : this method is use to print exploration mode game window to show option to user
*  PARAMETERS    : none
* RETURNS       : none
*/
void Level1::ExplorationGameMode()
{
	gfx->DrawRectangle(150, 150, 650, 450);		// drawing 1st ractangle
	gfx->DrawRectangle(150, 150, 650, 200);		// drawing 2st ractangle
	
	gfx->DrawRectangle(170, 170, 200, 160);		// drawing 3st ractangle
	p2->Draw(210, 200, true);

		

	std::wstring strValue(L"PLANETARY SCAN");
	gfx->DrawScreenText(strValue.c_str(), 450, 100, 200, 200, D2D1::ColorF(1, 1, 1), 20);
	
	std::wstring strEnergy = L"Energy: " + std::to_wstring(energy);
	gfx->DrawScreenText(strEnergy.c_str(), 450, 140, 200, 200, D2D1::ColorF(1, 1, 1), 20);

	std::wstring strScience = L"Science: " + std::to_wstring(science);
	gfx->DrawScreenText(strScience.c_str(), 450, 170, 200, 200, D2D1::ColorF(1, 1, 1), 20);

	std::wstring strOrders = L"Orders, Captain?";
	gfx->DrawRectangle(400, 170, 300, 160);
	gfx->DrawScreenText(strOrders.c_str(), 250, 400, 400, 30, D2D1::ColorF(1, 1, 1), 20);
	
	// 1st option
	std::wstring strFirstChoice = L"1. Replenish Energy";
	gfx->DrawRectangle(250, 450, 430, 30);
	gfx->DrawScreenText(strFirstChoice.c_str(), 250, 450, 400, 30, D2D1::ColorF(1, 0, 0), 20);

	//2ns option
	std::wstring strSecondChoice = L"2. Gather Science" ;
	gfx->DrawRectangle(250, 500, 430, 30);
	gfx->DrawScreenText(strSecondChoice.c_str(), 250, 500, 400, 30, D2D1::ColorF(0, 1, 0), 20);

	//3rd option
	std::wstring strThirdChoice = L"3. Leave Orbit ";
	gfx->DrawRectangle(250, 550, 430, 30);
	gfx->DrawScreenText(strThirdChoice.c_str(), 250, 550, 400, 30, D2D1::ColorF(0, 0, 1), 20);

}




/*
*  FUNCTION      : repopSector
*  DESCRIPTION   : this methode will rander all the images to the screen
*  PARAMETERS    : none
* RETURNS       : none
*/
void Level1::planetRandom()
{
	ID2D1RenderTarget *rt = gfx->GetRenderTarget();
	D2D1_SIZE_F SixeOfWindow = rt->GetSize();
	
	srand(time(0));
	for (int i = 0; i < 3; i++)
	{
		int x = 0;
		int y = 0;
		x = (SixeOfWindow.width / 9) *(rand() % 9) + 1;;
		y = (SixeOfWindow.height / 9) * (rand() % 9) + 1;
		switch (i)
		{
		case 0:
			p1->xPos = x;
			p1->yPos = y;
			break;
		case 1:

			p2->xPos = x;
			p2->yPos = y;
			break;
		case 2:
			p3->xPos = x;
			p3->yPos = y;
			break;

		}
	}
	
	
	
	/*planets.clear();
	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			if (rand() % 20 == 0)
			{
				int selPlanet = rand() % 3;
				screenSprite s;
				s.x = (SixeOfWindow.width / 9) * i;
				s.y = (SixeOfWindow.height / 9) * j;
				switch (selPlanet)
				{
				case 0:
					s.ss = p1;
					p1->xPos = (float)s.x;
					p1->yPos = (float)s.y;
					break;
				case 1:
					s.ss = p2;
					p2->xPos = (float)s.x;
					p2->yPos = (float)s.y;
					break;
				case 2:
					s.ss = p3;
					p3->xPos = (float)s.x;
					p3->yPos = (float)s.y;
					break;
				}
				planets.push_back(s);
			}
		}
	}*/
}



bool Level1::CollisionDetationEnemy()
{
	if (((enemy->xPos - shipArea) < s1->xPos) && ((enemy->xPos + shipArea) > s1->xPos) && ((enemy->yPos - shipArea) < s1->yPos) && ((enemy->yPos + shipArea) > s1->yPos))
	{
		return true;
	}

	if (((enemy->xPos + shipArea) > s1->xPos) && ((enemy->xPos - shipArea) < s1->xPos) && ((enemy->yPos + shipArea) > s1->yPos) && ((enemy->yPos - shipArea) < s1->yPos))
	{
		return true;
	}

	if (((enemy->yPos + shipArea) > s1->yPos) && ((enemy->yPos - shipArea) < s1->yPos) && ((enemy->xPos + shipArea) > s1->xPos) && ((enemy->xPos - shipArea) < s1->xPos))
	{
		return true;
	}

	if (((enemy->yPos - shipArea) < s1->yPos) && ((enemy->yPos + shipArea) > s1->yPos) && ((enemy->xPos + shipArea) > s1->xPos) && ((enemy->xPos - shipArea) < s1->xPos))
	{
		return true;
	}
	return false;
}




/*
*  FUNCTION      : CollisionDetation
*  DESCRIPTION   : this method is used to detact the collision between player ship and planets
*  PARAMETERS    : none
* RETURNS       : none
*/
bool Level1::CollisionDetation()
{
	if (((p1->xPos - shipArea) < s1->xPos) && ((p1->xPos + shipArea) > s1->xPos) && ((p1->yPos - shipArea) < s1->yPos) && ((p1->yPos + shipArea) > s1->yPos))
	{
		return true;
	}

	if (((p1->xPos + shipArea) > s1->xPos) && ((p1->xPos - shipArea) < s1->xPos) && ((p1->yPos + shipArea) > s1->yPos) && ((p1->yPos - shipArea) < s1->yPos))
	{
		return true;
	}

	if (((p1->yPos + shipArea) > s1->yPos) && ((p1->yPos - shipArea) < s1->yPos) && ((p1->xPos + shipArea) > s1->xPos) && ((p1->xPos - shipArea) < s1->xPos))
	{
		return true;
	}

	if (((p1->yPos - shipArea) < s1->yPos) && ((p1->yPos + shipArea) > s1->yPos) && ((p1->xPos + shipArea) > s1->xPos) && ((p1->xPos - shipArea) < s1->xPos))
	{
		return true;
	}

	
	// checking the platente 2 has a collision or not
	if (((p2->xPos - shipArea) < s1->xPos) && ((p2->xPos + shipArea) > s1->xPos) && ((p2->yPos - shipArea) < s1->yPos) && ((p2->yPos + shipArea) > s1->yPos))
	{
		return true;
	}

	if (((p2->xPos + shipArea) > s1->xPos) && ((p2->xPos - shipArea) < s1->xPos) && ((p2->yPos + shipArea) > s1->yPos) && ((p2->yPos - shipArea) < s1->yPos))
	{
		return true;
	}

	if (((p2->yPos + shipArea) > s1->yPos) && ((p2->yPos - shipArea) < s1->yPos) && ((p2->xPos + shipArea) > s1->xPos) && ((p2->xPos - shipArea) < s1->xPos))
	{
		return true;
	}

	if (((p2->yPos - shipArea) < s1->yPos) && ((p2->yPos + shipArea) > s1->yPos) && ((p2->xPos + shipArea) > s1->xPos) && ((p2->xPos - shipArea) < s1->xPos))
	{
		return true;
	}
	
	// checking the platente 3 has a collision or not
	if (((p3->xPos - shipArea) < s1->xPos) && ((p3->xPos + shipArea) > s1->xPos) && ((p3->yPos - shipArea) < s1->yPos) && ((p3->yPos + shipArea) > s1->yPos))
	{
		return true;
	}

	if (((p3->xPos + shipArea) > s1->xPos) && ((p3->xPos - shipArea) < s1->xPos) && ((p3->yPos + shipArea) > s1->yPos) && ((p3->yPos - shipArea) < s1->yPos))
	{
		return true;
	}

	if (((p3->yPos + shipArea) > s1->yPos) && ((p3->yPos - shipArea) < s1->yPos) && ((p3->xPos + shipArea) > s1->xPos) && ((p3->xPos - shipArea) < s1->xPos))
	{
		return true;
	}

	if (((p3->yPos - shipArea) < s1->yPos) && ((p3->yPos + shipArea) > s1->yPos) && ((p3->xPos + shipArea) > s1->xPos) && ((p3->xPos - shipArea) < s1->xPos))
	{
		return true;
	}

	return false;
}