#pragma once
#include <mdTarget.h>

namespace Crd
{
    namespace MdLogic
    {
        class Door : public MdTarget
        {
        public:
            void SetMesh(Az::Mesh *mesh) override;

            void Activate() override { m_IsOpen = true; }
            void Deactivate() override { m_IsOpen = false; }
            void Toggle() override { m_IsOpen = !m_IsOpen; }

            void Update(bool firstCheck = false) override;

        protected:
            glm::mat4 m_OriginalModel{1.0f};
            float m_OpenAmount = 0.0f; // 0 = closed, 1 = open
            bool m_IsOpen = false;

            // ------------------ Helper Functions -------------------
            glm::vec3 m_ExtractScale(const glm::mat4 &matrix) const;

            glm::mat4 m_RemoveScale(const glm::mat4 &matrix, const glm::vec3 &scale) const;

            virtual glm::mat4 m_ComputeTransform(float angle) const;

            void m_ApplyTransformToPhysics(const glm::mat4 &transform);

            void m_Animate(float angle);
        };
    }
}