// The programs of the Ninja Gaiden release (games.h StubProgram): Ninja Gaiden Black.exe (the stub's NGB_GAME 1),
// Ninja Gaiden.exe (2004, NGB_GAME 2), and 0, the old "Ninja Gaiden Black Any.exe" (still working when it is left in a
// folder after an update), which runs whichever game it finds. Moved from main.cpp (docs/35 step 3 E); the messages as they were.
#include "games/games.h"

#include <iterator>

namespace {

const char *const kLauncher = "Ninja Gaiden Black&2004 PC Launcher.exe";
constexpr uint32_t kTitleBlack = 0x5443000D, kTitleNg04 = 0x54430003; // Ninja Gaiden Black (not BLACK), Ninja Gaiden (2004)

std::string any_not_found(const std::string &path, const std::string &err)
{
    const std::string launcher = kLauncher;
    return "找不到游戏。请打开启动器（" + launcher + "），在「安装」页安装游戏。\n\n"
           "The game was not found (" + path + ": " + err + ").\n\n"
           "Install it with the launcher (" + launcher + ", Install page), or give the folder with the "
           "game's files on the command line.";
}

std::string black_not_found(const std::string &path, const std::string &err)
{
    const std::string launcher = kLauncher;
    return "找不到游戏。请打开启动器（" + launcher + "），在「安装」页安装游戏（黑之章；玩 2004 请用 Ninja Gaiden.exe）。\n\n"
           "The game was not found (" + path + ": " + err + ").\n\n"
           "Install it with the launcher (" + launcher + ", Install page), or give the folder with the "
           "game's files on the command line. For Ninja Gaiden (2004) use Ninja Gaiden.exe.";
}

std::string black_wrong_game(const std::string &path)
{
    return "这里找到的是《忍者龙剑传》（2004）（" + path + "），不是黑之章。玩 2004 请用 Ninja Gaiden.exe；"
           "玩黑之章请在启动器左上角切到「黑之章」并安装黑之章。\n\n"
           "The game found here is Ninja Gaiden (2004) (" + path + "), not Ninja Gaiden Black. For 2004 "
           "use Ninja Gaiden.exe; for Black choose Black at the launcher's top left and install it.";
}

std::string ng04_not_found(const std::string &path, const std::string &err)
{
    const std::string launcher = kLauncher;
    return "找不到《忍者龙剑传》（2004）。请打开启动器（" + launcher + "），在左上角切到「2004」，在「安装」页安装游戏。\n\n"
           "Ninja Gaiden (2004) was not found (" + path + ": " + err + ").\n\n"
           "Open the launcher (" + launcher + "), choose 2004 at the top left and install the game on the "
           "Install page, or give the folder with the game's files on the command line.";
}

std::string ng04_wrong_game(const std::string &path)
{
    return "这里找到的是《忍者龙剑传 黑之章》（" + path + "），不是 2004。玩黑之章请用 Ninja Gaiden Black.exe；"
           "玩 2004 请在启动器左上角切到「2004」并安装 2004。\n\n"
           "The game found here is Ninja Gaiden Black (" + path + "), not Ninja Gaiden (2004). For Black "
           "use Ninja Gaiden Black.exe; for 2004 choose 2004 at the launcher's top left and install it.";
}

// launcher.ini's game, else game\default.xbe (the release layout), else game\x21\default.xbe (run.bat's and 0.1.0's);
// 2004: launcher.ini's game_ng04, else game_ng04\default.xbe (the launcher's default folder for it)
const wchar_t *const kBlackPaths[] = {L"game\\default.xbe", L"game\\x21\\default.xbe"};
const wchar_t *const kNg04Paths[] = {L"game_ng04\\default.xbe"};

const StubProgram kPrograms[] = {
    {0, nullptr, 0, L"game", kBlackPaths, std::size(kBlackPaths), any_not_found, nullptr},
    {1, "Ninja Gaiden Black.exe", kTitleBlack, L"game", kBlackPaths, std::size(kBlackPaths), black_not_found, black_wrong_game},
    {2, "Ninja Gaiden.exe", kTitleNg04, L"game_ng04", kNg04Paths, std::size(kNg04Paths), ng04_not_found, ng04_wrong_game},
};

} // namespace

const StubProgram *stub_program(int id)
{
    for (const StubProgram &p : kPrograms)
        if (p.id == id) return &p;
    return nullptr;
}

const StubProgram *stub_program_for_title(uint32_t title_id)
{
    for (const StubProgram &p : kPrograms)
        if (p.title_id && p.title_id == title_id) return &p;
    return nullptr;
}
