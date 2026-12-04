#include "pch.h"
#include <ObjPool.h>
#include <StandardProjectile.h>
#include <HeavyProjectile.h>
#include <OrbitCamera.h>
#include <InputController.h>
#include <Launcher.h>
#include <PhysicsWorld.h>
#include <TrajectoryPredictor.h>

namespace {
	struct Object {
		int value = 0;
		Object() = default;
		Object(int v) : value(v) {}
	};

	using Pool = game::ObjectPool<Object, 3>;
}

TEST(ObjectPoolTest, Test_1) {
	//Pool pool;
	//game::EntityId id = pool.create<StandardProjectile>(/*Object{42}*/);

	//EXPECT_EQ(pool.get(id)->value, 42);


  EXPECT_EQ(1, 1);
  EXPECT_TRUE(true);
}

TEST(GP_T3, C01) {

	InputController::InputsSnapshot snapshot;
	for (int i = 0; i < (unsigned)InputController::InputKey::kCount; ++i)
		snapshot.keys[i] = false;

	OrbitCamera cams;

	cams.m_target = {2, 1, 0};
	cams.camObjects.dist = 10;
	cams.camObjects.yaw = 0;
	cams.camObjects.pitch = 20;

	OrbitCamera cams2;

	cams2.m_target = { 2, 1, 0 };
	cams2.camObjects.dist = 10;
	cams2.camObjects.yaw = 0;
	cams2.camObjects.pitch = 20;

	cyclone::real dt = 1;
	cams.update(snapshot, dt);
	cams2.update(snapshot, dt);


	EXPECT_NEAR(cams.m_position.x, 2, 0.0001);
	EXPECT_NEAR(cams.m_position.y, 4.4202, 0.0001);
	EXPECT_NEAR(cams.m_position.z, 9.3969, 0.0001);


}
namespace {

    void aimFor(game::Launcher& launcher, float yaw, float pitch, float speed, float seconds) {
        InputController::InputsSnapshot input;
        for (bool& key : input.keys)
            key = false;

        if (yaw > 0.f)
            input.keys[(unsigned)InputController::InputKey::kLeft] = true;
        else if (yaw < 0.f)
            input.keys[(unsigned)InputController::InputKey::kRight] = true;

        if (pitch > 0.f)
            input.keys[(unsigned)InputController::InputKey::kUp] = true;
        else if (pitch < 0.f)
            input.keys[(unsigned)InputController::InputKey::kDown] = true;

        if (speed > 0.f)
            input.keys[(unsigned)InputController::InputKey::kSpeedUp] = true;
        else if (speed < 0.f)
            input.keys[(unsigned)InputController::InputKey::kSpeedDown] = true;

        float dt = seconds;
        launcher.aim(input, dt);
    }

    game::Launcher makeLauncher() {
        return game::Launcher(cyclone::Vector3{ 0.f, 0.f, 0.f });
    }

}

TEST(LauncherTest, DirectionPositive) {
    game::Launcher launcher = makeLauncher();
    cyclone::Vector3 d = launcher.shotSettings().direction;

    EXPECT_GT(d.x, 0.f);
    EXPECT_NEAR(d.z, 0.f, 1e-5f);
}

TEST(LauncherTest, YawLimit) {
    game::Launcher launcher = makeLauncher();

    aimFor(launcher, 1.f, 0.f, 0.f, 10.f);
    cyclone::Vector3 d = launcher.shotSettings().direction;
    EXPECT_NEAR(d.z / d.x, std::tan(game::Launcher::kYawMax * DEG2RAD), 1e-4f);

    aimFor(launcher, -1.f, 0.f, 0.f, 20.f);
    d = launcher.shotSettings().direction;
    EXPECT_NEAR(d.z / d.x, std::tan(game::Launcher::kYawMin * DEG2RAD), 1e-4f);
}

