@echo off
chcp 65001 >nul
setlocal EnableDelayedExpansion

echo === CLI Roguelike 游戏 ===
echo.

:: 设置路径
set "MINGW_PATH=C:\mingw64"
set "CMAKE_PATH=C:\cmake"
set "DOWNLOAD_DIR=%TEMP%\roguelike_deps"

:: 检查并安装依赖
call :check_and_install_deps
if errorlevel 1 (
    echo 依赖安装失败，请手动安装
    pause
    exit /b 1
)

:: 编译项目
call :build_project
if errorlevel 1 (
    echo 编译失败
    pause
    exit /b 1
)

:: 运行游戏
call :run_game
pause
exit /b 0

:: ========== 函数定义 ==========

:check_and_install_deps
echo 检查依赖环境...

:: 检查 g++
where g++ >nul 2>&1
if %errorlevel% neq 0 (
    echo [!] 未找到 g++，正在安装 MinGW-w64...
    call :install_mingw
    if errorlevel 1 exit /b 1
)

:: 检查 cmake
where cmake >nul 2>&1
if %errorlevel% neq 0 (
    echo [!] 未找到 cmake，正在安装...
    call :install_cmake
    if errorlevel 1 exit /b 1
)

:: 检查 make
where mingw32-make >nul 2>&1
if %errorlevel% neq 0 (
    where make >nul 2>&1
    if %errorlevel% neq 0 (
        echo [!] 未找到 make，请确保 MinGW 已正确安装
    )
)

echo [√] 依赖检查完成
echo.
exit /b 0

:install_mingw
echo 正在下载 MinGW-w64...
mkdir "%DOWNLOAD_DIR%" 2>nul

:: 使用 PowerShell 下载
powershell -Command "& {[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -Uri 'https://github.com/niXman/mingw-builds-binaries/releases/download/13.2.0-rt_v11-rev1/x86_64-13.2.0-release-posix-seh-ucrt-rt_v11-rev1.7z' -OutFile '%DOWNLOAD_DIR%\mingw.7z'}"

if not exist "%DOWNLOAD_DIR%\mingw.7z" (
    echo 下载失败，请手动安装 MinGW-w64
    echo 下载地址: https://github.com/niXman/mingw-builds-binaries/releases
    exit /b 1
)

:: 检查是否有 7z
where 7z >nul 2>&1
if %errorlevel% neq 0 (
    echo 正在下载 7-Zip...
    powershell -Command "& {[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -Uri 'https://www.7-zip.org/a/7zr.exe' -OutFile '%DOWNLOAD_DIR%\7zr.exe'}"
    "%DOWNLOAD_DIR%\7zr.exe" x "%DOWNLOAD_DIR%\mingw.7z" -o"C:\" -y
) else (
    7z x "%DOWNLOAD_DIR%\mingw.7z" -o"C:\" -y
)

:: 添加到 PATH
setx PATH "%PATH%;%MINGW_PATH%\bin" /M 2>nul
set "PATH=%PATH%;%MINGW_PATH%\bin"

echo [√] MinGW-w64 安装完成
exit /b 0

:install_cmake
echo 正在下载 CMake...
mkdir "%DOWNLOAD_DIR%" 2>nul

powershell -Command "& {[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -Uri 'https://github.com/Kitware/CMake/releases/download/v3.28.1/cmake-3.28.1-windows-x86_64.zip' -OutFile '%DOWNLOAD_DIR%\cmake.zip'}"

if not exist "%DOWNLOAD_DIR%\cmake.zip" (
    echo 下载失败，请手动安装 CMake
    echo 下载地址: https://cmake.org/download/
    exit /b 1
)

:: 解压
powershell -Command "Expand-Archive -Path '%DOWNLOAD_DIR%\cmake.zip' -DestinationPath 'C:\' -Force"
rename "C:\cmake-3.28.1-windows-x86_64" "cmake" 2>nul

:: 添加到 PATH
setx PATH "%PATH%;%CMAKE_PATH%\bin" /M 2>nul
set "PATH=%PATH%;%CMAKE_PATH%\bin"

echo [√] CMake 安装完成
exit /b 0

:build_project
echo 正在编译项目...

if not exist "backend\build" mkdir "backend\build"
pushd backend\build

:: 尝试使用 MinGW Makefiles
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (
    echo 尝试使用默认生成器...
    cmake .. -DCMAKE_BUILD_TYPE=Release
)

:: 编译
mingw32-make -j%NUMBER_OF_PROCESSORS% 2>nul
if errorlevel 1 (
    make -j%NUMBER_OF_PROCESSORS% 2>nul
    if errorlevel 1 (
        cmake --build . --config Release
    )
)

popd

if not exist "backend\build\roguelike.exe" (
    echo 编译失败，未找到可执行文件
    exit /b 1
)

echo [√] 编译完成
echo.
exit /b 0

:run_game
echo 启动游戏...
echo.
:: 确保使用 UTF-8 代码页
chcp 65001 >nul
backend\build\roguelike.exe
exit /b 0
