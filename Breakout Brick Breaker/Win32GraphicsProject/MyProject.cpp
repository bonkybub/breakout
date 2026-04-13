#include "MyProject.h"
#include <Windowsx.h> // for GET__LPARAM macros
#include <SpriteBatch.h>
#include <d3d11.h>
#include <SimpleMath.h>
#include <DirectXColors.h>
#include <sstream>
#include <array>
#include "Collision2D.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;
using namespace std;

#define VK_A		0x41
#define VK_D		0x44

// helper function
//
// returns a random float between 0 & 1
float RandFloat() { return float(rand())/float(RAND_MAX); } 

//----------------------------------------------------------------------------------------------
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR pCmdLine, int nShowCmd)
{
	MyProject application(hInstance);    // Create the class variable

	if( application.InitWindowsApp(L"BREAKOUT!", nShowCmd) == false )    // Initialize the window, if all is well show and update it so it displays
	{
		return 0;                   // Error creating the window, terminate application
	}

	if( application.InitializeDirect3D() )
	{
		application.SetDepthStencil(true);      // Tell DirectX class to create and maintain a depth stencil buffer
		application.InitializeTextures();
		application.MessageLoop();				// Window has been successfully created, start the application message loop
	}

	return 0;
}

//----------------------------------------------------------------------------------------------
// Constructor
//----------------------------------------------------------------------------------------------
MyProject::MyProject(HINSTANCE hInstance)
	: DirectXClass(hInstance)
{
	mousePos = Vector2(clientWidth * 0.5f, clientHeight * 0.5f);
	buttonDown = false;
	spriteBatch = NULL;
	commonStates = NULL;
	currentState = Main;
	score = 0;

	level1 = new Brick * [MAX_ROWS];
	level2 = new Brick * [MAX_ROWS];
	level3 = new Brick * [MAX_ROWS];
	rowLengths = new int[MAX_ROWS];

	currentLevel = 0;

	ClearColor = Color(DirectX::Colors::DarkGray.v);
}

//----------------------------------------------------------------------------------------------
// Destructor
//----------------------------------------------------------------------------------------------
MyProject::~MyProject()
{
	delete spriteBatch;
}

//----------------------------------------------------------------------------------------------
// Initialize any fonts we need to use here
//----------------------------------------------------------------------------------------------
void MyProject::InitializeTextures()
{
	// initialize the sprite batch
	spriteBatch = new DirectX::SpriteBatch( DeviceContext );

	commonStates = new CommonStates(D3DDevice);

	// textures
	menuBGTex.Load(D3DDevice, L"..\\Textures\\Menu_BG.png");
	levelOneBGTex.Load(D3DDevice, L"..\\Textures\\Level_1_BG.png");
	levelTwoBGTex.Load(D3DDevice, L"..\\Textures\\Level_2_BG.png");
	levelThreeBGTex.Load(D3DDevice, L"..\\Textures\\Level_3_BG.png");
	ballTex.Load(D3DDevice, L"..\\Textures\\Green_Ball.png");
	paddleTex.Load(D3DDevice, L"..\\Textures\\Green_Paddle.png");
	brickTex.Load(D3DDevice, L"..\\Textures\\Bricks.png");
	brickSpeedTex.Load(D3DDevice, L"..\\Textures\\Bricks_Speed.png");
	brickScaleTex.Load(D3DDevice, L"..\\Textures\\Bricks_Scale.png");
	brickHealthTex.Load(D3DDevice, L"..\\Textures\\Bricks_Health.png");
	buttonTex.Load(D3DDevice, L"..\\Textures\\Button.png");

	// ball
	ball.Initialize(&ballTex, Vector2(clientWidth * 0.5, clientHeight * 0.7), 0, 0.1, Colors::White.v, 0, Vector2(200, -200));

	// paddle
	paddle.Initialize(&paddleTex, Vector2(clientWidth * 0.5, clientHeight * 0.85), 0, 0.2, Colors::White.v, 0, 300);

	// bricks
	testBrick.Initialize(&brickTex, Vector2(clientWidth * -0.5, clientHeight * -0.5), 0, 0.15, Colors::White.v, 0, Brick::Base, 1, 0, clientWidth * 0.9, clientWidth * 0.1);

	SetLevelOne();
	SetLevelTwo();
	SetLevelThree();

	// buttons
	startGame.Initialize(&buttonTex, Vector2(clientWidth * 0.5, clientHeight * 0.5), 0, 0.2, Color(0.8, 0.8, 0.8), 0, 0.25, Color(1, 1, 1));
	quitGame.Initialize(&buttonTex, Vector2(clientWidth * 0.5, clientHeight * 0.7), 0, 0.2, Color(0.8, 0.8, 0.8), 0, 0.25, Color(1, 1, 1));

	// fonts
	title.InitializeFont(D3DDevice, DeviceContext, L"..\\Font\\Verdana40.spriteFont");
	hud.InitializeFont(D3DDevice, DeviceContext, L"..\\Font\\Verdana24.spriteFont");
}

