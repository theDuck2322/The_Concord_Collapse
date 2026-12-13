#pragma once
#include <mdController.h>

namespace Crd
{
    namespace MdLogic
    {
        class SimpleDoor : public MdController
        {
        public:
            glm::mat4 *GetModelMatrix();
            void Update() override;

        private:
            void m_Animate(float angle);

            glm::vec3 m_ExtractScale(const glm::mat4 &matrix) const;
            glm::mat4 m_RemoveScale(const glm::mat4 &matrix, const glm::vec3 &scale) const;

            glm::mat4 m_ComputeTransform(float angle) const;

            void m_ApplyTransformToPhysics(const glm::mat4 &transform);

            glm::mat4 m_OriginalModel{1.0f};

            float m_OpenAmount = 0.0f;
            bool m_IsOpen = false;

            glm::mat4 m_OverrideModel = glm::mat4(1.0f);
        };
    }
}