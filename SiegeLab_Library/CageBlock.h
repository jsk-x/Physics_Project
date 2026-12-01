#pragma once
#include "Block.h"

class CageBlock : public GameEntity
{
	void configurePhysics() override;
	void draw() override;
};