//----------------------------------------------------------------------------------------------
// Window message handler
//----------------------------------------------------------------------------------------------
LRESULT MyProject::ProcessWindowMessages(UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg )
	{
	case WM_MOUSEMOVE:
		mousePos.x = (float) GET_X_LPARAM(lParam);
		mousePos.y = (float) GET_Y_LPARAM(lParam);
		return 0;
	case WM_LBUTTONUP:
		buttonDown = false;
		mousePos.x = (float) GET_X_LPARAM(lParam);
		mousePos.y = (float) GET_Y_LPARAM(lParam);
		break;
	case WM_LBUTTONDOWN:
		buttonDown = true;
		mousePos.x = (float) GET_X_LPARAM(lParam);
		mousePos.y = (float) GET_Y_LPARAM(lParam);
		OnMouseDown();
		break;
	case WM_KEYUP:
		if (wParam >= '0' && wParam <= '4')
		{
			PresentInterval = wParam - '0';
		}

		// check paddle input
		if ((wParam == VK_LEFT || wParam == VK_A))
		{
			if (paddle.GetDirection() == Paddle::Left)
			{
				paddle.SetDirection(paddle.GetQueuedDirection());
				paddle.SetQueuedDirection(Paddle::None);
			}
			else if (paddle.GetQueuedDirection() == Paddle::Left)
			{
				paddle.SetQueuedDirection(Paddle::None);
			}
		}
		if ((wParam == VK_RIGHT || wParam == VK_D))
		{
			if (paddle.GetDirection() == Paddle::Right)
			{
				paddle.SetDirection(paddle.GetQueuedDirection());
				paddle.SetQueuedDirection(Paddle::None);
			}
			else if (paddle.GetQueuedDirection() == Paddle::Right)
			{
				paddle.SetQueuedDirection(Paddle::None);
			}
		}
		break;
	case WM_KEYDOWN:
		// check paddle input
		if (wParam == VK_LEFT || wParam == VK_A)
		{
			if (paddle.GetDirection() != Paddle::Left)
				paddle.SetQueuedDirection(paddle.GetDirection());
			paddle.SetDirection(Paddle::Left);
		}
		else if (wParam == VK_RIGHT || wParam == VK_D)
		{
			if (paddle.GetDirection() != Paddle::Right)
				paddle.SetQueuedDirection(paddle.GetDirection());
			paddle.SetDirection(Paddle::Right);
		}
		break;
	}

	// let the base class handle remaining messages
	return DirectXClass::ProcessWindowMessages(msg, wParam, lParam);
}

