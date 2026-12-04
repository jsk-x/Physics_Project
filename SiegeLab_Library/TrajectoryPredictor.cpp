#include "TrajectoryPredictor.h"
#include "GhostBody.h"

namespace game {

    namespace {

        // Données Cyclone temporaires
        struct GhostObstacles {
            std::vector<cyclone::CollisionPlane> planes;
            std::vector<cyclone::RigidBody> bodies;
            std::vector<cyclone::CollisionBox> boxes;
        };

        cyclone::CollisionPlane makePlane(const ObstacleSnapshot& s)
        {
            cyclone::CollisionPlane plane;
            plane.direction = cyclone::Vector3(0, 1, 0);
            plane.offset = s.position.y;
            return plane;
        }

        void addBox(const ObstacleSnapshot& s, GhostObstacles& ghost)
        {
            ghost.bodies.emplace_back();
            cyclone::RigidBody& body = ghost.bodies.back();
            body.setInverseMass(0);
            body.setPosition(s.position.x, s.position.y, s.position.z);
            body.setOrientation(s.orientation.w, s.orientation.x,
                s.orientation.y, s.orientation.z);
            body.calculateDerivedData();

            cyclone::CollisionBox box;
            box.body = &body;
            box.halfSize = cyclone::Vector3(s.halfSize.x, s.halfSize.y,
                s.halfSize.z);
            box.calculateInternals();
            ghost.boxes.push_back(box);
        }

        GhostObstacles buildObstacles(
            const std::vector<ObstacleSnapshot>& obstacles)
        {
            GhostObstacles ghost;

            ghost.bodies.reserve(obstacles.size());
            ghost.boxes.reserve(obstacles.size());

            for (const ObstacleSnapshot& s : obstacles)
            {
                if (s.isGround)
                    ghost.planes.push_back(makePlane(s));
                else
                    addBox(s, ghost);
            }
            return ghost;
        }

        bool touchesAny(const cyclone::CollisionSphere& sphere,
            const GhostObstacles& ghost)
        {
            cyclone::Contact contacts[8];
            cyclone::CollisionData data;
            data.contactArray = contacts;
            data.friction = 0;
            data.restitution = 0;
            data.tolerance = 0;
            for (const cyclone::CollisionPlane& plane : ghost.planes)
            {
                data.reset(8);

                cyclone::Vector3 position = sphere.getAxis(3);

                if (position.y - sphere.radius <= plane.offset) // à corriger
                    return true;
            }

            for (const cyclone::CollisionBox& box : ghost.boxes)
            {
                data.reset(8);
                if (cyclone::CollisionDetector::boxAndSphere(
                    box, sphere, &data) > 0)
                    return true;
            }
            return false;
        }

    }

    std::vector<cyclone::Vector3> TrajectoryPredictor::predictUntilFirstContact(
        ShotSettings& settings,
        const std::vector<ObstacleSnapshot>& obstacles,
        int maxSteps) const
    {
        GhostBody ghost(settings);
        cyclone::Vector3 start = ghost.position();

        const GhostObstacles scene = buildObstacles(obstacles);

        std::vector<cyclone::Vector3> path;
        path.push_back(ghost.position());

        for (int step = 0; step < maxSteps; ++step)
        {
            ghost.step(kStep);

            cyclone::Vector3 current = ghost.position();

            path.push_back(ghost.position());
            if (touchesAny(ghost.collider(), scene))
                return path;
        }
        return path;
    }

}
