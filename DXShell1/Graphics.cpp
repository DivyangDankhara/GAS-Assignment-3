#include "Graphics.h"
#include <Dwrite.h>

/***********************************************************************************
The intent of the Graphics class is to handle our DirectX calls, and to be largely responsible 
for managing the rendertarget.
******************************************************************************************/

//Constructor for Graphics class
Graphics::Graphics()
{
	factory = NULL;
	rendertarget = NULL;
	brush = NULL;
}

//Destructor for Graphics class
//Note that all COM objects we instantiate should be 'released' here 
//Look for comments on COM usage in the corresponding header file.

Graphics::~Graphics()
{
	if (factory) factory->Release();
	if (rendertarget) rendertarget->Release();
	if (brush) brush->Release();
}




/*
*  FUNCTION      : DrawScreenText
*  DESCRIPTION   : this function will help us to draw text on the window
*  PARAMETERS    :	const WCHAR* string:	string which will be print on the screen	
					float x: x position
					float y: y position
					float width:	width of string
					float height:	height of string
					D2D1::ColorF color:	color of string
					FLOAT SizeOfFont:	font size of string
*  RETURNS       : none
*/
void Graphics::DrawScreenText(const WCHAR* string, float x, float y, float width, float height, D2D1::ColorF color, FLOAT SizeOfFont)
{
	CreateDeviceIndependentResources(SizeOfFont);
	brush->SetColor(color);
	rendertarget->DrawTextA(string, UINT32(wcslen(string)), m_pTextFormat, D2D1::RectF(x, y, x + width, y + height), brush);

}


/*
*  FUNCTION      : CreateDeviceIndependentResources
*  DESCRIPTION   : this function will help us to draw text on the window
*  PARAMETERS    :	LOAT SizeOfFont: font size
*  RETURNS       : none
*/
HRESULT Graphics::CreateDeviceIndependentResources(FLOAT sizeOfFont)
{
	static const WCHAR msc_fontname[] = L"Verdana";
	static const FLOAT msc_fontSize = 50;
	HRESULT hr;

	hr = DWriteCreateFactory(
		DWRITE_FACTORY_TYPE_SHARED,
		__uuidof(m_pDWriteFactory),
		reinterpret_cast<IUnknown **>(&m_pDWriteFactory)
	);

	if (SUCCEEDED(hr))
	{
		hr = m_pDWriteFactory->CreateTextFormat(
			msc_fontname,
			NULL,
			DWRITE_FONT_WEIGHT_NORMAL,
			DWRITE_FONT_STYLE_NORMAL,
			DWRITE_FONT_STRETCH_NORMAL,
			sizeOfFont,
			L"",
			&m_pTextFormat
		);
	}
	if (SUCCEEDED(hr))
	{
		m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
		m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
		
	}
	return hr;
}







//Provide some comments for each of the methods below.
//Be sure you get a sense of what is happening, and resolve any issues you have understanding these
// methods, their parameters, returns and so on.
bool Graphics::Init(HWND windowHandle)
{
	HRESULT res = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &factory);
	if (res != S_OK) return false;

	RECT rect;
	GetClientRect(windowHandle, &rect); //set the rect's right and bottom properties = the client window's size

	res = factory->CreateHwndRenderTarget(
		D2D1::RenderTargetProperties(),
		D2D1::HwndRenderTargetProperties(windowHandle, D2D1::SizeU(rect.right, rect.bottom)),
		&rendertarget);
	if (res != S_OK) return false;
	
	res = rendertarget->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0), &brush);
	if (res != S_OK) return false;
	return true;
}

/*
*  FUNCTION      : ClearScreen
*  DESCRIPTION   : this methode will delete the color which has given in parameter
*  PARAMETERS    :	float r: colour amonth of red
					float g: colour amonth of green
					float b: colour amonth of blue
*  RETURNS       : none
*/
void Graphics::ClearScreen(float r, float g, float b) 
{
	rendertarget->Clear(D2D1::ColorF(r, g, b));
}




/*
*  FUNCTION      : DrawCircle
*  DESCRIPTION   : this methode will draw the circle on the given parameter
*  PARAMETERS    :	float r: colour amonth of red
					float g: colour amonth of green
					float b: colour amonth of blue
*  RETURNS       : none
*/
void Graphics::DrawCircle(float x, float y, float radius, float r, float g, float b, float a)
{
	brush->SetColor(D2D1::ColorF(r, g, b, a));
	rendertarget->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), radius, radius), brush, 3.0f);
}



/*
*  FUNCTION      : DrawRectangle
*  DESCRIPTION   : this methode will draw Rectangle on the game screen.
*  PARAMETERS    :	float x:	x position
*					float y:	y position
					float hight:  height of shap
					float width:  wifth of shap
					float radius : radius of shap
					float r: colour amonth of red
					float g: colour amonth of green
					float b: colour amonth of blue
					
*  RETURNS       : none
*/
void Graphics::DrawRectangle(float x, float y,float width,float height,float radius, float r, float g, float b)
{
	brush->SetColor(D2D1::ColorF(r, g, b));
	rendertarget->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(
		x, y, x + width, y + height
	), radius, radius),brush);
}


/*
*  FUNCTION      : DrawLine
*  DESCRIPTION   : this methode will draw line on the game screen.
*  PARAMETERS    :	float x:	x position
*					float y:	y position
					float hight: float width:
					float r: colour amonth of red
					float g: colour amonth of green
					float b: colour amonth of blue
					float a:
*  RETURNS       : none
*/
void Graphics::DrawLine(float x, float y, float hight, float width, float r, float g, float b, float a)
{
	brush->SetColor(D2D1::ColorF(r, g, b, a));
	rendertarget->DrawLine(D2D1::Point2F(x, y), D2D1::Point2F(x+width, y+hight), brush);
}




/*
*  FUNCTION      : DrawGrid
*  DESCRIPTION   : this methode will draw grid on the game screen.
*  PARAMETERS    : void
*  RETURNS       : none
*/
void Graphics::DrawGrid()
{
	float targetHight = this->GetRenderTarget()->GetSize().height;
	float targetWidth = this->GetRenderTarget()->GetSize().width;

	float Jumphight = targetHight / 10.0f;
	float Jumpwidth = targetWidth / 10.0f;

	for (float y = 0.0f; y < targetHight; y += Jumphight)
	{
		this->DrawLine(-1.0f, y, 1.0f, targetWidth, 255.0f, 0, 0, 1.0f);
	}
	for (float x = 0.0f; x < targetWidth; x += Jumpwidth)
	{
		this->DrawLine(x, -1.0f, targetHight,1.0f, 255.0f, 0, 0, 1.0f);
	}
}