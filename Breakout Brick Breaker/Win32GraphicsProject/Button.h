//
// Button class - represents a button object
//


#ifndef _BUTTON_H
#define _BUTTON_H

#include <Windows.h>	// for RECT
#include <d3d11.h>
#include <SimpleMath.h> // for vectors and colours
#include <math.h>

#include "Sprite.h"

// forward declares
class Sprite;
class TextureType;
namespace DirectX { class SpriteBatch; }

// namespace resolution
using DirectX::SimpleMath::Vector2;
using DirectX::SimpleMath::Color;
using DirectX::SpriteBatch;

class Button : public Sprite
{
public:

	// constructor
	Button();

	// initialize button
	void Initialize(TextureType* pTexture, Vector2 position, float rotinDegrees, float scale, Color color, float layer, float highlightScale, Color highlightColor);

	// getters and setters
	float GetOriginalScale() { return originalScale; }
	void SetOriginalScale(float newScale) { originalScale = newScale; }

	float GetHighlightScale() { return highlightScale; }
	void SetHighlightScale(float newScale) { highlightScale = newScale; }

	Color GetOriginalColor() { return originalColor; }
	void SetOriginalColor(Color newColor) { originalColor = newColor; }

	Color GetHighlightColor() { return highlightColor; }
	void SetHighlightColor(Color newColor) { highlightColor = newColor; }

	// change scale and color if highlighted
	void Hover(bool highlighted);

private:

	// scale values
	float originalScale;
	float highlightScale;

	// color values
	Color originalColor;
	Color highlightColor;
};

#endif

