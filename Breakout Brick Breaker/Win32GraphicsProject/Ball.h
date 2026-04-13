//
// Ball class - represents a ball object
//


#ifndef _BALL_H
#define _BALL_H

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

class Ball : public Sprite
{
public:

	// constructor
	Ball();

	// initialize ball
	void Initialize(TextureType* pTexture, Vector2 position, float rotinDegrees, float scale, Color color, float layer, Vector2 velocity);

	// getters and setters
	Vector2 GetVelocity() { return velocity; }
	void SetVelocity(Vector2 newVelocity) { velocity = newVelocity; }

	// reflect velocity either horizontally or vertically
	void ReflectVelocity(bool horizontal);

	// reset ball
	void ResetBall();

private:

	// the current velocity of the ball
	Vector2 velocity;

	// starting values
	Vector2 startPosition;
	Vector2 startVelocity;
};

#endif