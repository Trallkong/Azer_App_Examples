@echo off
echo ========================================
echo Azer App Examples - Release Packer
echo ========================================
echo.

REM 检查是否在正确的目录
if not exist "CMakeLists.txt" (
    echo Error: Please run this script from the Azer_App_Examples directory
    pause
    exit /b 1
)

REM 设置Azer Engine路径
set AZER_ENGINE_PATH=%~dp0..\Azer-Core
if not exist "%AZER_ENGINE_PATH%\Azer\src" (
    echo Error: Azer Engine not found at %AZER_ENGINE_PATH%
    echo Please ensure Azer-Core is in the parent directory
    pause
    exit /b 1
)

echo Azer Engine found at: %AZER_ENGINE_PATH%

REM 清理旧的release文件
echo.
echo Cleaning old release files...
if exist "release\*.exe" del /q "release\*.exe"
if exist "release\*.dll" del /q "release\*.dll"

REM 构建Release版本
echo.
echo Building Release version...
cmake -B build -DCMAKE_BUILD_TYPE=Release -DAZER_ENGINE_PATH="%AZER_ENGINE_PATH%"
if errorlevel 1 (
    echo Error: CMake configuration failed
    pause
    exit /b 1
)

cmake --build build --config Release
if errorlevel 1 (
    echo Error: Build failed
    pause
    exit /b 1
)

REM 复制可执行文件
echo.
echo Copying executables...
if exist "build\bin\Release\azer_editor.exe" (
    copy "build\bin\Release\azer_editor.exe" "release\"
    echo   - azer_editor.exe
) else if exist "build\bin\azer_editor.exe" (
    copy "build\bin\azer_editor.exe" "release\"
    echo   - azer_editor.exe
)

if exist "build\bin\Release\ecs_example.exe" (
    copy "build\bin\Release\ecs_example.exe" "release\"
    echo   - ecs_example.exe
) else if exist "build\bin\ecs_example.exe" (
    copy "build\bin\ecs_example.exe" "release\"
    echo   - ecs_example.exe
)

REM 复制DLL文件
echo.
echo Copying DLL files...
if exist "build\bin\Release\SDL3.dll" (
    copy "build\bin\Release\SDL3.dll" "release\"
    echo   - SDL3.dll
) else if exist "build\bin\SDL3.dll" (
    copy "build\bin\SDL3.dll" "release\"
    echo   - SDL3.dll
)

REM 创建ZIP压缩包
echo.
echo Creating ZIP archive...
set VERSION=1.0.0
set ZIP_NAME=Azer_App_Examples_v%VERSION%.zip

if exist "%ZIP_NAME%" del "%ZIP_NAME%"

powershell -Command "Compress-Archive -Path 'release\*' -DestinationPath '%ZIP_NAME%' -Force"
if errorlevel 1 (
    echo Error: Failed to create ZIP archive
    pause
    exit /b 1
)

echo.
echo ========================================
echo Release packaging complete!
echo ========================================
echo.
echo Release files:
dir /b "release\"
echo.
echo ZIP archive: %ZIP_NAME%
echo.
pause