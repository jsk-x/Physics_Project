#include "CubeBlock.h"

CubeBlock::CubeBlock()
    : Block(BLUE, SKYBLUE)
{
}

void CubeBlock::configurePhysics()
{
    setupBox({ 0.5f, 0.5f, 0.5f }, 1.5f, { 5.0f, 3.5f, 0.0f });
}

void CubeBlock::unregisterColliders()
{
    Block::unregisterColliders();
}
