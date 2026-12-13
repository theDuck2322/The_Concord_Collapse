#pragma once
#include <mdController.h>

namespace Crd
{
    namespace MdLogic
    {
        class SimpleSlideDoor : public MdController
        {
        public:
            // Getters
            glm::mat4 *GetModelMatrix();

            // Logic
            void Update() override;

        private:
            glm::mat4 m_OverrideModel = glm::mat4(1.0f);
        };

    }
}
