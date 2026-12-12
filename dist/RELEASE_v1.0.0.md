初代 Xbox《忍者龙剑传》与《死或生》两个系列共六作的非官方 Windows 原生移植，一个启动器、一个包。**1.0.0**。

## 1.0.0：XBOX OG NINJA×DOA PC Launcher

以前分开发布的两个移植合成一个：《忍者龙剑传》移植（最后一版 3.0.0）和《死或生》移植（最后一版 1.1.0）。六作共用一个启动器、
一个运行库 `hayabusa.dll`。各作的画面、帧节拍、声音、存档、联网做法和那两个最后版本相同；新的是启动器，以及几处为了一个包而改的地方。
版本号从 1.0.0 重新开始。

| 系列 | 作品 |
|---|---|
| 忍者龙剑传 | 黑之章（美版、日韩版、欧版原版，基本版 va-zh-x2，飓风版 vb-zh-x2.1 / vb-jp-x2.1）；忍者龙剑传（2004）（美版、欧版光盘与联网更新，日版店头体验版，飓风包） |
| 死或生 | 死或生 1 终极版、死或生 2 终极版、死或生 3（美、欧、日、亚洲版）、死或生 沙滩排球 |

### 先看这里：这次更新对你有什么影响

| 你的情况 | 怎么做 |
|---|---|
| 新玩家 | 解压，运行 `XBOX OG NINJA x DOA PC Launcher.exe`，左上角选系列和作品，在「安装」页从自己的游戏镜像安装 |
| 玩过《忍者龙剑传》移植（3.x 及更早） | 解压到**新文件夹**，打开启动器，在「安装」页的「从旧版文件夹迁移」选原来的 `NGB-Hurricane` 文件夹：设定、存档、备份、联网主机搬过来，游戏直接用那里装好的，不用重装；旧文件夹不动 |
| 玩过《死或生》移植（1.x） | 同上，选原来的 DOA 文件夹 |
| 两个都玩过 | 先迁一个，再迁另一个。两边都有联网主机时由你选留哪台，默认留注册过的；另一台的账号这一版还不能并进来（见「还没做到的」） |

迁移不复制缓存：以前学到的「第一次进场景」的预热记录不再用，有些地方第一次去会像新装一样卡一下；包里自带的预热文件已经覆盖了大部分。

### 启动器

- **一个启动器管六作**：左上角选系列（忍者龙剑传 / 死或生），再选作品；没装的系列也显示，方便以后装。
- **设置按作品分开**：改一作不影响别的作品。六作共用的项旁边有金色「全部游戏」标签，点开能看到完整清单：系统语言、声音与数字输出、
  显卡、CPU 核心与固定游戏时钟，以及联网的主机、账号、DNS、UPnP、语音设备。
- **复制自**：「显示」「图形」「控制」页的页头，把另一作这一页的设置复制过来。目标作品没有的项不复制，确认框里会列出来（例如
  死或生没有 21:9、招式闪光）；控制页只在按键布局相同的作品之间复制。复制后按「保存」才生效。
- **六作一览**：「安装」页下面，显示哪几作装好了，点一行切过去；已装的作品可以「快捷方式」到桌面，效果和「开始游戏」一样。
- **从旧版文件夹迁移**：见上面的表。
- 两个系列原有的功能都在，没有删减；只去掉了忍者龙剑传「存档」页的 xRevive 导入 / 导出。
  - 忍者龙剑传新得到：实时手柄列表、「从别处导入存档」。
  - 死或生的「从黑之章导入」联网主机改由「从旧版文件夹迁移」承担：现在六作本来就共用一台主机。
  - 显示页的「恢复默认」会连带恢复共用的主机设置（语言、声音），确认框里写明了。
- 死或生 2 终极版、沙滩排球选了游戏没有的语言（第 7–9 种）时，启动器提示会用英文（实测）。

### 为一个包而改的

