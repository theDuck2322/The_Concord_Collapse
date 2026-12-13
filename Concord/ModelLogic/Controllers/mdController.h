#pragma once
#include <Model/Model.h>
#include <glm/glm.hpp>
#include <mdTarget.h>
#include <ModelInspector/MetadataChecker.h>

namespace Crd
{
    namespace MdLogic
    {
        // ----------------------------- MdController class -----------------------------
        class MdController
        {
        public:
            MdController() = default;
            virtual ~MdController() = default;

            // Setters
            virtual void SetParsedInput(Crd::MdIsp::ParsedInput *input) { m_Input = input; }
            virtual Crd::MdIsp::ParsedInput *GetParsedInput() { return m_Input; }
            virtual void SetRigidBody(btRigidBody *body) { m_RigidBody = body; }
            virtual void SetMesh(Az::Mesh *mesh)
            {
                m_Mesh = mesh;
                if (!m_Mesh)
                    return;
                auto localMatrix = m_Mesh->GetLocalMatrix();
                localMatrix[3] = glm::vec4(0, 0, 0, 1);
                m_Mesh->SetLocalMatrix(localMatrix);
            }

            // Getters
            inline MdTarget *GetTarget() { return m_Object; }
            inline btRigidBody *GetRigidBody() const { return m_RigidBody; }
            virtual glm::mat4 *GetModelMatrix() = 0;
            virtual Az::Mesh *GetMesh() { return m_Mesh; }

            // Logic
            virtual void OnPressed() { m_IsActive = !m_IsActive; }
            inline void AddTarget(MdTarget *obj)
            {
                if (obj)
                    m_Object = obj;
            }
            inline void RemoveObject() { m_Object = nullptr; }
            virtual void Update() = 0;

        protected:
            btRigidBody *m_RigidBody = nullptr;
            MdTarget *m_Object = nullptr;
            Az::Mesh *m_Mesh = nullptr;
            Crd::MdIsp::ParsedInput *m_Input = nullptr;
            bool m_IsActive = false;
        };
    }
}