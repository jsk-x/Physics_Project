#include "pch.h"
#include "framework.h"

#include "Game.h"
#include "InputController.h"
#include "CameraManager.h"
#include "ObjPool.h"
#include "Launcher.h"
#include "Projectile.h"
#include "StandardProjectile.h"
#include "HeavyProjectile.h"
#include "LevelBuilder.h"
#include "TrajectoryPredictor.h"
#include "ObstacleSnapshot.h"

#include "raylib.h"

#include <optional>
#include <vector>

void Game::Run()
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

    const int width = 800;
    const int height = 600;

    InitWindow(width, height, "Hello Raylib");

    // Pool de deux projectiles
    game::ObjectPool<Projectile, 2> pool;

    const game::EntityId standardId =
        pool.create<StandardProjectile>();

    const game::EntityId heavyId =
        pool.create<HeavyProjectile>();

    // Lanceur
    game::Launcher launcher({ 0.0f, 1.5f, 0.0f });

    // Caméra et contrôles
    CameraManager cams;
    InputController inputs;

    // Construction du niveau
    LevelBuilder level;
    level.buildPillarCube();

    // Prédicteur de trajectoire
    game::TrajectoryPredictor trajectoryPredictor;

    DisableCursor();
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime();

        // Récupération des entrées
        InputController::InputsSnapshot snap = inputs.capture();

        // Mise à jour de la caméra
        cams.update(snap, dt);

        // Paramètres actuels du tir
        game::ShotSettings currentShot =
            launcher.shotSettings();

        // Récupération des obstacles
        const std::vector<game::ObstacleSnapshot> obstacles =
            level.getObstacleSnapshots();

        // Calcul de la trajectoire fantôme
        const std::vector<cyclone::Vector3> trajectory =
            trajectoryPredictor.predictUntilFirstContact(
                currentShot,
                obstacles
            );

        // Gestion du lanceur
        std::optional<game::ShotSettings> shot =
            launcher.aim(snap, dt);

        if (shot.has_value())
        {
            const game::EntityId id =
                shot->projectileKind == game::ProjectileKind::Standard
                ? standardId
                : heavyId;

            Projectile* projectile = pool.get(id);

            if (projectile != nullptr && !projectile->isActive())
            {
                projectile->fire(*shot);
            }
        }

        // Affichage
        BeginDrawing();
        ClearBackground(WHITE);

        BeginMode3D(cams.getCamera());

        // Affichage du niveau
        level.draw();

        // Affichage de la trajectoire fantôme
        for (const cyclone::Vector3& point : trajectory)
        {
            DrawSphere({(float)point.x, (float)point.y, (float)point.z}, 0.06f, GOLD);
        }

        // Mise à jour et affichage des projectiles
        pool.forEach([dt](Projectile* projectile)
            {
                projectile->update(dt);
                projectile->draw();
            });

        DrawGrid(10, 1.0f);

        EndMode3D();

        EndDrawing();
    }

    CloseWindow();
}