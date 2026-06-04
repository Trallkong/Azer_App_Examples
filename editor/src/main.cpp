//
// Created by Trallkong on 2026/5/31.
//

#include "EntryPoint.h"

#include <Azer.h>

#include "editor_layer.h"

using namespace azer;

class MyApplication : public Application
{
public:
    MyApplication()
        : Application(
            "E:/Projects/GameDev/azer_dev/azer_editor" ,
            AppMode::Simple2D,
            "Azer Editor")
    {
        SetCoreMenuVisibility(false);

        GetWindow().SetWindowIcon(FileSystem::ResolvePath("./assets/textures/window_icon.png"));

        PushLayer(new EditorLayer());
    }

    ~MyApplication()
    {

    }
};

Application* azer::CreateApplication()
{
    return new MyApplication();
}
