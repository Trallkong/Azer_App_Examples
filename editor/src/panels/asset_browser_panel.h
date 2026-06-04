//
// Created by Aier on 2026/6/1.
//

#pragma once

#include <Azer.h>
#include <string>
#include <vector>

using namespace azer;

class AssetBrowserPanel
{
public:
    AssetBrowserPanel() = default;
    ~AssetBrowserPanel() = default;

    void Init(Renderer& renderer, const std::string& rootPath);
    void OnImGuiRender();

    // 选中的纹理（Inspector 可以读取）
    Ref<Texture> GetSelectedTexture() const { return m_SelectedTexture; }
    const std::string& GetSelectedFilePath() const { return m_SelectedFilePath; }
    bool HasNewSelection() const { return m_NewSelection; }
    void ConsumeSelection() { m_NewSelection = false; }

private:
    void NavigateTo(const std::string& path);
    void DrawBreadcrumbs();
    void DrawFileGrid();
    void DrawPreview();

    // 判断文件类型
    static bool IsTextureFile(const std::string& ext);
    static bool IsModelFile(const std::string& ext);

    // 文件图标 emoji
    static const char* GetFileIcon(const FileEntry& entry);

    Renderer* m_Renderer = nullptr;
    std::string m_CurrentPath;      // 当前浏览的绝对路径
    std::string m_RootPath;         // assets/ 根路径
    std::vector<FileEntry> m_Entries;

    // 选中
    int m_SelectedIndex = -1;
    Ref<Texture> m_SelectedTexture;
    std::string m_SelectedFilePath;  // 选中纹理的绝对路径
    bool m_NewSelection = false;

    // 预览
    Ref<Texture> m_PreviewTexture;
    std::string m_PreviewName;
};
