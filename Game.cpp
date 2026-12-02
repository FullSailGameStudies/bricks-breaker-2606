#include "stdafx.h"
#include "Game.h"

Game::Game()
{
	Reset();
}

void Game::Reset()
{
	gameState = GameState::Playing;
	bricks.clear();

	Console::SetWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	Console::CursorVisible(false);
	paddle.width = 12;
	paddle.height = 2;
	paddle.x_position = 32;
	paddle.y_position = 30;

	ball.visage = 'O';
	ball.color = ConsoleColor::Cyan;
	ResetBall();

	// dynamically calculate horizontal spacing so 5 bricks fit evenly on screen
	const int brickCount = 5;
	const int brickWidth = 10;
	const int spacing = (WINDOW_WIDTH - (brickCount * brickWidth)) / (brickCount + 1);

	for (int i = 0; i < brickCount; ++i)
	{
		Box newBrick;
		newBrick.width = brickWidth;
		newBrick.height = 2;
		newBrick.x_position = spacing + i * (brickWidth + spacing);
		newBrick.y_position = 5;
		newBrick.doubleThick = true;
		newBrick.color = ConsoleColor::DarkCyan;

		//store each brick value in vector
		bricks.push_back(newBrick);
	}
}

void Game::ResetBall()
{
	ball.x_position = paddle.x_position + paddle.width / 2;
	ball.y_position = paddle.y_position - 1;
	ball.x_velocity = rand() % 2 ? 1 : -1;
	ball.y_velocity = -1;
	ball.moving = false;
}

bool Game::Update()
{
	if (GetAsyncKeyState(VK_ESCAPE) & 0x1)
		return false;

	if (GetAsyncKeyState(VK_RIGHT) && paddle.x_position < WINDOW_WIDTH - paddle.width)
		paddle.x_position += 2;

	if (GetAsyncKeyState(VK_LEFT) && paddle.x_position > 0)
		paddle.x_position -= 2;

	if (GetAsyncKeyState(VK_SPACE) & 0x1)
		ball.moving = !ball.moving;

	if (GetAsyncKeyState('R') & 0x1)
		Reset();

	ball.Update();
	CheckCollision();
	return true;
}

//  All rendering, including text, should occur in the Render function
void Game::Render() const
{
	Console::Lock(true);
	Console::Clear();
	
	paddle.Draw();
	ball.Draw();

	// iterating by const refs to avoid unnecessary box copies during render
	for (const Box& currentBrick : bricks)
	{
		currentBrick.Draw();
	}

	// text output set in redner "Obviously" - professor Snape
	if (gameState == GameState::Won)
	{
		const char* winMsg = "You win! Press 'R' to play again";
		Console::SetCursorPosition((WINDOW_WIDTH - 33) / 2, WINDOW_HEIGHT / 2);
		Console::ForegroundColor(ConsoleColor::Green);
		std::cout << winMsg;
	}
	else if (gameState == GameState::Lost)
	{
		const char* loseMsg = "You lose. Press 'R' to play again.";
		Console::SetCursorPosition((WINDOW_WIDTH - 34) / 2, WINDOW_HEIGHT / 2);
		Console::ForegroundColor(ConsoleColor::Red);
		std::cout << loseMsg;
	}

	Console::Lock(false);
}

void Game::CheckCollision()
{
	// check the balls position with each active brick 
	for (size_t i = 0; i < bricks.size(); ++i)
	{
		if (bricks[i].Contains(ball.x_position + ball.x_velocity, ball.y_position + ball.y_velocity))
		{
			bricks[i].color = ConsoleColor(bricks[i].color - 1);
			ball.y_velocity *= -1;
			// erase brick after 3 collision so no ghost collisions occurs
			if (bricks[i].color == ConsoleColor::Black)
			{
				bricks.erase(bricks.begin() + i);
			}
			break;
		}
	}

	// check for win con immediatly after brick uodate so ball pauses on final hit
	if (bricks.empty())
	{
		ball.moving = false;
		gameState = GameState::Won;
	}

	if (paddle.Contains(ball.x_position + ball.x_velocity, ball.y_velocity + ball.y_position))
	{
		ball.y_velocity *= -1;
	}

	// detects if ball reaches bottom of screen to trigger lose state
	if (ball.y_position >= WINDOW_HEIGHT - 1)
	{
		ball.moving = false;
		gameState = GameState::Lost;
	}
};
