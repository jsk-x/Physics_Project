#pragma once

#include "Block.h"

class CageBlock : public Block
{
public:
    float breakThreshold;

    void configurePhysics() override;
    void draw() const override;
};