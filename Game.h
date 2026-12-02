#pragma once
#include <vector>
#include "Box.h"
#include "Ball.h"

class Game
{
	// scoped enum to track win/lose state render
	enum class GameState
	{
		Playing,
		Won,
		Lost
	};

	Ball ball;
	Box paddle;
	std::vector<Box> bricks;
	GameState gameState = GameState::Playing;

public:
	Game();
	bool Update();
	void Render() const;
	void Reset();
	void ResetBall();
	void CheckCollision();
};