//----------------------------------------------------------------------------------------------
// Called by the render loop to render a single frame
//----------------------------------------------------------------------------------------------
void MyProject::Render(void)
{
	// draw your stuff here
	// backgrounds
	if (currentState == Main)
		menuBGTex.Draw(DeviceContext, BackBuffer, 0, 0);
	else
	{
		switch (currentLevel)
		{
			break;
		case 1:
			levelOneBGTex.Draw(DeviceContext, BackBuffer, 0, 0);
			break;
		case 2:
			levelTwoBGTex.Draw(DeviceContext, BackBuffer, 0, 0);
			break;
		case 3:
			levelThreeBGTex.Draw(DeviceContext, BackBuffer, 0, 0);
			break;
		}
	}
	

	spriteBatch->Begin( SpriteSortMode_BackToFront, commonStates->NonPremultiplied());

	switch (currentState)
	{
	case Main:
		startGame.Hover(startGame.ContainsPoint(mousePos));
		quitGame.Hover(quitGame.ContainsPoint(mousePos));

		startGame.SetPosition(Vector2(clientWidth * 0.5, clientHeight * 0.5));
		quitGame.SetPosition(Vector2(clientWidth * 0.5, clientHeight * 0.7));

		// start button pressed
		if (startGame.ContainsPoint(mousePos) && buttonDown)
		{
			ResetGame(level1);
			ResetGame(level2);
			ResetGame(level3);
			switch (currentLevel)
			{
			case 0:
				delete rowLengths;
				rowLengths = NULL;
				rowLengths = new int[MAX_ROWS] { 8, 8, 8, 8, 7, 7 };
				currentState = LevelOneGame;
				currentLevel++;
				break;
			case 1:
				delete rowLengths;
				rowLengths = NULL;
				rowLengths = new int[MAX_ROWS] { 8, 7, 8, 7, 6, 6 };
				currentState = LevelTwoGame;
				currentLevel++;
				break;
			case 2:
				delete rowLengths;
				rowLengths = NULL;
				rowLengths = new int[MAX_ROWS] { 8, 2, 7, 6, 6, 1 };
				currentState = LevelThreeGame;
				currentLevel++;
				break;
			}
			
		}

		// quit button pressed
		if (quitGame.ContainsPoint(mousePos) && buttonDown)
		{
			exit(EXIT_SUCCESS);
		}

		startGame.Draw(spriteBatch);
		quitGame.Draw(spriteBatch);
		break;
	case LevelOneGame:
		// draw ball and paddle
		ball.Draw(spriteBatch);
		paddle.Draw(spriteBatch);
		
		// draw bricks
		for (int i = 0; i < MAX_ROWS; i++)
		{
			for (int j = 0; j < rowLengths[i]; j++)
			{
				if (!level1[i][j].IsBroken())
				{
					level1[i][j].Draw(spriteBatch);
				}
			}
		}
		break;
	case LevelOneWin:
		startGame.Hover(startGame.ContainsPoint(mousePos));
		quitGame.Hover(quitGame.ContainsPoint(mousePos));

		startGame.SetPosition(Vector2(startGame.GetExtents().x, clientHeight - startGame.GetExtents().y));
		quitGame.SetPosition(Vector2(clientWidth - quitGame.GetExtents().x, clientHeight - quitGame.GetExtents().y));

		// start button pressed
		if (startGame.ContainsPoint(mousePos) && buttonDown)
		{
			ResetGame(level2);
			SetLevelTwo();
			currentState = LevelTwoGame;
			currentLevel++;
		}

		// quit button pressed
		if (quitGame.ContainsPoint(mousePos) && buttonDown)
		{
			currentState = Main;
			currentLevel = 1;
		}

		startGame.Draw(spriteBatch);
		quitGame.Draw(spriteBatch);
		break;
	case LevelTwoGame:
		// draw ball and paddle
		ball.Draw(spriteBatch);
		paddle.Draw(spriteBatch);

		// draw bricks
		for (int i = 0; i < MAX_ROWS; i++)
		{
			for (int j = 0; j < rowLengths[i]; j++)
			{
				if (!level2[i][j].IsBroken())
				{
					level2[i][j].Draw(spriteBatch);
				}
			}
		}
		break;
	case LevelTwoWin:
		startGame.Hover(startGame.ContainsPoint(mousePos));
		quitGame.Hover(quitGame.ContainsPoint(mousePos));

		startGame.SetPosition(Vector2(startGame.GetExtents().x, clientHeight - startGame.GetExtents().y));
		quitGame.SetPosition(Vector2(clientWidth - quitGame.GetExtents().x, clientHeight - quitGame.GetExtents().y));

		// start button pressed
		if (startGame.ContainsPoint(mousePos) && buttonDown)
		{
			ResetGame(level3);
			SetLevelThree();
			currentState = LevelThreeGame;
			currentLevel++;
		}

		// quit button pressed
		if (quitGame.ContainsPoint(mousePos) && buttonDown)
		{
			currentState = Main;
			currentLevel = 2;
		}

		startGame.Draw(spriteBatch);
		quitGame.Draw(spriteBatch);
		break;
	case LevelThreeGame:
		// draw ball and paddle
		ball.Draw(spriteBatch);
		paddle.Draw(spriteBatch);

		// draw bricks
		for (int i = 0; i < MAX_ROWS; i++)
		{
			for (int j = 0; j < rowLengths[i]; j++)
			{
				if (!level3[i][j].IsBroken())
				{
					level3[i][j].Draw(spriteBatch);
				}
			}
		}
		break;
	case LevelThreeWin:
		startGame.Hover(startGame.ContainsPoint(mousePos));
		quitGame.Hover(quitGame.ContainsPoint(mousePos));

		startGame.SetPosition(Vector2(startGame.GetExtents().x, clientHeight - startGame.GetExtents().y));
		quitGame.SetPosition(Vector2(clientWidth - quitGame.GetExtents().x, clientHeight - quitGame.GetExtents().y));

		// start button pressed
		if (startGame.ContainsPoint(mousePos) && buttonDown)
		{
			ResetGame(level1);
			currentState = LevelOneGame;
			currentLevel = 1;
		}

		// quit button pressed
		if (quitGame.ContainsPoint(mousePos) && buttonDown)
		{
			currentState = Main;
			currentLevel = 0;
		}

		startGame.Draw(spriteBatch);
		quitGame.Draw(spriteBatch);
		break;
	}

	spriteBatch->End();

	// print text
	wstring scoreText;

	switch (currentState)
	{
	case Main:
		title.PrintMessage(clientWidth * 0.35, clientHeight * 0.2, L"BREAKOUT", Colors::White);
		hud.PrintMessage(startGame.GetPosition().x - startGame.GetExtents().x * 0.5, startGame.GetPosition().y - startGame.GetExtents().y * 0.5, L"Start Game", Colors::Black);
		hud.PrintMessage(quitGame.GetPosition().x - quitGame.GetExtents().x * 0.5, quitGame.GetPosition().y - quitGame.GetExtents().y * 0.5, L"Quit Game", Colors::Black);
		break;
	case LevelOneGame:
		scoreText = L"Score: " + std::to_wstring(score);
		hud.PrintMessage(10, 10, scoreText, Colors::White);
		break;
	case LevelOneWin:
		title.PrintMessage(clientWidth * 0.2, clientHeight * 0.2, L"LEVEL ONE COMPLETE", Colors::White);
		scoreText = L"Final Score: " + std::to_wstring(score);
		title.PrintMessage(clientWidth * 0.25, clientHeight * 0.3, scoreText, Colors::White);
		hud.PrintMessage(startGame.GetPosition().x - startGame.GetExtents().x * 0.5, startGame.GetPosition().y - startGame.GetExtents().y * 0.5, L"Next Level", Colors::Black);
		hud.PrintMessage(quitGame.GetPosition().x - quitGame.GetExtents().x * 0.5, quitGame.GetPosition().y - quitGame.GetExtents().y * 0.5, L"Quit Game", Colors::Black);
		break;
	case LevelTwoGame:
		scoreText = L"Score: " + std::to_wstring(score);
		hud.PrintMessage(10, 10, scoreText, Colors::White);
		break;
	case LevelTwoWin:
		title.PrintMessage(clientWidth * 0.2, clientHeight * 0.2, L"LEVEL TWO COMPLETE", Colors::White);
		scoreText = L"Final Score: " + std::to_wstring(score);
		title.PrintMessage(clientWidth * 0.25, clientHeight * 0.3, scoreText, Colors::White);
		hud.PrintMessage(startGame.GetPosition().x - startGame.GetExtents().x * 0.5, startGame.GetPosition().y - startGame.GetExtents().y * 0.5, L"Next Level", Colors::Black);
		hud.PrintMessage(quitGame.GetPosition().x - quitGame.GetExtents().x * 0.5, quitGame.GetPosition().y - quitGame.GetExtents().y * 0.5, L"Quit Game", Colors::Black);
		break;
	case LevelThreeGame:
		scoreText = L"Score: " + std::to_wstring(score);
		hud.PrintMessage(10, 10, scoreText, Colors::White);
		break;
	case LevelThreeWin:
		title.PrintMessage(clientWidth * 0.18, clientHeight * 0.2, L"LEVEL THREE COMPLETE", Colors::White);
		scoreText = L"Final Score: " + std::to_wstring(score);
		title.PrintMessage(clientWidth * 0.25, clientHeight * 0.3, scoreText, Colors::White);
		hud.PrintMessage(startGame.GetPosition().x - startGame.GetExtents().x * 0.5, startGame.GetPosition().y - startGame.GetExtents().y * 0.5, L"Play Again", Colors::Black);
		hud.PrintMessage(quitGame.GetPosition().x - quitGame.GetExtents().x * 0.5, quitGame.GetPosition().y - quitGame.GetExtents().y * 0.5, L"Quit Game", Colors::Black);
		break;
	}

	// render the base class
	DirectXClass::Render();
}

