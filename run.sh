#!/bin/bash

# CLI Roguelike 游戏一键运行脚本

set -e

echo "=== CLI Roguelike 游戏 ==="
echo ""

# 检测操作系统
detect_os() {
    if [[ "$OSTYPE" == "darwin"* ]]; then
        OS="macos"
    elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
        OS="linux"
        # 检测发行版
        if [ -f /etc/os-release ]; then
            . /etc/os-release
            DISTRO=$ID
        fi
    else
        OS="unknown"
    fi
}

# 安装 Homebrew (macOS)
install_homebrew() {
    if ! command -v brew &> /dev/null; then
        echo "[!] 正在安装 Homebrew..."
        /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
        
        # 添加到 PATH
        if [[ -f /opt/homebrew/bin/brew ]]; then
            eval "$(/opt/homebrew/bin/brew shellenv)"
        elif [[ -f /usr/local/bin/brew ]]; then
            eval "$(/usr/local/bin/brew shellenv)"
        fi
    fi
}

# 安装依赖 (macOS)
install_deps_macos() {
    install_homebrew
    
    if ! command -v cmake &> /dev/null; then
        echo "[!] 正在安装 cmake..."
        brew install cmake
    fi
    
    if ! command -v g++ &> /dev/null && ! command -v clang++ &> /dev/null; then
        echo "[!] 正在安装 Xcode Command Line Tools..."
        xcode-select --install 2>/dev/null || true
        echo "请在弹出窗口中确认安装，安装完成后重新运行此脚本"
        exit 0
    fi
}

# 安装依赖 (Linux - Debian/Ubuntu)
install_deps_debian() {
    echo "[!] 正在安装依赖..."
    sudo apt-get update
    sudo apt-get install -y build-essential cmake
}

# 安装依赖 (Linux - RHEL/CentOS/Fedora)
install_deps_rhel() {
    echo "[!] 正在安装依赖..."
    if command -v dnf &> /dev/null; then
        sudo dnf install -y gcc-c++ cmake make
    else
        sudo yum install -y gcc-c++ cmake make
    fi
}

# 安装依赖 (Linux - Arch)
install_deps_arch() {
    echo "[!] 正在安装依赖..."
    sudo pacman -Sy --noconfirm base-devel cmake
}

# 检查并安装依赖
check_dependencies() {
    detect_os
    
    local need_install=false
    
    if ! command -v cmake &> /dev/null; then
        echo "[!] 未找到 cmake"
        need_install=true
    fi
    
    if ! command -v make &> /dev/null; then
        echo "[!] 未找到 make"
        need_install=true
    fi
    
    if ! command -v g++ &> /dev/null && ! command -v clang++ &> /dev/null; then
        echo "[!] 未找到 C++ 编译器"
        need_install=true
    fi
    
    if [ "$need_install" = true ]; then
        echo ""
        echo "检测到缺少依赖，正在自动安装..."
        echo ""
        
        case $OS in
            macos)
                install_deps_macos
                ;;
            linux)
                case $DISTRO in
                    ubuntu|debian|linuxmint|pop)
                        install_deps_debian
                        ;;
                    fedora|centos|rhel|rocky|almalinux)
                        install_deps_rhel
                        ;;
                    arch|manjaro)
                        install_deps_arch
                        ;;
                    *)
                        echo "未知的 Linux 发行版: $DISTRO"
                        echo "请手动安装: cmake, make, g++"
                        exit 1
                        ;;
                esac
                ;;
            *)
                echo "未知的操作系统"
                echo "请手动安装: cmake, make, g++"
                exit 1
                ;;
        esac
        
        echo ""
        echo "[√] 依赖安装完成"
    else
        echo "[√] 依赖检查通过"
    fi
}

# 编译项目
build_project() {
    echo "正在编译项目..."
    
    mkdir -p backend/build
    cd backend/build
    
    cmake .. -DCMAKE_BUILD_TYPE=Release
    make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)
    
    cd ../..
    echo "编译完成!"
    echo ""
}

# 运行游戏
run_game() {
    echo "启动游戏..."
    echo ""
    
    # 设置 UTF-8 环境
    export LANG=en_US.UTF-8
    export LC_ALL=en_US.UTF-8
    
    ./backend/build/roguelike
}

# 主流程
main() {
    check_dependencies
    build_project
    run_game
}

main
