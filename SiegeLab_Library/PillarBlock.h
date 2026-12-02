#pragma once

#include "Block.h"

class PillarBlock : public Block
{
public:
    void configurePhysics() override;
    void draw() override;
};