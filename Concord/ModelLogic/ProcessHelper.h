#pragma once

#include <MetadataChecker.h>
#include <PickableProp.h>
#include <mdTarget.h>
#include <mdController.h>

namespace Crd
{
    namespace MdLogic
    {
        namespace Internal
        {
            void PrintInput(const Crd::MdIsp::ParsedInput &inp);
            std::unique_ptr<Crd::Object::Prop> CreatePickable(Az::Mesh *mesh, Az::physx::PhysicsManager *manager);

            template <typename T>
            std::unique_ptr<T> CreateController(Az::Mesh *mesh, Crd::MdIsp::ParsedInput &input, Az::physx::PhysicsManager *mgr)
            {
                auto ctrl = std::make_unique<T>();
                // Save GLB transform
                glm::mat4 glbTransform = mesh->GetLocalMatrix();
                glm::vec3 glbPos = glm::vec3(glbTransform[3]);
                glm::quat glbRot = glm::quat_cast(glbTransform);

                ctrl->SetMesh(mesh);
                size_t id = mgr->CreateConvexHullBody(mesh, 0);

                btRigidBody *body = mgr->GetRigidbodyById(id);

                if (!body)
                {
#ifdef AZ_DEBUG
                    std::cout << "Body was not created for type " << input.type << std::endl;
#endif
                }

                btTransform tr;
                tr.setIdentity();
                tr.setOrigin(Az::ConvertGLMVec3(glbPos));
                tr.setRotation(Az::ConvertGLMQuat(glbRot));

                body->setWorldTransform(tr);
                body->getMotionState()->setWorldTransform(tr);

                ctrl->SetRigidBody(body);
                ctrl->SetParsedInput(&input);

                PrintInput(input);
                return ctrl;
            }
            template <typename T>
            std::unique_ptr<T> CreateControlled(Az::Mesh *mesh, Crd::MdIsp::ParsedInput &input, Az::physx::PhysicsManager *mgr)
            {
                auto obj = std::make_unique<T>();
                obj->SetMesh(mesh);
                size_t id = mgr->CreateKinematicMeshCollider(mesh, obj.get());
                btRigidBody *body = mgr->GetRigidbodyById(id);
                if (!body)
                {
#ifdef AZ_DEBUG
                    std::cout << "Controlled Body was not created for type " << input.type << std::endl;
#endif
                }
                obj->SetRigidBody(body);
                obj->SetParsedInput(&input);

                PrintInput(input);
                return obj;
            }
        }
    }
}