//----------------------------------------------------------------------------------------------
// Called every frame to update objects.
//	deltaTime: how much time in seconds has elapsed since the last frame
//----------------------------------------------------------------------------------------------
void MyProject::Update(float deltaTime)
{
	if (currentState == LevelOneGame || currentState == LevelTwoGame || currentState == LevelThreeGame)
	{
		// move ball
		Vector2 curBallPos = ball.GetPosition();
		curBallPos += ball.GetVelocity() * deltaTime;

		Vector2 ballExt = ball.GetExtents();

		// control ball limits
		if ((curBallPos.x + ballExt.x) > clientWidth)
		{
			curBallPos.x = clientWidth - ballExt.x;
			ball.ReflectVelocity(true);
		}

		if ((curBallPos.x - ballExt.x) < 0)
		{
			curBallPos.x = ballExt.x;
			ball.ReflectVelocity(true);
		}

		if ((curBallPos.y + ballExt.y) > clientHeight)
		{
			curBallPos.y = clientHeight - ballExt.y;
			ball.ReflectVelocity(false);
		}

		if ((curBallPos.y - ballExt.y) < 0)
		{
			curBallPos.y = ballExt.y;
			ball.ReflectVelocity(false);
		}

		ball.SetPosition(curBallPos);

		// move paddle
		Vector2 curPaddlePos = paddle.GetPosition();

		if (buttonDown && paddle.InMouseBox(mousePos))
			curPaddlePos.x = mousePos.x;
		else
			curPaddlePos.x += paddle.GetDirectionSpeed() * deltaTime;

		Vector2 paddleExt = paddle.GetExtents();

		// control paddle limits
		if ((curPaddlePos.x + paddleExt.x) > clientWidth)
		{
			curPaddlePos.x = clientWidth - paddleExt.x;
			paddle.SetDirection(Paddle::None);
			paddle.SetQueuedDirection(Paddle::None);
		}

		if ((curPaddlePos.x - paddleExt.x) < 0)
		{
			curPaddlePos.x = paddleExt.x;
			paddle.SetDirection(Paddle::None);
			paddle.SetQueuedDirection(Paddle::None);
		}

		paddle.SetPosition(curPaddlePos);

		// check ball-paddle collision
		Circle ballCollider(curBallPos, ballExt.x);
		Box2D paddleCollider(curPaddlePos, paddleExt);

		if (Collision2D::BoxCircleCheck(paddleCollider, ballCollider))
		{
			// swap ball direction
			Vector2 curVel = ball.GetVelocity();
			Collision2D::ReflectCircleBox(ballCollider, curVel, deltaTime, paddleCollider);
			ball.SetVelocity(curVel);
		}

		// move bricks
		switch (currentState)
		{
		case LevelOneGame:
			CheckLevelCollisions(level1, deltaTime, ballCollider);
			break;
		case LevelTwoGame:
			CheckLevelCollisions(level2, deltaTime, ballCollider);
			break;
		case LevelThreeGame:
			CheckLevelCollisions(level3, deltaTime, ballCollider);
			break;
		}
	}
}

