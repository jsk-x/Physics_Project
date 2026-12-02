#include "Block.h"

void Block::registerPhysics(cyclone::World& world)
{
    m_box.body = &m_body;

    m_body.calculateDerivedData();
    m_box.calculateInternals();

    (void)world;
}