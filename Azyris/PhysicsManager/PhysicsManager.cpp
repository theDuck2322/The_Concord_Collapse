#include <PhysicsManager/PhysicsManager.h>
#include "PhysicsManager.h"
#include <Utils/Helpers.h>

namespace Az
{
    namespace physx
    {
        void PhysicsManager::InitBulletPhysics(const btVector3 &gravity)
        {
            m_Dispatcher.setCollisionConfiguration(&m_CollisionConfig);
            m_DynamicsWorld = btDiscreteDynamicsWorld(&m_Dispatcher, &m_Broadphase, &m_Solver, &m_CollisionConfig);
            m_DynamicsWorld.setGravity(gravity);
        }
        void PhysicsManager::Update(float dt, uint32_t iterations, float fixedTimestep)
        {
            m_DynamicsWorld.stepSimulation(dt, iterations, fixedTimestep);
        }
        size_t PhysicsManager::CreateBox(float mass, const glm::vec3 &pos, const glm::vec3 &halfExtents, bool disableDeactivation)
        {
            // Create shape
            btBoxShape *boxShape = new btBoxShape(btVector3(halfExtents.x, halfExtents.y, halfExtents.z));
            m_Shapes.push_back(boxShape);

            // Calculate inertia
            btVector3 localInertia(0, 0, 0);
            if (mass != 0.0f)
            {
                boxShape->calculateLocalInertia(mass, localInertia);
            }

            // Create transform
            btTransform startTransform;
            startTransform.setIdentity();
            startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));

            // Create motion state
            btDefaultMotionState *motionState = new btDefaultMotionState(startTransform);

