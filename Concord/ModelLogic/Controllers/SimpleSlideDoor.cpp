#include <SimpleSlideDoor.h>
#include <Utils/Helpers.h>

namespace Crd
{
    namespace MdLogic
    {
        glm::mat4 *SimpleSlideDoor::GetModelMatrix()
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
        void SimpleSlideDoor::Update()
        {
            int i;
        }
    }
}
