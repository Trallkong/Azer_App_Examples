//
// Created by Aier on 2026/6/1.
//

#include "asset_browser_panel.h"
#include "imgui.h"
#include <algorithm>

void AssetBrowserPanel::Init(Renderer& renderer, const std::string& rootPath)
{
    m_Renderer = &renderer;
    m_RootPath = std::filesystem::absolute(rootPath).string();
    m_CurrentPath = m_RootPath;
    m_Entries = FileSystem::ListDirectory(m_CurrentPath);
}

void AssetBrowserPanel::OnImGuiRender()
{
    ImGui::Begin("Asset Browser");

    DrawBreadcrumbs();
    ImGui::Separator();

    // 分两列：左侧目录树（可选），右侧文件网格
    float panelWidth = ImGui::GetContentRegionAvail().x;
    float previewWidth = 200.0f;
    float gridWidth = panelWidth - previewWidth - ImGui::GetStyle().ItemSpacing.x;

    // 文件网格区域
    ImGui::BeginChild("FileGrid", ImVec2(gridWidth, 0), false);
    DrawFileGrid();
    ImGui::EndChild();

    ImGui::SameLine();

    // 预览区域
    ImGui::BeginChild("Preview", ImVec2(previewWidth, 0), true);
    DrawPreview();
    ImGui::EndChild();

    ImGui::End();
}

void AssetBrowserPanel::NavigateTo(const std::string& path)
{
    if (!FileSystem::IsDirectory(path)) return;
    m_CurrentPath = std::filesystem::absolute(path).string();
    m_Entries = FileSystem::ListDirectory(m_CurrentPath);
    m_SelectedIndex = -1;
    m_PreviewTexture = nullptr;
    m_PreviewName.clear();
}

void AssetBrowserPanel::DrawBreadcrumbs()
{
    // 把当前路径拆成层级，每段可点击
    std::filesystem::path current(m_CurrentPath);
    std::filesystem::path root(m_RootPath);

    // 从 root 到 current 的相对路径
    std::filesystem::path relative;
    std::error_code ec;
    relative = std::filesystem::relative(current, root, ec);
    if (ec)
    {
        ImGui::TextUnformatted(m_CurrentPath.c_str());
        return;
    }

    // root 按钮
    if (ImGui::Button("assets"))
        NavigateTo(m_RootPath);

    // 逐级显示
    std::filesystem::path accumulated = m_RootPath;
    for (const auto& part : relative)
    {
        if (part == "." || part == "/") continue;
        accumulated /= part;
        ImGui::SameLine();
        ImGui::TextUnformatted(">");
        ImGui::SameLine();
        std::string label = part.string();
        if (ImGui::Button(label.c_str()))
            NavigateTo(accumulated.string());
    }
}

void AssetBrowserPanel::DrawFileGrid()
{
    // 返回上级目录
    if (m_CurrentPath != m_RootPath)
    {
        if (ImGui::Selectable("..", false, ImGuiSelectableFlags_AllowDoubleClick,
            ImVec2(0, 20)))
        {
            NavigateTo(FileSystem::GetDirectory(m_CurrentPath));
        }
    }

    // 渲染文件列表
    for (int i = 0; i < static_cast<int>(m_Entries.size()); ++i)
    {
        const auto& entry = m_Entries[i];
        bool isSelected = (m_SelectedIndex == i);

        std::string label = std::string(GetFileIcon(entry)) + " " + entry.Name;

        if (entry.IsDirectory)
        {
            // 目录：双击进入
            if (ImGui::Selectable(label.c_str(), isSelected,
                ImGuiSelectableFlags_AllowDoubleClick, ImVec2(0, 20)))
            {
                m_SelectedIndex = i;
                if (ImGui::IsMouseDoubleClicked(0))
                    NavigateTo(entry.FullPath);
            }
        }
        else
        {
            // 文件：点击选中/预览
            if (ImGui::Selectable(label.c_str(), isSelected,
                ImGuiSelectableFlags_AllowDoubleClick, ImVec2(0, 20)))
            {
                m_SelectedIndex = i;

                // 纹理文件：加载预览
                if (IsTextureFile(FileSystem::GetExtension(entry.Name)))
                {
                    auto tex = Texture::Create(*m_Renderer, entry.FullPath);
                    if (tex)
                    {
                        m_PreviewTexture = tex;
                        m_PreviewName = entry.Name;
                    }
                }
            }
        }
    }
}

void AssetBrowserPanel::DrawPreview()
{
    if (m_SelectedIndex < 0 || m_SelectedIndex >= static_cast<int>(m_Entries.size()))
    {
        ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "No file selected");
        return;
    }

    const auto& entry = m_Entries[m_SelectedIndex];

    ImGui::TextWrapped("%s", entry.Name.c_str());
    ImGui::Separator();

    if (entry.IsDirectory)
    {
        ImGui::Text("Type: Directory");
        return;
    }

    // 文件信息
    ImGui::Text("Size: %llu bytes", static_cast<unsigned long long>(entry.Size));
    ImGui::Text("Type: %s", FileSystem::GetExtension(entry.Name).c_str());

    // 纹理预览
    if (m_PreviewTexture && m_PreviewName == entry.Name)
    {
        ImGui::Separator();
        ImGui::Text("Preview:");
        ImGui::Text("%dx%d", m_PreviewTexture->GetWidth(), m_PreviewTexture->GetHeight());

        // 缩放预览到面板宽度
        float availWidth = ImGui::GetContentRegionAvail().x;
        float aspect = static_cast<float>(m_PreviewTexture->GetHeight()) /
                       static_cast<float>(m_PreviewTexture->GetWidth());
        float previewH = availWidth * aspect;
        if (previewH > 200.0f)
        {
            previewH = 200.0f;
            availWidth = previewH / aspect;
        }
        ImGui::Image(m_PreviewTexture->GetHandle(), ImVec2(availWidth, previewH));

        // 应用到选中对象按钮
        ImGui::Separator();
        if (ImGui::Button("Apply to Selected"))
        {
            m_SelectedTexture = m_PreviewTexture;
            m_SelectedFilePath = entry.FullPath;
            m_NewSelection = true;
        }
    }
}

bool AssetBrowserPanel::IsTextureFile(const std::string& ext)
{
    std::string lower = ext;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower == ".png" || lower == ".jpg" || lower == ".jpeg"
        || lower == ".bmp" || lower == ".tga" || lower == ".hdr";
}

bool AssetBrowserPanel::IsModelFile(const std::string& ext)
{
    std::string lower = ext;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower == ".gltf" || lower == ".glb" || lower == ".obj" || lower == ".fbx";
}

const char* AssetBrowserPanel::GetFileIcon(const FileEntry& entry)
{
    if (entry.IsDirectory) return "[D]";

    std::string ext = FileSystem::GetExtension(entry.Name);
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

    if (IsTextureFile(ext)) return "[T]";
    if (IsModelFile(ext))   return "[M]";
    if (ext == ".json" || ext == ".xml" || ext == ".yaml") return "[F]";
    if (ext == ".mp3" || ext == ".wav" || ext == ".ogg")   return "[A]";
    if (ext == ".ttf" || ext == ".otf")                    return "[F]";

    return "[F]";
}
