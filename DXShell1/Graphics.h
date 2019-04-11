#pragma once
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "Dwrite.lib")
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "d2d1.lib")

#include<Windows.h>
#include <d2d1_1.h>
#include <d2d1.h>
#include <d3d11_1.h>
#include <d2d1effects.h>
#include <d2d1effects_2.h>
#include <d2d1effecthelpers.h>

class Graphics
{
	//Below, these are all COM interfaces we're using to create D2D resources.
	//We release them as part of the ~Graphics deconstructor... or bad things can happen
	ID2D1Factory* factory; //The factory allows us to create many other types of D2D resources
	ID2D1HwndRenderTarget* rendertarget; //this is typically an area in our GPU memory.. like a back buffer 
	ID2D1SolidColorBrush* brush; //Note this COM interface! Remember to release it!
	IDWriteFactory *m_pDWriteFactory;
	IDWriteTextFormat *m_pTextFormat;


public:
	Graphics();

	~Graphics();

	bool Init(HWND windowHandle);

	ID2D1RenderTarget* GetRenderTarget()
	{
		return rendertarget;
	}

	ID2D1DeviceContext* GetDeviceContext()
	{
		ID2D1DeviceContext *rtDC;
		rendertarget->QueryInterface(&rtDC);
		return rtDC;
	}

	void BeginDraw() { rendertarget->BeginDraw(); }
	void EndDraw() { rendertarget->EndDraw(); }

	void ClearScreen(float r, float g, float b);
	void DrawCircle(float c, float y, float radius, float r, float g, float b, float a);
	void DrawGrid();
	void DrawLine(float x, float y, float hight,float width, float r, float g, float b, float a);
	HRESULT Graphics::CreateDeviceIndependentResources(FLOAT sizeOfFont);
	void DrawScreenText(const WCHAR* string, float x, float y, float width, float height, D2D1::ColorF color = D2D1::ColorF(1,1,1), FLOAT SizeOfFont = 20);
	void DrawRectangle(float x, float y, float width, float height, float radius = 10, float r = 1, float g = 1, float b = 1);
	// Hrmmm... r, g, b, a? Where do we know these from?
};