//----------------------------------------------------------------------------------------------
// Called when the mouse is released
//----------------------------------------------------------------------------------------------
void MyProject::OnMouseDown()
{
	// this is called when the left mouse button is clicked
	// mouse position is stored in mousePos variable
}

//----------------------------------------------------------------------------------------------
// Called to check if the game has been won
//----------------------------------------------------------------------------------------------
bool MyProject::CheckWin(Brick** bricks)
{
	for (int i = 0; i < MAX_ROWS; i++)
	{
		for (int j = 0; j < rowLengths[i]; j++)
		{
			if (!bricks[i][j].IsBroken())
				return false;
		}
	}

	// not a single brick is not broken
	return true;
}

//----------------------------------------------------------------------------------------------
// Called when the game is reset
//----------------------------------------------------------------------------------------------
void MyProject::ResetGame(Brick** bricks)
{
	ball.ResetBall();
	paddle.ResetPaddle();

	for (int i = 0; i < MAX_ROWS; i++)
	{
		for (int j = 0; j < rowLengths[i]; j++)
		{
			bricks[i][j].ResetBrick();
		}
	}

	score = 0;
}

//----------------------------------------------------------------------------------------------
// Called to check brick collisions
//----------------------------------------------------------------------------------------------
void MyProject::CheckLevelCollisions(Brick** bricks, float deltaTime, Circle ballCollider)
{
	// move bricks
	for (int i = 0; i < MAX_ROWS; i++)
	{
		for (int j = 0; j < rowLengths[i]; j++)
		{
			if (!bricks[i][j].IsBroken())
			{
				bricks[i][j].SetHealthTexture();
				Vector2 curBrickPos = bricks[i][j].GetPosition();
				curBrickPos.x += bricks[i][j].GetSpeed() * deltaTime;

				Vector2 brickExt = bricks[i][j].GetExtents();

				// control brick limits
				if ((curBrickPos.x + brickExt.x) > bricks[i][j].GetUpperLimit())
				{
					curBrickPos.x = bricks[i][j].GetUpperLimit() - brickExt.x;
					bricks[i][j].ReverseSpeed();
				}

				if ((curBrickPos.x - brickExt.x) < bricks[i][j].GetLowerLimit())
				{
					curBrickPos.x = bricks[i][j].GetLowerLimit() + brickExt.x;
					bricks[i][j].ReverseSpeed();
				}

				bricks[i][j].SetPosition(curBrickPos);

				// check ball-brick collisions
				Box2D brickCollider(curBrickPos, brickExt);

				if (Collision2D::BoxCircleCheck(brickCollider, ballCollider))
				{
					// swap ball direction
					Vector2 curVel = ball.GetVelocity();
					Collision2D::ReflectCircleBox(ballCollider, curVel, deltaTime, brickCollider);
					ball.SetVelocity(curVel);

					// lower brick health
					bricks[i][j].ChangeHealth(-1);

					// check for special brick effects & increase score
					if (bricks[i][j].IsBroken())
					{
						switch (bricks[i][j].GetType())
						{
						case Brick::Base:
							break;
						case Brick::AmpSpeed:
							ball.SetVelocity(bricks[i][j].AmplifySpeed(ball.GetVelocity()));
							break;
						case Brick::ScaleDown:
							paddle.SetScale(bricks[i][j].ShrinkSize(paddle.GetScale()));
							break;
						case Brick::IncHealth:
							for (int m = -1; m <= 1; m++)
							{
								if (i + m < 0 || i + m >= MAX_ROWS)
									continue;

								for (int n = -1; n <= 1; n++)
								{
									if (m == 0 && n == 0)
										continue;

									if (j + n < 0 || j + n >= rowLengths[i])
										continue;

									bricks[i + m][j + n].ChangeHealth(1);
								}
							}
							break;
						}

						score += bricks[i][j].scoreIncrease;

						if (CheckWin(bricks))
						{
							switch (currentLevel)
							{
							case 1:
								currentState = LevelOneWin;
								break;
							case 2:
								currentState = LevelTwoWin;
								break;
							case 3:
								currentState = LevelThreeWin;
								break;
							}
						}
					}
				}
			}
		}
	}
}

