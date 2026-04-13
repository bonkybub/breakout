//
// Brick classes - represents a brick object
//


#ifndef _BRICK_H
#define _BRICK_H

#include <Windows.h>	// for RECT
#include <d3d11.h>
#include <SimpleMath.h> // for vectors and colours
#include <math.h>
#include "Ball.h"

#include "Sprite.h"


// forward declares
class Sprite;
class TextureType;
namespace DirectX { class SpriteBatch; }

// namespace resolution
using DirectX::SimpleMath::Vector2;
using DirectX::SimpleMath::Color;
using DirectX::SpriteBatch;

class Brick : public Sprite
{
public:

	enum BrickType
	{
		Base,
		AmpSpeed,
		ScaleDown,
		IncHealth
	};

	int scoreIncrease;

	// constructor
	Brick();

	// initialize brick
	void Initialize(TextureType* pTexture, Vector2 position, float rotinDegrees, float scale, Color color, float layer, BrickType type, int health, float speed, float upperLimit, float lowerLimit);

	// getters and setters
	BrickType GetType() { return type; }
	void SetType(BrickType newType) { type = newType; }

	int GetHealth() { return health; }
	void SetHealth(int newHealth);

	int GetStartHealth() { return startHealth; }

	float GetSpeed() { return speed; }
	void SetSpeed(float newSpeed) { speed = newSpeed; }

	float GetStartSpeed() { return startSpeed; }

	float GetUpperLimit() { return moveUpperLimit; }
	float GetLowerLimit() { return moveLowerLimit; }
	void SetMoveLimits(float upper, float lower);

	float GetSpeedMultplier() { return speedMult; }
	void SetSpeedMultiplier(float newSpeedMult);

	float GetSizeMultiplier() { return sizeMult; }
	void SetSizeMultiplier(float newSizeMult);

	// add to or subtract from health
	void ChangeHealth(int diff);

	// set texture region based on health
	void SetHealthTexture();

	// fake deletion
	void Destroy();

	// check if brick has been broken
	bool IsBroken() { return health <= 0; }

	// reverse movement of brick if it moves
	void ReverseSpeed() { speed *= -1; }

	// amplify ball speed
	Vector2 AmplifySpeed(Vector2 vel);

	// shrink paddle size
	float ShrinkSize(float size);

	// reset brick
	void ResetBrick();

private:

	// type of brick
	BrickType type;

	// health values
	const int MAX_HEALTH = 3;
	int health;
	int startHealth;

	// horizontal movement values
	float speed;
	float startSpeed;
	float moveUpperLimit;
	float moveLowerLimit;

	// multiplier for ball speed
	float speedMult;

	// multiplier for paddle size
	float sizeMult;
};

#endif

