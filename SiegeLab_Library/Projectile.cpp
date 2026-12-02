
#include "Projectile.h"
#include "ProjectileProfile.h"

Projectile::Projectile()
{
    m_sphere.body = &m_body;
    color = RED;
}

void Projectile::fire(game::ShotSettings settings)
{
    configurePhysics();

    m_body.setPosition(
        settings.origin.x,
        settings.origin.y,
        settings.origin.z
    );

    Vector3 velocity = settings.initialVelocity();

    m_body.setVelocity(
        velocity.x,
        velocity.y,
        velocity.z
    );

    m_body.setRotation(0.0f, 0.0f, 0.0f);
    m_body.setAwake(true);
    m_body.calculateDerivedData();

    m_sphere.body = &m_body;
    m_sphere.calculateInternals();

    m_lifetime = 5.0f;
}

void Projectile::update(float dt)
{
    if (m_lifetime <= 0.0f)
        return;

    m_body.integrate(dt);
    m_body.calculateDerivedData();

    m_sphere.calculateInternals();

    m_lifetime -= dt;
}

void Projectile::draw()
{
    if (m_lifetime <= 0.0f)
        return;

    cyclone::Vector3 cyclonePosition = m_body.getPosition();

    Vector3 position(
        cyclonePosition.x,
        cyclonePosition.y,
        cyclonePosition.z
    );

    DrawSphere(position, m_sphere.radius, color);
}

void Projectile::registerPhysics(cyclone::World& world)
{
    (void)world;
}

void Projectile::reset()
{
    m_lifetime = 0.0f;
}