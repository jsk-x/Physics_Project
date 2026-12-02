
#include "PillarBlock.h"
#include "raylib.h"

void PillarBlock::configurePhysics()
{
    // Dimensions : 1 x 3 x 1
    m_box.halfSize = cyclone::Vector3(0.5f, 1.5f, 0.5f);

    // Masse
    m_body.setMass(3.0f);

    // Inertie adaptée à une boîte
    cyclone::Matrix3 inertia;
    inertia.setBlockInertiaTensor(m_box.halfSize, 3.0f);
    m_body.setInertiaTensor(inertia);

    // Position initiale
    m_body.setPosition(5.0f, -1.45f, 0.0f);

    // Orientation initiale
    m_body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);

    // Vitesse initiale
    m_body.setVelocity(0.0f, 0.0f, 0.0f);
    m_body.setRotation(0.0f, 0.0f, 0.0f);

    // Gravité
    m_body.setAcceleration(0.0f, -9.81f, 0.0f);

    // Amortissement
    m_body.setDamping(0.98f, 0.85f);

    m_body.setCanSleep(true);
    m_body.setAwake(true);

    m_body.calculateDerivedData();

    m_box.body = &m_body;
    m_box.calculateInternals();
}

void PillarBlock::draw()
{
    cyclone::Vector3 position = m_body.getPosition();

    Vector3 raylibPosition = {
        static_cast<float>(position.x),
        static_cast<float>(position.y),
        static_cast<float>(position.z)
    };

    DrawCube(
        raylibPosition,
        m_box.halfSize.x * 2.0f,
        m_box.halfSize.y * 2.0f,
        m_box.halfSize.z * 2.0f,
        GRAY
    );

    DrawCubeWires(
        raylibPosition,
        m_box.halfSize.x * 2.0f,
        m_box.halfSize.y * 2.0f,
        m_box.halfSize.z * 2.0f,
        DARKGRAY
    );
}
