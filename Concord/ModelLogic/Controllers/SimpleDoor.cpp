#include <SimpleDoor.h>
#include <Utils/Helpers.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace Crd
{
    namespace MdLogic
    {

        glm::mat4 *SimpleDoor::GetModelMatrix()
        {
            if (!m_RigidBody)
                return nullptr;

            btTransform trans;
            m_RigidBody->getMotionState()->getWorldTransform(trans);

            glm::vec3 position = Az::ConvertBTVec3(trans.getOrigin());
            glm::quat rot = Az::ConvertBTQuat(trans.getRotation());

            m_OverrideModel = glm::translate(glm::mat4(1.0f), position) *
                              glm::mat4_cast(rot);

            return &m_OverrideModel;
        }

        void SimpleDoor::Update()
        {
            if (!m_Mesh)
                return;

            // initialize once
            if (m_OriginalModel == glm::mat4(1.0f))
            {
                m_OriginalModel = m_Mesh->GetLocalMatrix();
            }

            const float speed = 1.5f;
            const float maxAngle = glm::radians(90.0f);

            // controller drives state
            m_IsOpen = m_IsActive;

            float old = m_OpenAmount;

            m_OpenAmount = m_IsOpen
                               ? glm::min(m_OpenAmount + speed * Az::Timer::fDeltaTime, 1.0f)
                               : glm::max(m_OpenAmount - speed * Az::Timer::fDeltaTime, 0.0f);

            if (!glm::epsilonEqual(old, m_OpenAmount, 0.0001f))
                m_Animate(m_OpenAmount * maxAngle);
        }

        glm::vec3 SimpleDoor::m_ExtractScale(const glm::mat4 &matrix) const
        {
            return glm::vec3(glm::length(matrix[0]), glm::length(matrix[1]), glm::length(matrix[2]));
        }

        glm::mat4 SimpleDoor::m_RemoveScale(const glm::mat4 &matrix, const glm::vec3 &scale) const
        {
            glm::mat4 result = matrix;
            result[0] /= scale.x;
            result[1] /= scale.y;
            result[2] /= scale.z;
            return result;
        }

        glm::mat4 SimpleDoor::m_ComputeTransform(float angle) const
        {
            // Default hinge on left Y-axis
            glm::vec3 min = m_Mesh->GetLocalAABBMin();
            glm::vec3 max = m_Mesh->GetLocalAABBMax();
            bool hingeOnLeft = true;

            glm::vec3 hingeLocal(
                (min.x + max.x) * 0.5f,
                min.y,
                hingeOnLeft ? (min.z - 0.5f) : (max.z + 0.5f));

            float signedAngle = hingeOnLeft ? -angle : angle;
            glm::vec3 up(0, 1, 0);

            return glm::translate(glm::mat4(1.0f), hingeLocal) *
                   glm::rotate(glm::mat4(1.0f), signedAngle, up) *
                   glm::translate(glm::mat4(1.0f), -hingeLocal);
        }

        void SimpleDoor::m_ApplyTransformToPhysics(const glm::mat4 &transform)
        {
            if (!m_RigidBody)
                return;

            glm::vec3 scale = m_ExtractScale(m_OriginalModel);
            btBoxShape *box = static_cast<btBoxShape *>(m_RigidBody->getCollisionShape());
            box->setLocalScaling(btVector3(scale.x, scale.y, scale.z));

            btTransform t;
            t.setFromOpenGLMatrix(glm::value_ptr(transform));
            m_RigidBody->getMotionState()->setWorldTransform(t);
            m_RigidBody->setWorldTransform(t);
        }

        void SimpleDoor::m_Animate(float angle)
        {
            glm::vec3 scale = m_ExtractScale(m_OriginalModel);
            glm::mat4 modelNoScale = m_RemoveScale(m_OriginalModel, scale);
            glm::mat4 relative = m_ComputeTransform(angle);
            glm::mat4 finalTransform = modelNoScale * relative * glm::scale(glm::mat4(1.0f), scale);

            m_Mesh->SetLocalMatrix(finalTransform);

            m_ApplyTransformToPhysics(modelNoScale * relative);
        }

    }
}