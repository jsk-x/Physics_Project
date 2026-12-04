#pragma once
#include "InputController.h"
#include "raylib.h"

class ICameraController
{
public:
	 
	virtual void update(InputController::InputsSnapshot &input, float dt) = 0;
	virtual Camera3D getCamera() = 0;
	virtual void reset() = 0;

};

