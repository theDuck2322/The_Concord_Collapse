#include <Button.h>
#include <Utils/Helpers.h>

namespace Crd
{
    namespace MdLogic
    {

        void Button::OnPressed()
        {
            m_IsActive = !m_IsActive;
            if (m_Object)
            {
                m_Object->Toggle();
            }
        }

        void Button::SetOnDuration(float duration)
        {
            m_ON_Duration = duration;
        }

        void Button::Update()
        {
            if (!m_Object)
                return;

            if (m_IsActive && m_CurrentTime < m_ON_Duration)
            {
                m_CurrentTime += Az::Timer::fDeltaTime;
                m_Object->Activate();
            }
            else
            {
                m_Object->Deactivate();
                m_CurrentTime = 0;
            }

            m_Object->Update();
        }

        glm::mat4 *Button::GetModelMatrix()
        {
            if (!m_RigidBody)
                return nullptr;
            btTransform trans;
            m_RigidBody->getMotionState()->getWorldTransform(trans);
            glm::vec3 position = Az::ConvertBTVec3(trans.getOrigin());
            glm::quat physicsRot = Az::ConvertBTQuat(trans.getRotation());

            m_OverrideModel = glm::translate(glm::mat4(1.0f), position) *
                              glm::mat4_cast(physicsRot);
            return &m_OverrideModel;
        }
    }
}
