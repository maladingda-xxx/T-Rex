# 小恐龙跑酷游戏 🦖

一个使用 **C++17** 和 **SDL2** 编写的 Chrome Dino（T-Rex 跑酷）克隆游戏。控制一只奔跑的小恐龙，跳过仙人掌障碍，尽可能存活更久以获得更高的分数。

## 游戏特性

- **二段跳** — 在空中可以再次跳跃，实现二段跳
- **动态速度** — 游戏速度会以不规则的间隔在 0.4 倍到 1.8 倍之间随机变化
- **滚动地面** — 地面虚线持续滚动，营造奔跑感
- **计分系统** — 随时间自动加分（每秒 10 分），每跳过一棵仙人掌额外获得 50 分
- **自动重开** — 游戏结束后等待 1.5 秒自动重新开始
- **内置像素字体** — "GAME OVER" 文字使用自定义 5×7 像素字体渲染，无需外部字体文件

## 操作方式

| 按键 | 功能 |
|---|---|
| `空格` / `↑`（上方向键） | 跳跃 / 二段跳 |
| `Cmd + Q`（macOS） | 退出游戏 |
| `Esc` | 退出游戏 |

## 环境准备

需要安装 **SDL2** 开发库。

### 安装 SDL2

**macOS（Homebrew）：**
```bash
brew install sdl2
```

**Ubuntu / Debian：**
```bash
sudo apt install libsdl2-dev
```

**Fedora：**
```bash
sudo dnf install SDL2-devel
```

**Windows（MSYS2）：**
```bash
pacman -S mingw-w64-x86_64-SDL2
```

## 构建与运行

### 方式一：CMake（推荐）

```bash
mkdir -p build && cd build
cmake ..
make
./dino_game
```

### 方式二：Make

```bash
make
./dino_game
```

### 方式三：使用 CLion 打开

1. 用 CLion 打开项目文件夹
2. CLion 会自动识别 `CMakeLists.txt`
3. 点击 **构建**，然后点击 **运行**

## 项目结构

```
dino/
├── include/
│   ├── Constants.h    # 游戏常量（窗口尺寸、物理参数、颜色等）
│   ├── Dino.h         # 恐龙结构体及函数声明
│   └── Cactus.h       # 仙人掌结构体及管理器声明
├── src/
│   ├── main.cpp       # 入口文件：游戏主循环、渲染、碰撞检测
│   ├── Dino.cpp       # 恐龙物理、动画及渲染实现
│   └── Cactus.cpp     # 仙人掌生成、移动及渲染实现
├── CMakeLists.txt     # CMake 构建配置
├── Makefile           # 备选 GNU Make 构建配置
└── README.md
```
