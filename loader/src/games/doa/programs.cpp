// The programs of the Dead or Alive release (games.h StubProgram): one for each game (the stub's NGB_GAME 4-7, as the
// launcher's switch), all with one runtime. Moved from the DOA port (doa-v1.1.0-final main.cpp kDoaPrograms,
// doa_default_game, doa_program_for); the message as it was.
//   - launcher.ini [launcher] keeps the game's folder (game_dou holds both games of Dead or Alive Ultimate's disc), the
//     program its xbe there (StubProgram::xbe);
//   - the saves: launcher.ini's hdd, else savedata beside the program; the cache partition: cache_<disc> in it, shared by
//     the disc's two games (their install is one).
// No wrong-game check (title_id 0): the port never had one for these, and Dead or Alive 3's discs have two title ids.
#include "games/games.h"
#include "port_files.h"

#include <iterator>

namespace {

const char *const kLauncher = kLauncherFile; // shared/port_files.h

std::string doa_not_found(const std::string &path, const std::string &err)
{
    const std::string launcher = kLauncher;
    return "找不到游戏。请打开启动器（" + launcher + "），在「安装」页安装游戏。\n\n"
           "The game was not found (" + path + ": " + err + ").\n\n"
           "Install it with the launcher (" + launcher + ", Install page), or give the folder with the "
           "game's files on the command line.";
}

const wchar_t *const kDoa1Paths[] = {L"game_dou\\Doa1.xbe"};
const wchar_t *const kDoa2Paths[] = {L"game_dou\\DOA2.xbe"};
const wchar_t *const kDoa3Paths[] = {L"game_doa3\\default.xbe"};
const wchar_t *const kDoaxPaths[] = {L"game_doax\\default.xbe"};

const StubProgram kPrograms[] = {
    {4, "Dead or Alive 1 Ultimate.exe", 0, L"game_dou", "doa1u", L"dou", kDoa1Paths, std::size(kDoa1Paths), doa_not_found, nullptr, L"Doa1.xbe", L"savedata", L"dou"},
    {5, "Dead or Alive 2 Ultimate.exe", 0, L"game_dou", "doa2u", L"dou", kDoa2Paths, std::size(kDoa2Paths), doa_not_found, nullptr, L"DOA2.xbe", L"savedata", L"dou"},
    {6, "Dead or Alive 3.exe", 0, L"game_doa3", "doa3", L"doa3", kDoa3Paths, std::size(kDoa3Paths), doa_not_found, nullptr, L"default.xbe", L"savedata", L"doa3"},
    {7, "Dead or Alive Xtreme Beach Volleyball.exe", 0, L"game_doax", "doax", L"doax", kDoaxPaths, std::size(kDoaxPaths), doa_not_found, nullptr,
     L"default.xbe", L"savedata", L"doax"},
};

} // namespace

StubPrograms doa_programs() { return {kPrograms, std::size(kPrograms)}; }
