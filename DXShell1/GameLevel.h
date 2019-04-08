#pragma once

#include "Graphics.h"
#include "SpriteSheet.h"
#include "Player.h"


class GameLevel
{
protected:
	static Graphics* gfx;

public:
	static void Init(Graphics* graphics)
	{
		gfx = graphics;
	}

	virtual void Load() = 0;
	virtual void Unload() = 0;
	virtual void Update(Player *p) = 0;
	virtual void Render() = 0;
};