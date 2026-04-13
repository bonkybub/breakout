#include "Ball.h"
#include "TextureType.h"

// -----------------------------------------------------------------------------
// constructor
Ball::Ball() : Sprite()
{
	velocity = Vector2(0, 0);
	startPosition = Vector2(0, 0);
	startVelocity = Vector2(0, 0);
}

// -----------------------------------------------------------------------------
// initialize ball sprite and velocity
void Ball::Initialize(TextureType* pTex, Vector2 pos, float rotInDegrees, float scl, Color clr, float lyr, Vector2 vel)
{
	Sprite::Initialize(pTex, pos, rotInDegrees, scl, clr, lyr);

	velocity = vel;
	startPosition = pos;
	startVelocity = vel;
}

// -----------------------------------------------------------------------------
// reflect ball velocity horizontally or vertically
void Ball::ReflectVelocity(bool horizontal)
{
	if (horizontal)
		SetVelocity(Vector2(-velocity.x, velocity.y));
	else
		SetVelocity(Vector2(velocity.x, -velocity.y));
}

// -----------------------------------------------------------------------------
// reset ball
void Ball::ResetBall()
{
	SetPosition(startPosition);
	SetVelocity(startVelocity);
}