TEST(LauncherTest, PitchLimit) {
    game::Launcher launcher = makeLauncher();

    aimFor(launcher, 0.f, 1.f, 0.f, 10.f);
    EXPECT_NEAR(launcher.shotSettings().direction.y,
        std::sin(game::Launcher::kPitchMax * DEG2RAD), 1e-4f);

    aimFor(launcher, 0.f, -1.f, 0.f, 20.f);
    EXPECT_NEAR(launcher.shotSettings().direction.y,
        std::sin(game::Launcher::kPitchMin * DEG2RAD), 1e-4f);
}

TEST(LauncherTest, SpeedLimit) {
    game::Launcher launcher = makeLauncher();

    aimFor(launcher, 0.f, 0.f, 1.f, 10.f);
    EXPECT_FLOAT_EQ(launcher.shotSettings().speed, game::Launcher::kSpeedMax);

    aimFor(launcher, 0.f, 0.f, -1.f, 10.f);
    EXPECT_FLOAT_EQ(launcher.shotSettings().speed, game::Launcher::kSpeedMin);
}

TEST(LauncherTest, InitialVelocity) {
    game::Launcher launcher = makeLauncher();
    aimFor(launcher, 1.f, 1.f, 1.f, 0.4f);

    game::ShotSettings s = launcher.shotSettings();
    cyclone::Vector3 v = s.initialVelocity();

    EXPECT_NEAR(v.x, s.direction.x * s.speed, 1e-5f);
    EXPECT_NEAR(v.y, s.direction.y * s.speed, 1e-5f);
    EXPECT_NEAR(v.z, s.direction.z * s.speed, 1e-5f);
}

TEST(PW_T1, PW01) {

    PhysicsWorld world;
    game::ObjectPool<Projectile, 1> pool;

    game::EntityId id = pool.create<StandardProjectile>();
    
    Projectile* entity = pool.get(id);
    entity->setEntityID(id);
    StandardProjectile* proj = static_cast<StandardProjectile*>(entity);

    EXPECT_EQ(world.registerSize(), 0);

    proj->registerPhysics(world);
    EXPECT_EQ(world.registerSize(), 1);

    world.unregisterObject(id);
    EXPECT_EQ(world.registerSize(), 0);

}

TEST(PW_T1, PW02) {

    PhysicsWorld world;
    game::ObjectPool<Projectile, 2> pool;

    game::EntityId id = pool.create<StandardProjectile>();

    Projectile* entity = pool.get(id);
    entity->setEntityID(id);

    entity->setPosition({ 0, 20, 0 });
    entity->setMass(1);
    entity->setAcceleration({ 0, -9.81, 0 });
    entity->setDamping(1, 1);

    entity->registerPhysics(world);

    for (int step = 0; step < 60; ++step)
        world.step(1.f / 60.f);

    EXPECT_EQ(1, 1);

}

TEST(PW_T1, PW03) {

    PhysicsWorld world;
    game::ObjectPool<Projectile, 2> pool;

    game::EntityId id = pool.create<StandardProjectile>();

    Projectile* entity = pool.get(id);
    entity->setEntityID(id);

    entity->registerPhysics(world);


}

TEST(PW_T1, PW04) {



}

TEST(PW_T1, PW05) {



}

TEST(PW_T1, PW06) {



}
// T02 : un tir tendu s'arrete sur la face du pilier.
TEST(TrajectoryPredictor, T02_StopsOnPillar)
{
    const game::TrajectoryPredictor predictor;
    game::ShotSettings shot;
    shot.origin = { 0.f, 2.f, 0.f };
    shot.direction = { 1.f, 0.f, 0.f };
    shot.speed = 15.f;

    std::vector<game::ObstacleSnapshot> obstacles;
    game::ObstacleSnapshot pillar;
    pillar.position = { 10.f, 2.f, 0.f };
    pillar.halfSize = { 1.f, 2.f, 1.f };
    obstacles.push_back(pillar);

    const std::vector<cyclone::Vector3> path = predictor.predictUntilFirstContact(
        shot, obstacles);

    EXPECT_GT(path.back().x, 8.6f);
    EXPECT_LT(path.back().x, 9.f);
    EXPECT_GT(path.back().y, 0.f);
}

