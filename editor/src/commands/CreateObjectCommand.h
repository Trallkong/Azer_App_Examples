//
// Created by Aier on 2026/6/1.
//

#pragma once
#include "Command.h"
#include "base/Scene.h"
#include "base/GameObject.h"
#include <string>

namespace azer
{
    class CreateObjectCommand : public Command
    {
    public:
        CreateObjectCommand(Scene* scene, const std::string& name)
            : m_Scene(scene), m_Name(name)
        {
        }

        void Execute() override
        {
            if (m_Object)
            {
                // Redo: 把之前存的对象塞回去
                m_Scene->AddObject(std::move(m_Object));
            }
            else
            {
                // 首次执行：创建新对象
                auto& obj = m_Scene->CreateObject(m_Name);
                m_CreatedID = obj.GetID();
            }
        }

        void Undo() override
        {
            // 把对象从场景中取出来（不销毁）
            m_Object = m_Scene->TakeObject(m_CreatedID);
        }

        std::string GetDescription() const override
        {
            return "Create Object: " + m_Name;
        }

        GameObjectID GetCreatedID() const { return m_CreatedID; }

    private:
        Scene* m_Scene;
        std::string m_Name;
        GameObjectID m_CreatedID = 0;
        Scope<GameObject> m_Object;  // Undo 时暂存
    };
}
