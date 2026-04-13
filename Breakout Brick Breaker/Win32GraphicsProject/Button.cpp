#include "Button.h"
#include "TextureType.h"

// -----------------------------------------------------------------------------
// constructor
Button::Button() : Sprite()
{
	originalScale = 0.2;
	highlightScale = 0.21;
	originalColor = Color(0.8, 0.8, 0.8);
	highlightColor = Color(1.0, 1.0, 1.0);
}

// -----------------------------------------------------------------------------
// initialize button
void Button::Initialize(TextureType* pTex, Vector2 pos, float rotInDegrees, float scl, Color clr, float lyr, float hScl, Color hClr)
{
	Sprite::Initialize(pTex, pos, rotInDegrees, scl, clr, lyr);

	originalScale = scl;
	highlightScale = hScl;

	originalColor = clr;
	highlightColor = hClr;
}

// -----------------------------------------------------------------------------
// called when the mouse is hovering on the button
void Button::Hover(bool highlighted)
{
	if (highlighted)
	{
		SetScale(highlightScale);
		SetColor(highlightColor);
	}
	else
	{
		SetScale(originalScale);
		SetColor(originalColor);
	}
}