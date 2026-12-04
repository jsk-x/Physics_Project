#include "Block.h"

Block::Block(Color fill, Color wire)
    : m_fill(fill), m_wire(wire)
{
}

void Block::registerPhysics(PhysicsWorld& world)
{
    m_world = &world;
    world.registerBox(m_id, m_body, m_box);
    m_box.body = &m_body;
    m_body.calculateDerivedData();
    m_box.calculateInternals();
}

void Block::setupBox(const cyclone::Vector3& halfSize,
    cyclone::real mass,
    const cyclone::Vector3& position)
{
    m_box.halfSize = halfSize;
    setupMass(mass);
    setupMotion(position);

    m_body.calculateDerivedData();
    m_box.body = &m_body;
    m_box.calculateInternals();
}

void Block::setupMass(cyclone::real mass)
{
    m_body.setMass(mass);

    cyclone::Matrix3 inertia;
    inertia.setBlockInertiaTensor(m_box.halfSize, mass);
    m_body.setInertiaTensor(inertia);
}

void Block::setupMotion(const cyclone::Vector3& position)
{
    m_body.setPosition(position);
    m_body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
    m_body.setVelocity(0.0f, 0.0f, 0.0f);
    m_body.setRotation(0.0f, 0.0f, 0.0f);
    m_body.setAcceleration(0.0f, -9.81f, 0.0f);
    m_body.setDamping(0.98f, 0.85f);
    m_body.setCanSleep(true);
    m_body.setAwake(true);
}

void Block::draw() const
{
    const cyclone::Vector3 p = m_body.getPosition();
    const Vector3 position{ static_cast<float>(p.x),
        static_cast<float>(p.y), static_cast<float>(p.z) };

    const float width = static_cast<float>(m_box.halfSize.x * 2);
    const float height = static_cast<float>(m_box.halfSize.y * 2);
    const float length = static_cast<float>(m_box.halfSize.z * 2);

    DrawCube(position, width, height, length, m_fill);
    DrawCubeWires(position, width, height, length, m_wire);
}

void Block::unregisterColliders()
{
    if (m_world != nullptr)
        m_world->unregisterObject(m_id);
}
