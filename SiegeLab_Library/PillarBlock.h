#pragma once
#include "Block.h"

class PillarBlock : public Block
{
public:
    PillarBlock();
    void configurePhysics() override;
    void unregisterColliders() override;
};