# Azer App Examples

[English](README.md) | [中文](README_CH.md)

示例应用程序集合，展示 [Azer Engine](https://github.com/Trallkong/Azer-Core) 的功能和用法。

## 目录结构

```
Azer_App_Examples/
├── editor/                 # 场景编辑器
│   ├── src/               # 源代码
│   ├── assets/            # 资源文件
│   └── CMakeLists.txt     # 构建配置
├── ecs_example/           # ECS 示例应用
│   ├── src/               # 源代码
│   └── CMakeLists.txt     # 构建配置
├── release/               # 预编译可执行文件
│   ├── azer_editor.exe    # 编辑器可执行文件
│   ├── ecs_example.exe    # ECS 示例可执行文件
│   └── *.dll              # 依赖库
└── README.md
```

## 示例应用

### 1. 场景编辑器 (editor)

一个功能完整的 2D 场景编辑器，展示 Azer Engine 的以下特性：

- **Layer 系统** — 多层架构（场景面板、层级面板、检查器面板）
- **ImGui 集成** — 完整的编辑器 UI
- **命令系统** — 撤销/重做功能
- **场景序列化** — JSON 格式的场景保存/加载
- **相机控制** — 2D 相机平移和缩放
- **Gizmo** — 移动 Gizmo 工具

**运行方式**：
```bash
cd release
./azer_editor.exe
```

### 2. ECS 示例 (ecs_example)

展示实体组件系统（ECS）的基本用法：

- **实体创建** — 动态创建和销毁实体
- **组件系统** — Transform、Render、Physics 组件
- **系统更新** — 物理系统、渲染系统
- **ImGui 面板** — 实时显示实体数量

**运行方式**：
```bash
cd release
./ecs_example.exe
```

## 构建说明

### 前置要求

- CMake 3.24+
- C++23 编译器（GCC 13+、Clang 16+、MSVC 2022+）
- Git（用于克隆 Azer Engine）

### 构建步骤

1. 克隆 Azer Engine：
```bash
git clone --recurse-submodules https://github.com/Trallkong/Azer-Core.git
cd Azer-Core
cd Azer && git submodule update --init --recursive && cd ..
```

2. 克隆本仓库到 Azer Engine 同级目录：
```bash
cd ..
git clone https://github.com/Trallkong/Azer_App_Examples.git
```

3. 构建示例应用：
```bash
cd Azer_App_Examples
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

4. 可执行文件将生成在 `build/bin/` 目录下。

## 打包 Release

### 自动打包

运行打包脚本：
```bash
./pack_release.bat
```

### 手动打包

1. 构建 Release 版本：
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

2. 复制文件到 release 目录：
```bash
copy build\bin\azer_editor.exe release\
copy build\bin\ecs_example.exe release\
copy build\bin\SDL3.dll release\
```

3. 创建 ZIP 压缩包：
```bash
powershell Compress-Archive -Path release\* -DestinationPath Azer_App_Examples_v1.0.0.zip
```

## 依赖

所有依赖由 Azer Engine 提供：

| 库 | 用途 |
|---|------|
| SDL3 | 窗口、输入、渲染 |
| GLM | 数学库 |
| spdlog | 日志 |
| Dear ImGui | UI |
| entt | ECS |
| nlohmann_json | JSON 序列化 |

## 许可证

MIT License — 详见 [LICENSE](LICENSE)。