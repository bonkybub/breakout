#include "Paddle.h"
#include "TextureType.h"
#include <math.h>

// -----------------------------------------------------------------------------
// constructor
Paddle::Paddle() : Sprite()
{
	usingMouse = false;
	moveDir = None;
	queuedDir = None;
	moveSpd = 0;
	startPosition = Vector2(0, 0);
	startScale = 1;
}

// -----------------------------------------------------------------------------
// initialize paddle sprite and movement properties
void Paddle::Initialize(TextureType* pTex, Vector2 pos, float rotInDegrees, float scl, Color clr, float lyr, float spd)
{
	Sprite::Initialize(pTex, pos, rotInDegrees, scl, clr, lyr);

	moveDir = None;
	moveSpd = abs(spd);

	startPosition = pos;
	startScale = scl;
}

// -----------------------------------------------------------------------------
// getting the speed of the paddle based on the movement direction
float Paddle::GetDirectionSpeed()
{
	switch (moveDir)
	{
	case None:
		return 0;
		break;
	case Left:
		return -moveSpd;
		break;
	case Right:
		return moveSpd;
		break;
	}
}

// -----------------------------------------------------------------------------
// true if the position passed in is inside the mouse box
bool Paddle::InMouseBox(Vector2 pos)
{
	return (pos.y >= (GetPosition().y - GetExtents().y));
}

// -----------------------------------------------------------------------------
// reset paddle
void Paddle::ResetPaddle()
{
	SetPosition(startPosition);
	SetScale(startScale);
	SetDirection(Paddle::None);
	SetQueuedDirection(Paddle::None);
}