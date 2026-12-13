#pragma once
#include <Model.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <Utils/Timer.h>
#include <ModelInspector/MetadataChecker.h>
#include <Bullet/btBulletDynamicsCommon.h>
#include <iostream>

namespace Crd
{
    namespace MdLogic
    {
        // ------------------ Base Controlled Class -----------------------------
        class MdTarget
        {
        public:
            virtual void SetParsedInput(Crd::MdIsp::ParsedInput *input) { m_Input = input; }
            virtual void Activate() = 0;
            virtual void Deactivate() = 0;
            virtual void Toggle() = 0;
            virtual void Update(bool firstCheck = false) = 0;

            inline void SetRigidBody(btRigidBody *body) { m_RigidBody = body; }
            virtual void SetMesh(Az::Mesh *mesh)
            {
                m_Mesh = mesh;
                if (!m_Mesh)
                    return;

                auto localMatrix = m_Mesh->GetLocalMatrix();
                localMatrix[3] = glm::vec4(0, 0, 0, 1);
                m_Mesh->SetLocalMatrix(localMatrix);
            }
            inline btRigidBody *GetRigidBody() const { return m_RigidBody; }
            inline Az::Mesh *GetMesh() { return m_Mesh; }
            virtual ~MdTarget() = default;

        protected:
            btRigidBody *m_RigidBody = nullptr;
            Az::Mesh *m_Mesh = nullptr;
            Crd::MdIsp::ParsedInput *m_Input = nullptr;
        };

    }
}
