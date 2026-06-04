# Creating a GitHub Release

## Manual Release Creation

1. Go to the repository: https://github.com/Trallkong/Azer_App_Examples

2. Click on "Releases" in the right sidebar

3. Click "Create a new release"

4. Fill in the release information:
   - **Tag version**: `v1.0.0`
   - **Release title**: `Azer App Examples v1.0.0`
   - **Description**: Copy the description below

5. Upload the ZIP file: `Azer_App_Examples_v1.0.0.zip`

6. Click "Publish release"

## Release Description

```markdown
# Azer App Examples v1.0.0

示例应用程序集合，展示 Azer Engine 的功能和用法。

## 示例应用

### 1. 场景编辑器 (azer_editor.exe)
一个功能完整的 2D 场景编辑器，展示 Azer Engine 的以下特性：
- Layer 系统 — 多层架构
- ImGui 集成 — 完整的编辑器 UI
- 命令系统 — 撤销/重做功能
- 场景序列化 — JSON 格式的场景保存/加载
- 相机控制 — 2D 相机平移和缩放
- Gizmo — 移动 Gizmo 工具

### 2. ECS 示例 (ecs_example.exe)
展示实体组件系统（ECS）的基本用法：
- 实体创建 — 动态创建和销毁实体
- 组件系统 — Transform、Render、Physics 组件
- 系统更新 — 物理系统、渲染系统
- ImGui 面板 — 实时显示实体数量

## 运行要求

- Windows 10/11
- 无需额外依赖（所有DLL已包含）

## 使用方法

1. 下载 `Azer_App_Examples_v1.0.0.zip`
2. 解压到任意目录
3. 运行 `azer_editor.exe` 或 `ecs_example.exe`

## 构建说明

如需从源代码构建，请参考 [README.md](README.md)。
```

## Automated Release (with GitHub CLI)

If you have GitHub CLI installed:

```bash
# Create release with ZIP file
gh release create v1.0.0 Azer_App_Examples_v1.0.0.zip \
    --title "Azer App Examples v1.0.0" \
    --notes-file RELEASE_NOTES.md
```

## Release Notes File

Create a `RELEASE_NOTES.md` file with the content above for automated releases.