//----------------------------------------------------------------------------------------------
// Called to set up the first level
//----------------------------------------------------------------------------------------------
void MyProject::SetLevelOne()
{
	level1[0] = new Brick[8];
	level1[1] = new Brick[8];
	level1[2] = new Brick[8];
	level1[3] = new Brick[8];
	level1[4] = new Brick[7];
	level1[5] = new Brick[7];

	delete rowLengths;
	rowLengths = NULL;
	rowLengths = new int[MAX_ROWS] { 8, 8, 8, 8, 7, 7 };
	
	for (int i = 0; i < MAX_ROWS; i++)
	{
		int brickHeight = testBrick.GetHeight();
		int brickWidth = testBrick.GetWidth();

		// calculate column positions
		float columnSpace = clientWidth * 0.4;
		float heightGap = (columnSpace - (MAX_ROWS * brickHeight)) / (MAX_ROWS + 1);
		float yPos = (heightGap * (i + 1)) + (brickHeight * i) + (brickHeight * 0.5) + (clientHeight * 0.05);

		//calculate row positions
		float rowSpace = clientWidth * 0.9;
		float widthGap = (rowSpace - (rowLengths[i] * brickWidth)) / (rowLengths[i] + 1);

		for (int j = 0; j < rowLengths[i]; j++)
		{
			float xPos = (widthGap * (j + 1)) + (brickWidth * j) + (brickWidth * 0.5) + (clientWidth * 0.05);

			float specialChance = RandFloat() * 100;

			Brick::BrickType type;
			TextureType* texture;

			if (specialChance <= 5)
			{
				type = Brick::IncHealth;
				texture = &brickHealthTex;
			}
			else if (specialChance <= 10)
			{
				type = Brick::AmpSpeed;
				texture = &brickSpeedTex;
			}
			else if (specialChance <= 15)
			{
				type = Brick::ScaleDown;
				texture = &brickScaleTex;
			}
			else
			{
				type = Brick::Base;
				texture = &brickTex;
			}

			int health = 1;
			if (i < 2)
				health = 2;

			level1[i][j].Initialize(texture, Vector2(xPos, yPos), 0, 0.15, Colors::White.v, 0, type, health, 0, clientWidth * 0.95, clientWidth * 0.05);
			level1[i][j].SetHealthTexture();
		}
	}
}

