#pragma once

#include "Block.h"

class CubeBlock : public Block
{
public:
    void configurePhysics() override;
    void draw() override;
};