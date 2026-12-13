#pragma once
#include <mdController.h>

namespace Crd
{
    namespace MdLogic
    {
        class Button : public MdController
        {
        public:
            // Setter
            void SetOnDuration(float duration);

            // Getters
            glm::mat4 *GetModelMatrix();

            // Logic
            void OnPressed() override;
            void Update() override;

        protected:
            glm::mat4 m_OverrideModel = glm::mat4(1.0f);

            float m_ON_Duration = 2.0f;
            float m_CurrentTime = 0.0f;
        };
    }
}
