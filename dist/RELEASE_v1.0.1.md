初代 Xbox《忍者龙剑传》与《死或生》两个系列共六作的非官方 Windows 原生移植，一个启动器、一个包。**1.0.1**。

## 1.0.1：迁移可以把游戏搬过来，启动器修了几处体验问题

只改了启动器，游戏程序、运行库和预热文件和 1.0.0 相同，画面、声音、存档都不变。从 1.0.0 升级：解压覆盖原文件夹即可。

### 新增：迁移时可以把游戏搬到本文件夹

「安装」页「从旧版文件夹迁移」的确认框里多了一个选择，所有作品一起选：

| 选项 | 好处 | 代价 |
|---|---|---|
| **游戏留在原处**（默认，推荐） | 瞬间完成，什么都不搬；旧版本照常能玩 | 旧文件夹要一直留着 |
| **把游戏移到本文件夹** | 游戏和启动器在一起，旧文件夹可以整个删掉 | 旧版启动器从此找不到这些游戏 |

- 同一个盘：直接移动文件夹，瞬间完成。
- 另一个盘：要复制（框里写明每作多大、这个盘还剩多少，空间不够就不能选）。复制有进度、可以取消；复制完先校验游戏文件，
  通过了才把原文件夹移进回收站；不通过或取消就删掉复制的那份，游戏留在原处。
- 本文件夹里这作的游戏文件夹已经有东西时，这一作不搬，结果里写明原因。死或生 1、2 终极版共用一个文件夹，一起搬。

### 修复

- **迁移完，正在显示的那作仍显示「未安装」、开始按钮不能点**，要切换作品或重开启动器才好。现在迁移完马上就能开始。
- **安装（或搬游戏）进行中**：
  - 「开始游戏」不能点，旁边写明原因。以前点了启动器会关掉，安装被中断，留下装了一半的文件夹。
  - 关窗口会先问「继续安装 / 取消安装并关闭」。以前直接取消。
  - 切换作品会跳到安装页说明原因，以前没有反应。
  - 迁移按钮不能点。
- **游戏开着时**，安装飓风包、安装死或生更新、卸载内容都会拒绝并说明原因，不再改动游戏正在用的文件。
- **启动游戏失败**（例如被杀毒软件拦截）时，开始按钮旁显示 Windows 给的原因和怎么办，以前什么都不发生。
- 「存档」页把迁移前自动做的备份标为「迁移前自动备份」，以前误标成「手动备份」。
- 迁移时带上旧文件夹里各作的显卡偏好（省电 / 高性能），只对这里还没设过的作品。
- 「联网」页「重建主机」：存档文件夹写成相对路径时也能找对；有文件挪不开（正被占用）时不建新主机，旧主机原样保留，并说明是哪个文件。

### 测试

- **和 1.0.0 相比**：游戏程序、运行库 `hayabusa.dll` 和全部预热文件，除版本号和链接时间戳外逐字节相同；改了的只有启动器和两份 README。
- **打包检查全部通过**：忍者龙剑传每个版本、两个联网更新、附带小游戏、两个下载器都开机跑过，没有错误；死或生八项（含 DOA3 四个区域）都没有错误；
  启动器 108 张截图、每个点击区域都有动作；Windows Defender 扫描 8 个程序都没有威胁。
- **启动器新测试**（都用副本文件夹，不碰玩家的文件）：安装中和游戏运行中的各种操作，中、英文各 10 项通过；搬游戏六种情况
  （同盘、跨盘、校验失败、目标不是空的、空间不够、跨盘复制到一半关窗口）都通过；把启动器每个控件各点一遍（437 下），
  写出的设定和 1.0.0 相同（新增的确认框除外）。

### 还没做到的

和 1.0.0 相同（见 1.0.0 发布说明），主要是：

- 迁移时合并两台主机的账号；启动时自动发现旧文件夹。
- 死或生 3 美版和日版、亚洲版的存档互不相认（真 Xbox 上换盘也一样），换版本之前先在「存档」页备份；欧版不受影响。
- 死或生 2 终极版的 `system.dat` 不重签。

遇到问题请带上 `logs` 文件夹反馈。

## 发布包

| 文件 | 大小 | SHA-256 |
|---|---|---|
| `xbox-og-ninja-x-doa-pc-launcher-1.0.1-win32.zip` | 6,049,897 字节 | `a258b1a3e920200ae443d5d5c4aa1b7134e479e1db7e3dea6117bb4bdcdc9e8e` |
| `xbox-og-ninja-x-doa-pc-launcher-1.0.1-win32-symbols.zip`（调试符号，只用来看崩溃报告，玩家不需要） | 31,819,386 字节 | `600c26d374c4852f71b29a6edd94049ac3ae2802616fbd2cf5284110a28c88f7` |

