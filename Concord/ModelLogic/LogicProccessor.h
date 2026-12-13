#pragma once

#include <PhysicsManager/PhysicsManager.h>

#include <MetadataChecker.h>
#include <PickableProp.h>
#include <mdTarget.h>
#include <mdController.h>

#include <Utils/Timer.h>

#include <vector>
#include <utility>
#include <unordered_map>
#include <memory>

namespace Crd
{
    namespace MdLogic
    {
        class LogicProcessor
        {
        public:
            void SetData(std::vector<std::pair<Az::Mesh *, Crd::MdIsp::ParsedInput>> *data);
            void SetPickable(std::vector<std::pair<Az::Mesh *, Crd::MdIsp::ParsedInput>> *pickable);
            bool Init(Az::physx::PhysicsManager *managerPtr);

            // Access controllers / target
            std::vector<MdController *> GetControllers(uint32_t id);
            std::vector<MdTarget *> GetTargets(uint32_t id);
            const std::unordered_map<uint32_t, std::vector<std::unique_ptr<MdController>>> &GetControllersMap() const
            {
                return m_Controllers;
            }
            const std::unordered_map<uint32_t, std::vector<std::unique_ptr<MdTarget>>> &GetTargetsMap() const
            {
                return m_Targets;
            }

            inline std::vector<std::unique_ptr<Crd::Object::Prop>> *GetProps() { return &m_Pickables; }

            void Update();

            void RaycastLogic(const btVector3 &from, const btVector3 &to, bool condition);
            Crd::Object::Prop *RaycastProp(const btVector3 &from, const btVector3 &to, bool condition);

        private:
            void m_CreateLogicObjects();
            void m_Binding();

            void m_CreatePickables();

        private:
            Az::physx::PhysicsManager *m_ManagerPtr;
            std::vector<std::pair<Az::Mesh *, Crd::MdIsp::ParsedInput>> *m_Data = nullptr;
            std::vector<std::pair<Az::Mesh *, Crd::MdIsp::ParsedInput>> *m_PickableObjects = nullptr;
            bool m_IsDataSet = false;
            bool m_IsPickableSet = false;

            // Multiple controllers & controlleds per id
            std::unordered_map<uint32_t, std::vector<std::unique_ptr<MdController>>> m_Controllers;
            std::unordered_map<uint32_t, std::vector<std::unique_ptr<MdTarget>>> m_Targets;
            std::vector<std::unique_ptr<Crd::Object::Prop>> m_Pickables;
        };
    }
}
