#include "Projectile.h"
#include "raylib.h"

Projectile::Projectile()
{
    m_sphere.body = &m_body;
}

void Projectile::fire(game::ShotSettings& settings)
{
    configurePhysics();
    launchBody(settings);
    m_sphere.calculateInternals();
    m_lifetime = 5.0f;
}

void Projectile::launchBody(game::ShotSettings& settings)
{
    const cyclone::Vector3 origin = settings.origin;
    const cyclone::Vector3 velocity = settings.initialVelocity();

    m_body.setPosition(origin.x, origin.y, origin.z);
    m_body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
    m_body.setVelocity(velocity.x, velocity.y, velocity.z);
    m_body.setRotation(0.0f, 0.0f, 0.0f);
    m_body.clearAccumulators();
    m_body.setCanSleep(false);
    m_body.setAwake(true);
    m_body.calculateDerivedData();
}

void Projectile::update(float dt)
{
    if (!isActive())
        return;

    m_body.integrate(dt);
    m_sphere.calculateInternals();
    m_lifetime -= dt;
}

void Projectile::draw() const
{
    if (!isActive())
        return;

    const cyclone::Vector3 p = m_body.getPosition();
    const Vector3 position{ static_cast<float>(p.x),
        static_cast<float>(p.y), static_cast<float>(p.z) };

    DrawSphere(position, static_cast<float>(m_sphere.radius), color);
}

void Projectile::registerPhysics(PhysicsWorld& world)
{
    m_world = &world;
    world.registerSphere(m_id, m_body, m_sphere);
}

void Projectile::unregisterColliders()
{
    if (m_world != nullptr)
        m_world->unregisterObject(m_id);
}

void Projectile::reset()
{
    m_lifetime = 0.0f;
}
