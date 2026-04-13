#ifndef _MyProject_h
#define _MyProject_h
#include  <CommonStates.h>
#include "DirectX.h"
#include "Font.h"
#include "TextureType.h"
#include "Sprite.h"
#include "Collision2D.h"
#include "Ball.h"
#include "Paddle.h"
#include "Brick.h"
#include "Button.h"

//GAME 1201 Term Assignment 1

// forward declare the sprite batch
namespace DirectX { class SpriteBatch; };

struct Block
{
	Sprite sprite;
	bool   enabled;
};


//----------------------------------------------------------------------------------------------
// Main project class
//	Inherits the directx class to help us initalize directX
//----------------------------------------------------------------------------------------------

class MyProject : public DirectXClass
{
public:
	// constructor
	MyProject(HINSTANCE hInstance);
	~MyProject();

	// Initialize any Textures we need to use
	void InitializeTextures();

	// window message handler
	LRESULT ProcessWindowMessages(UINT msg, WPARAM wParam, LPARAM lParam);

	// Called by the render loop to render a single frame
	void Render(void);

	// Called by directX framework to allow you to update any scene objects
	void Update(float deltaTime);

private:
	// menu states
	enum MenuState
	{
		Main,
		LevelOneGame,
		LevelOneWin,
		LevelTwoGame,
		LevelTwoWin,
		LevelThreeGame,
		LevelThreeWin
	};

	MenuState currentState;

	// textures and sprites go here
	TextureType menuBGTex;
	TextureType levelOneBGTex;
	TextureType levelTwoBGTex;
	TextureType levelThreeBGTex;
	TextureType ballTex;
	TextureType paddleTex;
	TextureType brickTex;
	TextureType brickSpeedTex;
	TextureType brickScaleTex;
	TextureType brickHealthTex;
	TextureType buttonTex;

	// game objects
	Ball ball;
	Paddle paddle;
	Brick testBrick;
	Brick** level1;
	Brick** level2;
	Brick** level3;
	int currentLevel;
	int* rowLengths;	// lengths of rows for the current level
	static const int MAX_ROWS = 6;

	// menu buttons
	Button startGame;
	Button quitGame;

	// fonts
	FontType title;
	FontType hud;

	// score keeper
	int score;

	// sprite batch 
	DirectX::SpriteBatch* spriteBatch;

	DirectX::CommonStates* commonStates;

	// mouse variables
	Vector2 mousePos;
	bool buttonDown;

	// call when the mouse is released
	void OnMouseDown();

	// returns true if every brick is broken
	bool CheckWin(Brick** bricks);

	// call when resetting the game
	void ResetGame(Brick** bricks);

	// called when checking level collisions
	void CheckLevelCollisions(Brick** bricks, float deltaTime, Circle ballCollider);

	// set up the first level
	void SetLevelOne();

	// set up the second level
	void SetLevelTwo();

	// set up the third level
	void SetLevelThree();
};

#endif