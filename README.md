## How to Run

### 方式一：本地一键运行（推荐）

**Linux / macOS:**
```bash
chmod +x run.sh
./run.sh
```

**Windows:**
```cmd
run.bat
```

脚本会自动检测并安装缺少的依赖（cmake、g++等）。

### 方式二：Docker 运行

```bash
# 构建并交互式运行
docker-compose run --rm roguelike

# 或者先构建再运行
docker-compose build
docker run -it roguelike-game
```

### 方式三：手动编译（Linux/macOS）

```bash
cd backend
mkdir build && cd build
cmake ..
make
./roguelike
```

### 方式四：Windows 编译

```bash
cd backend
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
roguelike.exe
```

## Services

| 服务 | 说明 |
|------|------|
| roguelike | CLI Roguelike 游戏主程序 |

## 测试账号

无需账号，单机游戏直接运行即可。

## 题目内容

构建一个 CLI 的 Roguelike 游戏，使用 C++ 作为项目语言。

---

## 游戏介绍

这是一个经典的 Roguelike 地下城探索游戏，具有以下特性：

### 核心玩法

- **随机生成地图**：每次游戏地图都不同
- **回合制战斗**：与各种怪物战斗
- **物品收集**：武器、护甲、药水、金币
- **角色成长**：升级获得属性提升
- **视野系统**：只能看到周围区域
- **10层地下城**：通关最后一层获得胜利

### 操作说明

| 按键 | 功能 |
|------|------|
| W/↑ | 向上移动 |
| S/↓ | 向下移动 |
| A/← | 向左移动 |
| D/→ | 向右移动 |
| G | 拾取物品 |
| I | 打开背包 |
| . | 休息恢复 |
| > | 下楼梯 |
| ? | 帮助 |
| Q | 退出 |

### 符号说明

| 符号 | 含义 |
|------|------|
| @ | 玩家 |
| . | 地板 |
| # | 墙壁 |
| > | 楼梯 |
| r | 老鼠 |
| g | 哥布林 |
| o | 兽人 |
| T | 巨魔 |
| D | 龙 |
| $ | 金币 |
| ! | 药水 |
| / | 武器 |
| [ | 护甲 |

### 技术实现

- **语言**：C++17
- **构建**：CMake
- **跨平台**：支持 Windows/Linux/macOS
- **终端渲染**：ANSI 转义序列
- **地图生成**：BSP 房间生成算法
- **视野计算**：Shadowcasting FOV 算法
- **AI**：简单追踪 AI
