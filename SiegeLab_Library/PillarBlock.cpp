#include "PillarBlock.h"

PillarBlock::PillarBlock()
    : Block(GRAY, DARKGRAY)
{
}

void PillarBlock::configurePhysics()
{
    setupBox({ 0.5f, 1.5f, 0.5f }, 3.0f, { 5.0f, 1.5f, 0.0f });
}

void PillarBlock::unregisterColliders()
{
    Block::unregisterColliders();
}