            // Create rigid body
            btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, motionState, boxShape, localInertia);
            btRigidBody *body = new btRigidBody(rbInfo);
            if (disableDeactivation)
                body->setActivationState(DISABLE_DEACTIVATION);

            // Add to world
            m_DynamicsWorld.addRigidBody(body);
            m_Bodies.push_back(body);

            return m_CurrentID++;
        }
        size_t PhysicsManager::CreateSphere(float mass, const glm::vec3 &pos, float radius, bool disableDeactivation)
        {
            btSphereShape *sphereShape = new btSphereShape(radius);
            m_Shapes.push_back(sphereShape);

            btVector3 localInertia(0, 0, 0);
            if (mass != 0)
            {
                sphereShape->calculateLocalInertia(mass, localInertia);
            }

            btTransform startTransform;
            startTransform.setIdentity();
            startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));

            btMotionState *motionState = new btDefaultMotionState(startTransform);

            btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, motionState, sphereShape, localInertia);
            btRigidBody *body = new btRigidBody(rbInfo);
            if (disableDeactivation)
                body->setActivationState(DISABLE_DEACTIVATION);

            m_DynamicsWorld.addRigidBody(body);
            m_Bodies.push_back(body);

            return m_CurrentID++;
        }
        size_t PhysicsManager::CreateMeshCollider(const Az::Model &model)
        {
            btTriangleMesh *triangleMesh = new btTriangleMesh();
            for (auto &mesh : model.GetMeshes())
            {
                glm::mat4 model = mesh.GetLocalMatrix();

                auto verts = mesh.GetVertices();
                auto indices = mesh.GetIndices();

                for (size_t i = 0; i < indices.size(); i += 3)
                {
                    glm::vec3 v0 = glm::vec3(model * glm::vec4(verts[indices[i + 0]].Position, 1.0f));
                    glm::vec3 v1 = glm::vec3(model * glm::vec4(verts[indices[i + 1]].Position, 1.0f));
                    glm::vec3 v2 = glm::vec3(model * glm::vec4(verts[indices[i + 2]].Position, 1.0f));

                    triangleMesh->addTriangle(
                        btVector3(v0.x, v0.y, v0.z),
                        btVector3(v1.x, v1.y, v1.z),
                        btVector3(v2.x, v2.y, v2.z),
                        true);
                }
            }
            btBvhTriangleMeshShape *meshShape = new btBvhTriangleMeshShape(triangleMesh, true);
            btDefaultMotionState *meshMotionState =
                new btDefaultMotionState(btTransform(btQuaternion(0, 0, 0, 1), btVector3(0, 0, 0)));
            btRigidBody::btRigidBodyConstructionInfo meshCI(0.0f, meshMotionState, meshShape, btVector3(0, 0, 0));
            btRigidBody *meshRigidBody = new btRigidBody(meshCI);

            m_DynamicsWorld.addRigidBody(meshRigidBody);
            m_Bodies.push_back(meshRigidBody);
            m_Shapes.push_back(meshShape);
            m_TriangleMeshes.push_back(triangleMesh);

            return m_CurrentID++;
        }

        size_t PhysicsManager::CreateCapsule(float mass, const glm::vec3 &pos, float radius, float height, bool disableDeactivation, int upAxis)
        {
            // Create capsule shape
            btCapsuleShape *capsuleShape = nullptr;

            switch (upAxis)
            {
            case 0: // X-axis
                capsuleShape = new btCapsuleShapeX(radius, height);
                break;
            case 1: // Y-axis (default/vertical)
                capsuleShape = new btCapsuleShape(radius, height);
                break;
            case 2: // Z-axis
                capsuleShape = new btCapsuleShapeZ(radius, height);
                break;
            default:
                // Default to Y-axis if invalid
                capsuleShape = new btCapsuleShape(radius, height);
                break;
            }

            m_Shapes.push_back(capsuleShape);

            // Calculate inertia
            btVector3 localInertia(0, 0, 0);
            if (mass != 0.0f)
            {
                capsuleShape->calculateLocalInertia(mass, localInertia);
            }

            // Create transform
            btTransform startTransform;
            startTransform.setIdentity();
            startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));

            // Create motion state
            btDefaultMotionState *motionState = new btDefaultMotionState(startTransform);

            // Create rigid body
            btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, motionState, capsuleShape, localInertia);
            btRigidBody *body = new btRigidBody(rbInfo);

            if (disableDeactivation)
                body->setActivationState(DISABLE_DEACTIVATION);

            // Set additional properties for capsules
            body->setSleepingThresholds(0.1f, 0.1f);             // Better sleep thresholds for capsules
            body->setAngularFactor(btVector3(1.0f, 0.0f, 1.0f)); // Prevent rolling sideways

            // Add to world
            m_DynamicsWorld.addRigidBody(body);
            m_Bodies.push_back(body);

            return m_CurrentID++;
        }

        size_t PhysicsManager::CreateKinematicMeshCollider(Az::Mesh *mesh, void *userPtr, bool applyScaleAndPivot)
        {
            // Get local AABB
            glm::vec3 halfExtents = mesh->GetLocalHalfExtents();
            glm::vec3 center = mesh->GetCenter();

            if (applyScaleAndPivot)
            {
                // Apply mesh model matrix scale
                auto localMatrix = mesh->GetLocalMatrix();

                glm::vec3 scale;
                scale.x = glm::length(localMatrix[0]);
                scale.y = glm::length(localMatrix[1]);
                scale.z = glm::length(localMatrix[2]);
                halfExtents *= scale;

                // Compute pivot offset
                glm::vec4 meshCenter = localMatrix * glm::vec4(center, 1.0f);
                center = glm::vec3(meshCenter);
            }

            // Create Bullet box shape
            btBoxShape *shape = new btBoxShape(btVector3(halfExtents.x, halfExtents.y, halfExtents.z));

            // Compute world transform from final center
            btTransform transform;
            transform.setIdentity();
            transform.setOrigin(btVector3(center.x, center.y, center.z));

            btDefaultMotionState *motion = new btDefaultMotionState(transform);
            btRigidBody::btRigidBodyConstructionInfo ci(0.0f, motion, shape, btVector3(0, 0, 0));
            btRigidBody *body = new btRigidBody(ci);
            body->setCollisionFlags(body->getCollisionFlags() | btCollisionObject::CF_KINEMATIC_OBJECT);
            body->setActivationState(DISABLE_DEACTIVATION);

            body->setUserPointer(userPtr);
            m_DynamicsWorld.addRigidBody(body);
            m_Bodies.push_back(body);
            m_Shapes.push_back(shape);

            return m_CurrentID++;
        }

        size_t PhysicsManager::CreateConvexHullBody(Az::Mesh *mesh, float mass, bool disableDeactivation)
        {
            btConvexHullShape *hull = new btConvexHullShape();

            for (const auto &vertex : mesh->GetVertices())
            {
                glm::vec3 worldVertex = glm::vec3(mesh->GetLocalMatrix() * glm::vec4(vertex.Position, 1.0f));
                hull->addPoint(Az::ConvertGLMVec3(worldVertex));
            }
            hull->optimizeConvexHull();
            hull->initializePolyhedralFeatures();

            // hull->setLocalScaling();
            btVector3 inertia(0, 0, 0);
            if (mass != 0.0f)
                hull->calculateLocalInertia(mass, inertia);

            btTransform transform;
            transform.setIdentity();
            transform.setOrigin(Az::ConvertGLMVec3(mesh->GetCenter()));

            btDefaultMotionState *motionState = new btDefaultMotionState(transform);
            btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, motionState, hull, inertia);
            btRigidBody *body = new btRigidBody(rbInfo);

            if (disableDeactivation)
                body->setActivationState(DISABLE_DEACTIVATION);

            m_DynamicsWorld.addRigidBody(body);

            m_Bodies.push_back(body);
            m_Shapes.push_back(hull);

            return m_CurrentID++;
        }

        size_t PhysicsManager::CreateMeshColliderFromModel(Az::Model *model, float mass, bool disableDeactivation)
        {
            btCompoundShape *compoundShape = new btCompoundShape();

            for (auto &mesh : model->GetMeshes())
            {
                btConvexHullShape *hull = new btConvexHullShape();

                for (const auto &vertex : mesh.GetVertices())
                {
                    hull->addPoint(Az::ConvertGLMVec3(vertex.Position), false);
                }

                hull->recalcLocalAabb();
                hull->optimizeConvexHull();
                hull->initializePolyhedralFeatures();

                btTransform childTransform =
                    Az::mat4ToBtTransform(mesh.GetLocalMatrix());

                compoundShape->addChildShape(childTransform, hull);

                m_Shapes.push_back(hull);
            }

            // Calculate inertia
            btVector3 inertia(0, 0, 0);
            if (mass > 0.0f)
            {
                compoundShape->calculateLocalInertia(mass, inertia);
            }

            // Root transform (identity)
            btTransform startTransform;
            startTransform.setIdentity();

            btDefaultMotionState *motionState =
                new btDefaultMotionState(startTransform);

            btRigidBody::btRigidBodyConstructionInfo rbInfo(
                mass,
                motionState,
                compoundShape,
                inertia);

            btRigidBody *body = new btRigidBody(rbInfo);

            if (disableDeactivation)
                body->setActivationState(DISABLE_DEACTIVATION);

            m_DynamicsWorld.addRigidBody(body);

            m_Bodies.push_back(body);
            m_Shapes.push_back(compoundShape);

            return m_CurrentID++;
        }

        std::vector<btRigidBody *> *PhysicsManager::GetRigidbodies()
        {
            return &m_Bodies;
        }

        std::vector<btCollisionShape *> *PhysicsManager::GetShapes()
        {
            return &m_Shapes;
        }

        btRigidBody *PhysicsManager::GetRigidbodyById(size_t id)
        {
            if (id >= m_Bodies.size())
            {
#ifdef AZ_DEBUG
                std::cout << "Id out of bounds" << std::endl;
#endif
                return nullptr;
            }

            if (m_Bodies[id] == nullptr)
            {
#ifdef AZ_DEBUG
                std::cout << "Collider with ID: " << id << " is nullptr" << std::endl;
#endif
            }

            return m_Bodies[id];
        }

        void PhysicsManager::RemoveRigidBodyById(size_t id)
        {
            if (id >= m_Bodies.size())
            {
#ifdef AZ_DEBUG
                std::cout << "Id out of bounds" << std::endl;
#endif
                return;
            }
            auto body = GetRigidbodyById(id);
            if (body == nullptr)
            {
#ifdef AZ_DEBUG
                std::cout << "RigidBody already deleted" << std::endl;
#endif
                return;
            }

            m_DynamicsWorld.removeRigidBody(body);

            delete body->getMotionState();
            delete body;

            delete m_Shapes[id];

            m_Bodies[id] = nullptr;
            m_Shapes[id] = nullptr;
        }

        size_t PhysicsManager::AddRigidBody(btRigidBody *body, int group, int mask)
        {
            m_DynamicsWorld.addRigidBody(body, group, mask);
            m_Bodies.push_back(body);
            m_Shapes.push_back(body->getCollisionShape());

            return m_CurrentID++;
        }

        void PhysicsManager::Cleanup()
        {
            // Remove all bodies from world
            for (auto *body : m_Bodies)
            {
                if (!body)
                    continue;
                m_DynamicsWorld.removeRigidBody(body);

                // Cleanup body
                if (body && body->getMotionState())
                {
                    delete body->getMotionState();
                }
                delete body;
            }
            m_Bodies.clear();

            // Cleanup shapes
            for (auto *shape : m_Shapes)
            {
                delete shape;
            }
            m_Shapes.clear();

            for (auto *mesh : m_TriangleMeshes)
                delete mesh;
            m_TriangleMeshes.clear();
        }
    }
}
