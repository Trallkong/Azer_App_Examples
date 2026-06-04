//
// Created by opencode on 2026/6/4.
//

#include "base/EntryPoint.h"
#include <Azer.h>

using namespace azer;

class ECSExampleLayer : public Layer
{
public:
    ECSExampleLayer() : Layer("ECSExampleLayer") {}
    ~ECSExampleLayer() override = default;

    void OnAttach(EngineContext& ctx) override
    {
        m_Renderer = &ctx.renderer;
        
        // 创建一些实体
        auto entity1 = m_Scene.CreateEntity("Player");
        auto& transform1 = m_Scene.GetWorld().GetComponent<TransformComponent>(entity1);
        transform1.Transform.Position = glm::vec3(100.0f, 100.0f, 0.0f);
        
        auto& render1 = m_Scene.GetWorld().GetComponent<RenderComponent>(entity1);
        render1.Size = glm::vec3(50.0f, 50.0f, 0.0f);
        render1.Color = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
        
        auto entity2 = m_Scene.CreateEntity("Enemy");
        auto& transform2 = m_Scene.GetWorld().GetComponent<TransformComponent>(entity2);
        transform2.Transform.Position = glm::vec3(300.0f, 200.0f, 0.0f);
        
        auto& render2 = m_Scene.GetWorld().GetComponent<RenderComponent>(entity2);
        render2.Size = glm::vec3(40.0f, 40.0f, 0.0f);
        render2.Color = glm::vec4(0.0f, 1.0f, 0.0f, 1.0f);
        
        // 给敌人添加物理组件
        auto& physics2 = m_Scene.GetWorld().AddComponent<PhysicsComponent>(entity2);
        physics2.Velocity = glm::vec3(50.0f, 0.0f, 0.0f);
    }

    void OnUpdate(float delta) override
    {
        // 简单的边界检查
        auto view = m_Scene.GetWorld().GetAllEntitiesWith<TransformComponent, PhysicsComponent>();
        
        for (auto entity : view)
        {
            auto& transform = view.get<TransformComponent>(entity);
            auto& physics = view.get<PhysicsComponent>(entity);
            
            // 如果超出边界，反转速度
            if (transform.Transform.Position.x > 600.0f || transform.Transform.Position.x < 0.0f)
            {
                physics.Velocity.x = -physics.Velocity.x;
            }
            
            if (transform.Transform.Position.y > 400.0f || transform.Transform.Position.y < 0.0f)
            {
                physics.Velocity.y = -physics.Velocity.y;
            }
        }
    }

    void OnDraw() override
    {
        // 渲染所有实体
        auto view = m_Scene.GetWorld().GetAllEntitiesWith<TransformComponent, RenderComponent>();
        
        for (auto entity : view)
        {
            auto& transform = view.get<TransformComponent>(entity);
            auto& render = view.get<RenderComponent>(entity);
            
            if (!render.Visible) continue;
            
            float x = transform.Transform.Position.x;
            float y = transform.Transform.Position.y;
            float w = render.Size.x;
            float h = render.Size.y;
            
            m_Renderer->DrawColorQuad(x, y, w, h, render.Color, render.Color.a);
        }
    }

    void OnImGuiRender() override
    {
        ImGui::Begin("ECS Example");
        ImGui::Text("Entity Count: %zu", m_Scene.GetEntityCount());
        
        if (ImGui::Button("Add Entity"))
        {
            auto entity = m_Scene.CreateEntity("New Entity");
            auto& transform = m_Scene.GetWorld().GetComponent<TransformComponent>(entity);
            transform.Transform.Position = glm::vec3(200.0f, 200.0f, 0.0f);
            
            auto& render = m_Scene.GetWorld().GetComponent<RenderComponent>(entity);
            render.Size = glm::vec3(30.0f, 30.0f, 0.0f);
            render.Color = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);
        }
        
        ImGui::End();
    }

private:
    Renderer* m_Renderer = nullptr;
    ECSScene m_Scene;
};

class ECSExampleApplication : public Application
{
public:
    ECSExampleApplication()
        : Application("E:/Projects/GameDev/azer_dev", AppMode::Simple2D, "ECS Example")
    {
        SetCoreMenuVisibility(false);
        PushLayer(new ECSExampleLayer());
    }
};

Application* azer::CreateApplication()
{
    return new ECSExampleApplication();
}