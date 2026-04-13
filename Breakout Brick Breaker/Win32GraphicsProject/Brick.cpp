#include "Brick.h"
#include "TextureType.h"

// Brick

// -----------------------------------------------------------------------------
// constructor
Brick::Brick() : Sprite()
{
	scoreIncrease = 0;
	type = Base;
	health = 1;
	startHealth = 1;
	speed = 0;
	startSpeed = 0;
	moveUpperLimit = 0;
	moveLowerLimit = 0;
	speedMult = 1;
	sizeMult = 1;
}

// -----------------------------------------------------------------------------
// initialize brick
void Brick::Initialize(TextureType* pTex, Vector2 pos, float rotInDegrees, float scl, Color clr, float lyr, BrickType tp, int hp, float spd, float uLimit, float lLimit)
{
	Sprite::Initialize(pTex, pos, rotInDegrees, scl, clr, lyr);

	type = tp;
	SetHealth(hp);
	startHealth = health;
	speed = spd;
	startSpeed = speed;

	if (spd == 0)
	{
		moveUpperLimit = pos.x + GetExtents().x;
		moveLowerLimit = pos.x - GetExtents().x;
	}
	else
	{
		moveUpperLimit = uLimit;
		moveLowerLimit = lLimit;
	}

	speedMult = 1.5;
	sizeMult = 0.75;

	scoreIncrease = health * 100;

	if (health > 0)
		SetHealthTexture();
}

// -----------------------------------------------------------------------------
// set starting health of brick
void Brick::SetHealth(int newHealth)
{
	if (newHealth > MAX_HEALTH)
		newHealth = MAX_HEALTH;

	if (newHealth <= 0)
		newHealth = 1;

	health = newHealth;

	if (health > 0)
		SetHealthTexture();
}

// -----------------------------------------------------------------------------
// set left and right movement limits if brick moves
void Brick::SetMoveLimits(float upperLimit, float lowerLimit)
{
	// ensure that upper limit is the greater number
	if (upperLimit < lowerLimit)
	{
		float temp = upperLimit;
		upperLimit = lowerLimit;
		lowerLimit = temp;
	}

	if (upperLimit - lowerLimit < GetWidth())
	{
		upperLimit += GetExtents().x;
		lowerLimit -= GetExtents().x;
	}

	moveUpperLimit = upperLimit;
	moveLowerLimit = lowerLimit;
}

// -----------------------------------------------------------------------------
// set ball speed multiplier
void Brick::SetSpeedMultiplier(float newSpeedMult)
{
	// set default speed multiplier
	if (newSpeedMult <= 1)
		newSpeedMult = 1.5;

	// set multiplier
	speedMult = newSpeedMult;
}

// -----------------------------------------------------------------------------
// set paddle size multiplier
void Brick::SetSizeMultiplier(float newSizeMult)
{
	// set default size multiplier
	if (newSizeMult >= 1 || newSizeMult <= 0)
		newSizeMult = 0.75;

	// set multiplier
	sizeMult = newSizeMult;
}

// -----------------------------------------------------------------------------
// add to or subtract from health
void Brick::ChangeHealth(int diff)
{
	if (IsBroken())
		return;
	
	health += diff;

	if (health > MAX_HEALTH)
		health = MAX_HEALTH;

	if (health <= 0)
		Destroy();

	if (diff > 0)
		scoreIncrease = health * 100;

	if (health > 0)
		SetHealthTexture();
}

// -----------------------------------------------------------------------------
// set the texture region based on the health
void Brick::SetHealthTexture()
{
	int left = 0;
	int top = (MAX_HEALTH - health) * (GetTextureHeight() / MAX_HEALTH);
	int right = GetTextureWidth();
	int bottom = (MAX_HEALTH - health + 1) * (GetTextureHeight() / MAX_HEALTH);
	SetTextureRegion(left, top, right, bottom);
}

// -----------------------------------------------------------------------------
// called when the brick is destroyed
void Brick::Destroy()
{
	health = 0;
	speed = 0;
}

// -----------------------------------------------------------------------------
// amplify velocity of ball
Vector2 Brick::AmplifySpeed(Vector2 vel)
{
	vel *= speedMult;
	return vel;
}

// -----------------------------------------------------------------------------
// shrink scale of ball
float Brick::ShrinkSize(float size)
{
	size *= sizeMult;
	return size;
}

// -----------------------------------------------------------------------------
// reset brick
void Brick::ResetBrick()
{
	health = startHealth;
	speed = startSpeed;
	scoreIncrease = health * 100;
}