//----------------------------------------------------------------------------------------------
// Called to set up the second level
//----------------------------------------------------------------------------------------------
void MyProject::SetLevelTwo()
{
	level2[0] = new Brick[8];
	level2[1] = new Brick[7];
	level2[2] = new Brick[8];
	level2[3] = new Brick[7];
	level2[4] = new Brick[6];
	level2[5] = new Brick[8];

	delete rowLengths;
	rowLengths = NULL;
	rowLengths = new int[MAX_ROWS] { 8, 7, 8, 7, 6, 6 };

	for (int i = 0; i < MAX_ROWS; i++)
	{
		int brickHeight = testBrick.GetHeight();
		int brickWidth = testBrick.GetWidth();

		// calculate column positions
		float columnSpace = clientWidth * 0.4;
		float heightGap = (columnSpace - (MAX_ROWS * brickHeight)) / (MAX_ROWS + 1);
		float yPos = (heightGap * (i + 1)) + (brickHeight * i) + (brickHeight * 0.5) + (clientHeight * 0.05);

		//calculate row positions
		float rowSpace = clientWidth * 0.9;
		float widthGap = (rowSpace - (rowLengths[i] * brickWidth)) / (rowLengths[i] + 1);

		for (int j = 0; j < rowLengths[i]; j++)
		{
			float xPos = (widthGap * (j + 1)) + (brickWidth * j) + (brickWidth * 0.5) + (clientWidth * 0.05);

			float specialChance = RandFloat() * 100;

			Brick::BrickType type;
			TextureType* texture;

			if (specialChance <= 5)
			{
				type = Brick::IncHealth;
				texture = &brickHealthTex;
			}
			else if (specialChance <= 10)
			{
				type = Brick::AmpSpeed;
				texture = &brickSpeedTex;
			}
			else if (specialChance <= 15)
			{
				type = Brick::ScaleDown;
				texture = &brickScaleTex;
			}
			else
			{
				type = Brick::Base;
				texture = &brickTex;
			}

			int health = 1;
			if (i < 1)
				health = 3;
			else if (i < 3)
				health = 2;

			level2[i][j].Initialize(texture, Vector2(xPos, yPos), 0, 0.15, Colors::White.v, 0, type, health, 0, clientWidth * 0.95, clientWidth * 0.05);
			level2[i][j].SetHealthTexture();
		}
	}
}