解压后运行 `XBOX-OG-NINJA-x-DOA\XBOX OG NINJA x DOA PC Launcher.exe`。不含任何游戏数据。

作者：b站 哈雅布撒（QQ：2682557218）

---

## English

An unofficial native Windows port of six original-Xbox games of two series, Ninja Gaiden and Dead or Alive: one launcher,
one package. **1.0.1**.

## 1.0.1: moving in can bring the games over; launcher fixes

Only the launcher changed: the game programs, the runtime and the prewarm files are 1.0.0's, so pictures, sound and saves
are the same. From 1.0.0: unzip over the old folder.

### New: moving in can move the games into this folder

The confirmation of "Move in from an older folder" (Install page) has a new choice, for all the games at once:

| Choice | Gain | Cost |
|---|---|---|
| **Games stay where they are** (default, recommended) | Done at once, nothing moves; the old version still plays | The old folder has to stay |
| **Move the games into this folder** | Games and launcher together; the old folder can be deleted | The old launcher no longer finds those games |

- On the same drive: the folder is moved, at once.
- On another drive: they are copied (the confirmation says how big each is and what is free here; without the room the
  choice is off). The copy shows its progress and can be cancelled; the copy's files are checked first, and only then the
  old folder goes into the Recycle Bin. If the check fails or it is cancelled, the copy is removed and the game stays.
- A game whose folder here already holds something stays where it is, and the result says why. Dead or Alive 1 and 2
  Ultimate share one folder and move together.

### Fixes

- **After moving in, the game shown still said "not installed" and Play was off** until another game was chosen or the
  launcher started again. Play is ready at once now.
- **While installing (or moving games)**:
  - Play is off, with the reason beside it. Before, it closed the launcher, which stopped the install halfway.
  - Closing asks: keep installing, or stop the install and close. Before, the install just stopped.
  - Choosing another game opens the Install page and says why. Before, nothing happened.
  - Moving in is off.
- **While a game runs**, installing the Hurricane Packs or Dead or Alive's update and uninstalling content are refused
  with the reason, instead of changing files the game uses.
- **When the game program does not start** (an antivirus blocking it, for example), Windows' reason and what to do show
  beside Play. Before, nothing happened.
- The Saves page names the backup made before moving in "before moving in" (it said "made by hand").
- Moving in carries each game's graphics preference (power saving / high performance) over, where none is set here.
- Online page, Rebuild: a save folder given as a relative path is found right; when a file cannot be moved (in use) no
  new console is made, the old one stays whole and the file is named.

### Tests

- **Compared with 1.0.0**: the game programs, the runtime `hayabusa.dll` and every prewarm file are byte-identical apart from
  the version number and link time stamps; only the launcher and the two READMEs changed.
- **Package checks all passed**: every Ninja Gaiden build, both online updates, the bundled games and both downloaders started
  with no errors; Dead or Alive's eight runs (Dead or Alive 3's four regions among them) had none; 108 launcher pictures, every
  click area with an action; Windows Defender found the 8 programs clean.
- **New launcher tests** (on copies, never a player's folder): what is allowed while installing or while a game runs, 10 cases
  each in Chinese and English, passed; moving games, six cases (same drive, other drive, check failed, folder not empty, not
  enough room, the window closed halfway through a copy), passed; every launcher control clicked once (437 clicks): the
  settings written match 1.0.0's (apart from the new confirmation).

### Not done yet

As in 1.0.0 (see its notes), mainly:

- Merging two consoles' accounts when moving in; finding old folders at start.
- Dead or Alive 3's US build and its Japanese and Asian builds do not take each other's saves (the same on an Xbox when
  changing discs): back the saves up on the Saves page before changing. The European build is not affected.
- Dead or Alive 2 Ultimate's `system.dat` is not re-signed.

Please send the `logs` folder with any report.

## Package

| File | Size | SHA-256 |
|---|---|---|
| `xbox-og-ninja-x-doa-pc-launcher-1.0.1-win32.zip` | 6,049,897 bytes | `a258b1a3e920200ae443d5d5c4aa1b7134e479e1db7e3dea6117bb4bdcdc9e8e` |
| `xbox-og-ninja-x-doa-pc-launcher-1.0.1-win32-symbols.zip` (debug symbols, only to read crash reports; players don't need it) | 31,819,386 bytes | `600c26d374c4852f71b29a6edd94049ac3ae2802616fbd2cf5284110a28c88f7` |

Unzip and run `XBOX-OG-NINJA-x-DOA\XBOX OG NINJA x DOA PC Launcher.exe`. No game data is included.

Author: bilibili 哈雅布撒 (QQ: 2682557218)
