#pragma once
#include <Button.h>

namespace Crd
{
    namespace MdLogic
    {
        class Switch : public Button
        {
        public:
            void Update() override;
            void OnPressed() override;
        };
    }
}