- **预热文件按作品分文件夹**：`seed\ninja_gaiden\`、`seed\dou\`（1、2 终极版）、`seed\doa3\`、`seed\doax\`，每作只预热自己的那份；
  游戏学到的写进 `cache\<同名>\`。以前死或生四作共用一份，每作开机都要预热四作的全部状态；现在只预热自己的。忍者龙剑传两作仍共用一份，和 3.0.0 一样。
- 启动器、运行库、设置文件：`XBOX OG NINJA x DOA PC Launcher.exe`、`hayabusa.dll`、`hayabusa.ini`（每作一节，共用的在最前面）。
  游戏程序的名字不变。
- 说明分成三份：`README.md`（两个系列共同的：启动器、安装、设置、联网准备、Windows / Linux）、`README-Ninja-Gaiden.md`、`README-DOA.md`，各有英文版。

### 测试

（打包时填写）

### 还没做到的

- **迁移时合并两台主机的账号**：要在游戏程序里加一个从另一个文件夹导入账号的选项，这一版没有做。两边都有主机时只能留一台。
- **启动时自动发现旧文件夹**：启动器不知道旧文件夹在哪，要自己在「从旧版文件夹迁移」里选。
- 没在真硬件上测到的：两个不同型号的真手柄同时插着时各自的名字（虚拟手柄测试里两个都显示成「Virtual pad」）；真麦克风的语音聊天；
  用真实账号登录迁移后的主机。
- 死或生 1 终极版、死或生 3 选第 7–9 种语言时的菜单文字还没在游戏里看过（不会出错，只是还不知道显示成哪种语言）。

遇到问题请带上 `logs` 文件夹反馈。

## 发布包

（打包时填写）

不含任何游戏数据。

作者：b站 哈雅布撒（QQ：2682557218）

---

## English

An unofficial native Windows port of six original-Xbox games of two series, Ninja Gaiden and Dead or Alive, in one package
with one launcher. **1.0.0**.

## 1.0.0: XBOX OG NINJA×DOA PC Launcher

The two ports released separately until now become one: the Ninja Gaiden port (last released as 3.0.0) and the Dead or
Alive port (last released as 1.1.0). All six games share one launcher and one runtime, `hayabusa.dll`. Each game's
picture, frame pacing, sound, saves and online play work as in those two last releases; what is new is the launcher, and
a few changes one package needed. Version numbers start again at 1.0.0.

| Series | Games |
|---|---|
| Ninja Gaiden | Ninja Gaiden Black (US, Japan / Korea and European retail, basic va-zh-x2, Hurricane vb-zh-x2.1 / vb-jp-x2.1); Ninja Gaiden (2004) (US and European discs with their online updates, the Japanese shop demo, the Hurricane Packs) |
| Dead or Alive | Dead or Alive 1 Ultimate, Dead or Alive 2 Ultimate, Dead or Alive 3 (US, European, Japanese, Asian), Dead or Alive Xtreme Beach Volleyball |

### Start here: what this update means for you

| You are | What to do |
|---|---|
| New | Unzip, run `XBOX OG NINJA x DOA PC Launcher.exe`, pick the series and the game at the top left, install from your own disc image on the Install page |
| A player of the Ninja Gaiden port (3.x or earlier) | Unzip into a **new folder**, open the launcher, and under "Move in from an older folder" on the Install page choose your old `NGB-Hurricane` folder: the settings, saves, backups and online console move in, and the games installed there are used where they are, with no reinstall; the old folder is not changed |
| A player of the Dead or Alive port (1.x) | The same, choosing your old Dead or Alive folder |
| Both | Move one in, then the other. When both have an online console you choose which stays, by default the registered one; the other's accounts cannot be merged in yet (see "Not done yet") |

Moving in does not copy caches: what earlier runs learned about warming up areas is not used, so a few places hitch once
the first time, as on a new install; the warm-up files in the package cover most of them.

### Launcher

- **One launcher for six games**: pick the series (Ninja Gaiden / Dead or Alive) at the top left, then the game; a series
  not installed is shown too, to install later.
- **Settings per game**: changing one game's never changes another's. Settings all six share carry a gold "All games" tag;
  click it for the whole list: the system language, sound and digital output, the graphics card, CPU cores and the fixed
  game clock, and for online play the console, accounts, DNS, UPnP and voice devices.
- **Copy from**: in the header of the Display, Graphics and Controls pages, copies that page's settings from another game.
  What this game does not have is not copied, and the confirmation lists it (Dead or Alive has no 21:9 and no move flash,
  for example); the Controls page copies only between games with the same layout of keys. Save then applies them.
- **The six games**: at the bottom of the Install page, which games are installed; click one to show it. An installed
  game's "Shortcut" puts one on the desktop that starts it just as Play does.
- **Move in from an older folder**: see the table above.
- Every feature of both launchers is kept; only the Ninja Gaiden Saves page's xRevive import / export is gone.
  - Ninja Gaiden gains the live list of controllers and "Import saves" from another folder.
  - Dead or Alive's "import from Black" for the online console is now "Move in from an older folder": all six games share
    one console anyway.
  - The Display page's "Restore defaults" also restores the shared console settings (language, sound); its confirmation
    says so.
- Dead or Alive 2 Ultimate and Xtreme with a language the game does not have (the 7th-9th): the launcher says English
  will be used (tested).

### Changed for one package

- **Warm-up files per game**: `seed\ninja_gaiden\`, `seed\dou\` (Ultimate 1 and 2), `seed\doa3\`, `seed\doax\`; each game
  warms up only its own, and what it learns goes into `cache\<same name>\`. Dead or Alive's four games shared one set
  before, so each start warmed up all four games' states; now each its own. Ninja Gaiden's two games still share one set,
  as in 3.0.0.
- The launcher, runtime and settings file: `XBOX OG NINJA x DOA PC Launcher.exe`, `hayabusa.dll`, `hayabusa.ini` (a
  section per game, the shared settings at the top). The game programs keep their names.
- Three READMEs: `README.md` (what both series share: the launcher, installing, settings, getting ready for online play,
  Windows / Linux), `README-Ninja-Gaiden.md`, `README-DOA.md`, each with an English version.

### Tests

(filled in when packing)

### Not done yet

- **Merging two consoles' accounts when moving in**: needs a game-program option to import accounts from another folder,
  not in this release. With a console on both sides only one stays.
- **Finding old folders at start**: the launcher cannot know where they are; choose one under "Move in from an older folder".
- Not tested on real hardware: the names two controllers of different models show when plugged in together (in the
  virtual-pad test both show as "Virtual pad"); voice chat with a real microphone; signing in with real accounts on a
  moved-in console.
- Dead or Alive 1 Ultimate and 3 with the 7th-9th language: the menus have not been looked at in the game yet (nothing
  fails; which language they show is not known yet).

Please send the `logs` folder with any report.

## Package

(filled in when packing)

No game data is included.

Author: bilibili 哈雅布撒 (QQ: 2682557218)
