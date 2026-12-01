#include "stdafx.h"
#include "Game.h"
#include <cstring>

Game::Game()
{
	Reset();
}

void Game::Reset()
{
	lost = false;
	Console::SetWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	Console::CursorVisible(false);
	paddle.width = 12;
	paddle.height = 2;
	paddle.x_position = 32;
	paddle.y_position = 30;

	ball.visage = 'O';
	ball.color = ConsoleColor::Cyan;
	ResetBall();

	// TODO #2 - Add this brick and 4 more bricks to the vector
	bricks.clear();
	for (int index = 0; index < 5; ++index)
	{
		Box brick;
		brick.width = 10;
		brick.height = 2;
		brick.x_position = 7 + index * 14;
		brick.y_position = 5;
		brick.doubleThick = true;
		brick.color = ConsoleColor::DarkGreen;
		bricks.push_back(brick);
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

	if (lost || bricks.empty())
		return true;

	ball.Update();
	if (ball.moving)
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

	// TODO #3 - Update render to render all bricks
	for (const Box& brick : bricks)
	{
		brick.Draw();
	}

	if (lost || bricks.empty())
	{
		const char* message = lost
			? "You lose. Press R to play again."
			: "You win! Press R to play again.";

		const int x = (WINDOW_WIDTH - static_cast<int>(std::strlen(message))) / 2;
		Console::ForegroundColor(ConsoleColor::White);
		Console::SetCursorPosition(x, WINDOW_HEIGHT / 2);
		std::cout << message << std::flush;
	}

	Console::Lock(false);
}

void Game::CheckCollision()
{
	// TODO #4 - Update collision to check all bricks
	if (ball.y_position >= WINDOW_HEIGHT - 1)
	{
		lost = true;
		ball.moving = false;
		return;
	}

	for (auto brick = bricks.begin(); brick != bricks.end(); ++brick)
	{
		if (brick->Contains(ball.x_position + ball.x_velocity,
			ball.y_position + ball.y_velocity))
		{
			ball.y_velocity *= -1;
			++brick->hitsTaken;

			if (brick->hitsTaken == 3)
			{
				bricks.erase(brick);
			}

			break;
		}
	}

	if (bricks.empty())
	{
		ball.moving = false;
		return;
	}

		// TODO #5 - If the ball hits the same brick 3 times (color == black), remove it from the vector


	// TODO #6 - If no bricks remain, pause ball and display (render) victory text with R to reset


	if (paddle.Contains(ball.x_position + ball.x_velocity, ball.y_velocity + ball.y_position))
	{
		ball.y_velocity *= -1;
	}

	// TODO #7 - If ball touches bottom of window, pause ball and display (render) defeat text with R to reset
}
