#pragma once
#include "cyclone\body.h"
#include "GameEntity.h"
#include "Launcher.h"
#include "ShotSettings.h"
#include <cyclone/collide_fine.h>
#include "raylib.h"

class TrajectoryPredictor
{
public:
	void predictUntilFirstContact(game::ShotSettings settings);
	
};
