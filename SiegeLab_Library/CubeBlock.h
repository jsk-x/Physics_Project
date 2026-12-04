#pragma once
#include "Block.h"

class CubeBlock : public Block
{
public:
    CubeBlock();
    void configurePhysics() override;
    void unregisterColliders() override;
};