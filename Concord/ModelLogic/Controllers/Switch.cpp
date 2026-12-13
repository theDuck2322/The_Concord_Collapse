#include <Switch.h>

namespace Crd
{
    namespace MdLogic
    {
        void Switch::Update()
        {
            if (!m_Object)
                return;

            if (m_RigidBody && m_Mesh)
                m_Object->Update();
        }
        void Switch::OnPressed()
        {
            m_IsActive = !m_IsActive;
            if (m_Object)
            {
                m_Object->Toggle();
            }
        }
    }
}
