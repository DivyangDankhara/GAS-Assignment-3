/*
*  FILE          : main.cpp
*  PROJECT       : GAS assignment 2
*  PROGRAMMER    : Divyangbhai Dankhara
*  FIRST VERSION : 2019-02-21
*  DESCRIPTION   : this the gas assignments main.cpp file which contain main loop for the game and this file is also given in the code example in course shell on econestoga in GAS Course.
*
*/
#include <Windows.h>
#include <Windowsx.h>
#include "Graphics.h"
#include "Level1.h"
#include "GameController.h"
#include "Player.h"

#define WM_MBUTTONDBLCLK                0x0209
Graphics* graphics;

/*
Your Mission: Document the following code. What do all these components do?
*/
LRESULT CALLBACK WindowProc(
	HWND hwnd,
	UINT uMsg,
	WPARAM wParam,
	LPARAM lParam )
{
	if (uMsg == WM_DESTROY) { PostQuitMessage(0); return 0; }
	
//BIG CHANGE! We are not Drawing/rendering here! 
// We've moved this down to the message handling loop below

	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// Have you seen a 'main' for a Win32 app before? Please comment this.
int WINAPI wWinMain(
	HINSTANCE hInstance,
	HINSTANCE prevInstance,
	LPWSTR cmd,
	int nCmdShow
)
{
	//Do a bit of reading - What is this Window Class used for? 
	// What are the major parameters below?
	WNDCLASSEX windowclass;
	ZeroMemory(&windowclass, sizeof(WNDCLASSEX));
	windowclass.cbSize = sizeof(WNDCLASSEX);
	windowclass.hbrBackground = (HBRUSH)COLOR_WINDOW;
	windowclass.hInstance = hInstance;
	windowclass.lpfnWndProc = WindowProc;
	windowclass.lpszClassName = "MainWindow";
	windowclass.style = CS_HREDRAW | CS_VREDRAW; //Alert - This is useful here... what does it do?

	RegisterClassEx(&windowclass);


	RECT rect = { 0, 0, 1024, 768 };//Do these numbers look significant to you? What are they?
	AdjustWindowRectEx(&rect, WS_OVERLAPPED, false, WS_EX_OVERLAPPEDWINDOW);

	//Below is another important process to understand... what are we doing?
	//Why is this connected to rect we just defined above?
	HWND windowhandle = CreateWindowEx(WS_EX_OVERLAPPEDWINDOW, "MainWindow", "DirectXShell1", WS_OVERLAPPEDWINDOW, 100, 100, 
		rect.right - rect.left, rect.bottom - rect.top, NULL, NULL, hInstance, 0);
	if (!windowhandle) return -1;

	graphics = new Graphics();
	if (!graphics->Init(windowhandle))
	{
		delete graphics;
		return -1;
	}

	GameLevel::Init(graphics);
	ShowWindow(windowhandle, nCmdShow);
	GameController::LoadInitialLevel(new Level1());

#pragma region GameLoop
	//Below, we have essentially an infinite loop that will keep the window running and will dispatch/show messages
	//As many people will tell you, most Windows you see are just infinite loops waiting for some kind of work-flow or 
	//system-based interuption.

	//Note - Our message handling has changed from the first demo code.
	//Here, we use a PeekMessage to avoid locking the graphics/windoProc
	//when a message has to be dispatched.
	MSG message;
	message.message = WM_NULL; //Do not have this set to WM_QUIT, which has a specific context
	Player p;
	//
	bool gameExplorationSound = false;
	while (message.message != WM_QUIT)
	{

		if (PeekMessage(&message, NULL, 0, 0, PM_REMOVE))
			//This allows us to send a message to the WindowProc IF there is one
			DispatchMessage(&message);
		else
		{
			if (p.gameModeExploration)
			{
				if (!gameExplorationSound)
				{
					PlaySound(NULL, 0, 0);
					PlaySound(TEXT("game.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
					gameExplorationSound = true;
				}
			}

			// here we check the exploration mode is on or not is it is one then we check for the userd keypress so user can select option from the exploration game mode window
			if (p.gameModeExploration)
			{
				if (message.message == WM_KEYDOWN)
				{


					if (GetKeyState(0x31) & 0x8000)     // 0x31  = 1
					{
						// if user press 1 degit button
						p.selectedOption = 1;
						p.gameModeExploration = false;
						gameExplorationSound = false;
						PlaySound(NULL, 0, 0);
						
					}
					else if (GetKeyState(0x32) & 0x8000) // 0x32  = 2
					{
						// if user press 2 degit button
						p.selectedOption = 2;
						p.gameModeExploration = false;
						gameExplorationSound = false;
						PlaySound(NULL, 0, 0);
						
					}
					else if (GetKeyState(0x33) & 0x8000)   // 0x33  = 3
					{
						// if user press 3 degit button
						PostQuitMessage(0);										// exit the the program
					}

				}

			}
			else
			{
				if (message.message == WM_LBUTTONDOWN)
				{
					p.xPos = GET_X_LPARAM(message.lParam); // p is the player class's object which we have creatd
					p.yPos = GET_Y_LPARAM(message.lParam);
				}
			}

			//Update Routine... we've moved the code for handling updates to GameController
			GameController::Update(&p);

			//Render Routine... This is very modular. GameController now handles the rendering
			graphics->BeginDraw();
			GameController::Render();
			graphics->EndDraw();
		}
	}

#pragma endregion
	delete graphics;
	return 0;
}