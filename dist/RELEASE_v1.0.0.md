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
  - 死或生新得到：「存档」页的「一键重签」，让别的 Xbox、xemu 或别的玩家的存档能读：死或生 1、2 终极版，死或生 3 欧版、日版、亚洲版，
    沙滩排球。每作按游戏自己的存档格式签，在存档副本上验证过。死或生 3 美版的存档不签名，没有这个按钮。
  - 死或生的「从黑之章导入」联网主机改由「从旧版文件夹迁移」承担：现在六作本来就共用一台主机。
  - 显示页的「恢复默认」会连带恢复共用的主机设置（语言、声音），确认框里写明了。
- 死或生 2 终极版、沙滩排球选了游戏没有的语言（第 7–9 种）时，启动器提示会用英文（实测）。

### 为一个包而改的

- **预热文件按作品分文件夹**：`seed\ninja_gaiden\`、`seed\dou\`（1、2 终极版）、`seed\doa3\`、`seed\doax\`，每作只预热自己的那份；
  游戏学到的写进 `cache\<同名>\`。以前死或生四作共用一份，每作开机都要预热四作的全部状态；现在只预热自己的。忍者龙剑传两作仍共用一份，和 3.0.0 一样。
- 启动器、运行库、设置文件：`XBOX OG NINJA x DOA PC Launcher.exe`、`hayabusa.dll`、`hayabusa.ini`（每作一节，共用的在最前面）。
  游戏程序的名字不变。
- 说明分成三份：`README.md`（两个系列共同的：启动器、安装、设置、联网准备、Windows / Linux）、`README-Ninja-Gaiden.md`、`README-DOA.md`，各有英文版。
- **图标**：启动器有了自己的图标，是钢灰（忍者龙剑传）和红色（死或生）两条斜条交叉，上面一个「隼」字。
  忍者龙剑传两个程序的龙剑图标换成和死或生同样的深色底板与金边，钢灰斜条和死或生的红条左右对称。死或生的图标不变。
- **压缩包里的路径改用 `/`**：以前的包（忍者龙剑传到 3.0.0、死或生到 1.1.0）用的是 `\`，在 Linux、macOS（例如 Steam Deck）上用 unzip 解压，
  会解成一个很长的文件名。现在哪里解都正常。

### 测试

以下都在发布包里的文件上跑过（打包时自动跑，全部通过才出 zip）。

- **忍者龙剑传每个版本开机**：黑之章美版、零售美版、飓风 va-zh-x2 / vb-zh-x2.1 / 日文 x2.1、日韩版、欧版，2004 美版、欧版、日版体验版，
  以及美版 + 1.06.04、欧版 + 1.14.05 两个更新，各从空硬盘开机 40 秒（附带的小游戏各 20 秒），没有异常，启动设置与 3.0.0 逐行相同。
- **2004 的下载器（NEW NOTICE!）**：新加进检查，美版、欧版各在联网状态下跑 20 秒，没有异常；
  和 3.0.0 逐张截图对比，只有选中账号名的闪烁不同（截图时刻不同）。
- **死或生每作开机**：死或生 1、2 终极版，死或生 3 美、欧、日、亚洲版，沙滩排球，各跑 45 秒没有异常；
  死或生 2 终极版另从光盘上的 `default.xbe` 开机，正常转到游戏程序。
- **启动器**：两个系列 × 中英文 × 各页共 108 张截图；每个点击区域都有动作；共用代码里没有某一作的地址。
- **性能**（集显 Iris Xe，旧版与新版交替跑，远程控制软件关闭）：
  - 黑之章开场演示：平均帧时间 4.53 对 3.0.0 的 4.56 ms，p99 17.05 对 17.13 ms；2004 开场：2.29 对 2.33 ms。没有变慢。
  - 死或生 1、3、沙滩排球：和 1.1.0 持平。
  - 死或生 2 终极版：七对样本平均 6.21 对 1.1.0 的 6.01 ms，差别在局与局的波动范围内（这样的样本能分辨约 ±5%）；
    我们这边每帧的各项（绘制、出图、贴图、编译）相同或更低，差别在随对手和场地变化的游戏计算里。
  - 第一次进场景时现场编译着色器：死或生 2 是 3.1 对 1.1.0 的 2.8 ms，死或生 3 是 2.9 对 2.5 ms，都在两边各自的范围里。
    预热文件按作品分开以后补录了剧情模式，没录过的对局里着色器有 94%–100% 已在预热文件里。
  - **开机预热**：死或生 3 是 137 对 1.1.0 的 245 ms，沙滩排球 39 对 254 ms，比以前快。
    死或生 1、2 终极版是 339 对 247 ms，开机多约 0.1 秒：它那份预热文件补录后比以前四作合起来还大。
    预热在开机标志画面期间做，不影响进场景。
- **存档重签**：每作都在游戏自己写的存档副本上测过：把签名改坏后重签，恢复成原文件，逐字节相同；签名本来正确的不动，
  别的作品的存档不碰。忍者龙剑传的结果和 3.0.0 逐字节相同。
- **跨游戏读档**：硬盘里有死或生 3 的存档时，死或生 2 终极版和沙滩排球会照原机的方式找到它（沙滩排球读取了文件）。
- 发布包经 Windows Defender 扫描，8 个程序都没有威胁。

### 还没做到的

- **迁移时合并两台主机的账号**：要在游戏程序里加一个从另一个文件夹导入账号的选项，这一版没有做。两边都有主机时只能留一台。
- **启动时自动发现旧文件夹**：启动器不知道旧文件夹在哪，要自己在「从旧版文件夹迁移」里选。
- 没在真硬件上测到的：两个不同型号的真手柄同时插着时各自的名字（虚拟手柄测试里两个都显示成「Virtual pad」）；真麦克风的语音聊天；
  用真实账号登录迁移后的主机。
- 死或生 1 终极版、死或生 3 选第 7–9 种语言时的菜单文字还没在游戏里看过（不会出错，只是还不知道显示成哪种语言）。
- **死或生 3 美版和日版、亚洲版的存档互不相认**：这几版用同一个存档位置和文件名，但美版的存档没有签名、长度也不同，
  所以玩过美版再开日版或亚洲版（或者反过来），游戏很可能把存档当成坏档。真 Xbox 上换盘也一样，重签解决不了。
  两种都有的话，换版本之前先在「存档」页备份。欧版的存档放在自己的位置，不受影响。
- **死或生 2 终极版的 `system.dat` 不重签**：还不知道游戏怎么签它。从别处导入的存档里，这个文件可能仍然读不进。

遇到问题请带上 `logs` 文件夹反馈。

## 发布包

| 文件 | 大小 | SHA-256 |
|---|---|---|
| `xbox-og-ninja-x-doa-pc-launcher-1.0.0-win32.zip` | 6,034,270 字节 | `e28034a42f71bd812755a9f0191272a6914b5ad79d249d5d6505e135c67dcef2` |
| `xbox-og-ninja-x-doa-pc-launcher-1.0.0-win32-symbols.zip`（调试符号，只用来看崩溃报告，玩家不需要） | 27,798,469 字节 | `df6aa7014a29d216c7be68ca57ec6ee8bd36e5ff9746380f1cfb2f09d75ebd2c` |

解压后运行 `XBOX-OG-NINJA-x-DOA\XBOX OG NINJA x DOA PC Launcher.exe`。不含任何游戏数据。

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
  - Dead or Alive gains the Saves page's "Re-sign saves", so saves from another Xbox, from xemu or from another player
    load: 1 and 2 Ultimate, Dead or Alive 3's European, Japanese and Asian builds, and Xtreme. Each is signed as that
    game's own save format does, checked on copies of saves. Dead or Alive 3's US build signs none: no such button.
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
- **Icons**: the launcher has its own, a steel bar (Ninja Gaiden) and a red one (Dead or Alive) crossed under the
  character 隼. Ninja Gaiden's two programs keep the Dragon Sword, now on Dead or Alive's dark plate and gold edge, with a
  steel bar mirroring Dead or Alive's red one. Dead or Alive's icon is unchanged.
- **Paths in the zip use `/`**: earlier packages (Ninja Gaiden to 3.0.0, Dead or Alive to 1.1.0) used `\`, which unzip on
  Linux and macOS (a Steam Deck, for example) turns into one long file name. The package now unzips right everywhere.

### Tests

All run on the package's own files (automatically when packing; no zip unless all pass).

- **Every Ninja Gaiden build starts**: Black's US, US retail, Hurricane va-zh-x2 / vb-zh-x2.1 / Japanese x2.1, Japan / Korea and
  European builds; 2004's US disc, European disc and Japanese demo; and the US disc with 1.06.04 and the European with 1.14.05:
  each from an empty hard disk for 40 s (the bundled programs 20 s each), no faults, start-up setup line for line as in 3.0.0.
- **2004's downloader (NEW NOTICE!)**: new in the checks, US and European, 20 s each online, no faults; compared picture by
  picture with 3.0.0, only the blinking selected account name differs (captured at different moments).
- **Every Dead or Alive game starts**: Dead or Alive 1 and 2 Ultimate, Dead or Alive 3 (US, European, Japanese, Asian) and
  Xtreme Beach Volleyball, 45 s each, no faults; Dead or Alive 2 Ultimate also from the disc's `default.xbe`, which moves on to
  the game's program as it should.
- **Launcher**: 108 pictures (both series x Chinese / English x every page); every click area has an action; no game's address
  in the shared code.
- **Performance** (Iris Xe iGPU, old and new alternated, remote-control software off):
  - Black's attract demo: average frame 4.53 vs 3.0.0's 4.56 ms, p99 17.05 vs 17.13 ms; 2004's opening: 2.29 vs 2.33 ms.
    Nothing slower.
  - Dead or Alive 1, 3 and Xtreme: as in 1.1.0.
  - Dead or Alive 2 Ultimate: seven pairs, average 6.21 vs 1.1.0's 6.01 ms, within the spread from match to match (samples
    like these tell about ±5% apart); our parts of each frame (drawing, presenting, textures, compiling) are the same or
    lower, the difference is in the game's own work, which changes with the opponent and the stage.
  - Shaders compiled on a first visit: Dead or Alive 2 3.1 vs 1.1.0's 2.8 ms, Dead or Alive 3 2.9 vs 2.5 ms, each within both
    sides' spread. Story mode was recorded again after the warm-up files were split per game; in matches never recorded,
    94%-100% of the shaders were already in the warm-up files.
  - **Warm-up at start**: Dead or Alive 3 137 vs 1.1.0's 245 ms, Xtreme 39 vs 254 ms, faster than before. Dead or Alive 1 and 2
    Ultimate 339 vs 247 ms, about 0.1 s more at start: its warm-up file, recorded again, is now larger than the four games'
    together used to be. The warm-up runs during the start-up logos and does not touch entering a scene.
- **Re-signing saves**: tested for every game on copies of saves the game itself wrote: with their signatures broken,
  re-signing gives back the original files byte for byte; saves signed right and other games' saves are not touched.
  Ninja Gaiden's result is byte-identical to 3.0.0's.
- **Saves across games**: with a Dead or Alive 3 save on the hard disk, Dead or Alive 2 Ultimate and Xtreme find it as
  on the console (Xtreme reads the file).
- Scanned with Windows Defender: the 8 programs are clean.

### Not done yet

- **Merging two consoles' accounts when moving in**: needs a game-program option to import accounts from another folder,
  not in this release. With a console on both sides only one stays.
- **Finding old folders at start**: the launcher cannot know where they are; choose one under "Move in from an older folder".
- Not tested on real hardware: the names two controllers of different models show when plugged in together (in the
  virtual-pad test both show as "Virtual pad"); voice chat with a real microphone; signing in with real accounts on a
  moved-in console.
- Dead or Alive 1 Ultimate and 3 with the 7th-9th language: the menus have not been looked at in the game yet (nothing
  fails; which language they show is not known yet).
- **Dead or Alive 3's US build and its Japanese and Asian builds do not take each other's saves**: they keep them in
  the same place under the same name, but the US save is not signed and has another length, so after playing one,
  the other most likely reads the save as damaged. It is the same on an Xbox when changing discs; re-signing cannot fix
  it. With both, back the saves up on the Saves page before changing. The European build keeps its own and is not
  affected.
- **Dead or Alive 2 Ultimate's `system.dat` is not re-signed**: how the game signs it is not known yet, so in saves
  from elsewhere that file may still not load.

Please send the `logs` folder with any report.

## Package

| File | Size | SHA-256 |
|---|---|---|
| `xbox-og-ninja-x-doa-pc-launcher-1.0.0-win32.zip` | 6,034,270 bytes | `e28034a42f71bd812755a9f0191272a6914b5ad79d249d5d6505e135c67dcef2` |
| `xbox-og-ninja-x-doa-pc-launcher-1.0.0-win32-symbols.zip` (debug symbols, only to read crash reports; players don't need it) | 27,798,469 bytes | `df6aa7014a29d216c7be68ca57ec6ee8bd36e5ff9746380f1cfb2f09d75ebd2c` |

Unzip and run `XBOX-OG-NINJA-x-DOA\XBOX OG NINJA x DOA PC Launcher.exe`. No game data is included.

Author: bilibili 哈雅布撒 (QQ: 2682557218)
