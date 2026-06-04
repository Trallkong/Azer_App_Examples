//
// Created by Aier on 2026/6/1.
//

#pragma once
#include "Command.h"
#include "base/GameObject.h"
#include "renderer/Texture.h"

namespace azer
{
    class TextureCommand : public Command
    {
    public:
        TextureCommand(GameObject* target,
                       const Ref<Texture>& oldTex, const Ref<Texture>& newTex,
                       const std::string& oldPath = "", const std::string& newPath = "")
            : m_Target(target)
            , m_OldTexture(oldTex), m_NewTexture(newTex)
            , m_OldPath(oldPath), m_NewPath(newPath)
        {
        }

        void Execute() override
        {
            m_Target->SetTexture(m_NewTexture);
            m_Target->SetTexturePath(m_NewPath);
        }

        void Undo() override
        {
            m_Target->SetTexture(m_OldTexture);
            m_Target->SetTexturePath(m_OldPath);
        }

        std::string GetDescription() const override
        {
            return "Change Texture: " + m_Target->GetName();
        }

    private:
        GameObject* m_Target;
        Ref<Texture> m_OldTexture;
        Ref<Texture> m_NewTexture;
        std::string m_OldPath;
        std::string m_NewPath;
    };
}