//----------------------------------------------------------------------------------------------
// Called to set up the third level
//----------------------------------------------------------------------------------------------
void MyProject::SetLevelThree()
{
	level3[0] = new Brick[8];
	level3[1] = new Brick[2];
	level3[2] = new Brick[7];
	level3[3] = new Brick[6];
	level3[4] = new Brick[6];
	level3[5] = new Brick[1];

	delete rowLengths;
	rowLengths = NULL;
	rowLengths = new int[MAX_ROWS] { 8, 2, 7, 6, 6, 1 };

	for (int i = 0; i < MAX_ROWS; i++)
	{
		int brickHeight = testBrick.GetHeight();
		int brickWidth = testBrick.GetWidth();

		// calculate column positions
		float columnSpace = clientWidth * 0.4;
		float heightGap = (columnSpace - (MAX_ROWS * brickHeight)) / (MAX_ROWS + 1);
		float yPos = (heightGap * (i + 1)) + (brickHeight * i) + (brickHeight * 0.5) + (clientHeight * 0.05);

		//calculate row positions
		float rowSpace = clientWidth * 0.9;
		float widthGap = (rowSpace - (rowLengths[i] * brickWidth)) / (rowLengths[i] + 1);

		for (int j = 0; j < rowLengths[i]; j++)
		{
			float xPos = (widthGap * (j + 1)) + (brickWidth * j) + (brickWidth * 0.5) + (clientWidth * 0.05);

			float specialChance = RandFloat() * 100;

			Brick::BrickType type;
			TextureType* texture;

			if (specialChance <= 5)
			{
				type = Brick::IncHealth;
				texture = &brickHealthTex;
			}
			else if (specialChance <= 10)
			{
				type = Brick::AmpSpeed;
				texture = &brickSpeedTex;
			}
			else if (specialChance <= 15)
			{
				type = Brick::ScaleDown;
				texture = &brickScaleTex;
			}
			else
			{
				type = Brick::Base;
				texture = &brickTex;
			}

			int health = 2;
			if (i < 3)
				health = 3;

			switch (i)
			{
			case 1:
				if (j == 0)
					level3[i][j].Initialize(texture, Vector2(xPos, yPos), 0, 0.15, Colors::White.v, 0, type, health, 240, clientWidth * 0.5, clientWidth * 0.05);
				else
					level3[i][j].Initialize(texture, Vector2(xPos, yPos), 0, 0.15, Colors::White.v, 0, type, health, 230, clientWidth * 0.95, clientWidth * 0.5);
				break;
			case 5:
				level3[i][j].Initialize(texture, Vector2(xPos, yPos), 0, 0.15, Colors::White.v, 0, type, health, 100, clientWidth * 0.95, clientWidth * 0.05);
				break;
			default:
				level3[i][j].Initialize(texture, Vector2(xPos, yPos), 0, 0.15, Colors::White.v, 0, type, health, 0, clientWidth * 0.95, clientWidth * 0.05);
				break;
			}
			
			level3[i][j].SetHealthTexture();
		}
	}
}