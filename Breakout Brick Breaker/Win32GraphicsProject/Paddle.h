//
// Paddle class - represents a paddle object
//


#ifndef _PADDLE_H
#define _PADDLE_H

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

class Paddle : public Sprite
{
public:
	// the movement directions the paddle can have
	enum Direction
	{
		None,
		Left,
		Right
	};

	// true if currently using mouse to move paddle
	bool usingMouse;

	// constructor
	Paddle();

	// initialize paddle
	void Initialize(TextureType* pTexture, Vector2 position, float rotinDegrees, float scale, Color color, float layer, float speed);

	// getters and setter
	Direction GetDirection() { return moveDir; }
	void SetDirection(Direction newDir) { moveDir = newDir; }

	Direction GetQueuedDirection() { return queuedDir; }
	void SetQueuedDirection(Direction newDir) { queuedDir = newDir; }

	float GetSpeed() { return moveSpd; }
	void SetSpeed(float newSpd) { moveSpd = newSpd; }

	// getting the speed of the paddle with the current movement direction
	float GetDirectionSpeed();

	// if the passed in position is within the box where the mouse controls the paddle's position
	bool InMouseBox(Vector2 pos);

	// reset paddle
	void ResetPaddle();

private:

	// the current movement direction of the paddle
	Direction moveDir;

	// the queued movement direction if there is a second input pressed
	Direction queuedDir;

	// the horizontal movement speed of the paddle
	float moveSpd;

	// starting values
	Vector2 startPosition;
	float startScale;
};

#endif
