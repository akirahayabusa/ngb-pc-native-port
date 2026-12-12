// From an older folder (docs/37 §10): a Ninja Gaiden 3.x or Dead or Alive 1.x port's folder, or an earlier package
// of this one, carried into this package. Asked for at any time (the Install and Online pages' card), shown first as a
// plan, then done; the old folder is only read.
//   - settings: its hayabusa.ini (or black.ini) for each game of its series, the lines that apply to that game (as the
//     first write of a file without sections shares them out); a shared key only where this file has none yet
//   - saves: each title's, over this folder's (which are moved into a backup first); backups not here yet
//   - games: not copied; launcher.ini points at the games installed there (only for games not installed here)
//   - the online console: copied when there is none here; when both have one, the player keeps one of them (the
//     default: the registered one, then the one with more accounts, then Ninja Gaiden's, the user 2026-12-12) and the
//     other's files go into a backup folder in the save folder
//   - Windows' graphics preference (power saving / high performance) of each game's old program, where this one's has none
//   - not the caches (the games build them again)
#pragma once

#include <string>
#include <utility>
#include <vector>

namespace launcher {
namespace migrate {

struct Console {
    bool have = false;       // online_eeprom.bin and online_accounts.bin there
    bool registered = false; // online_registered.txt names its serial number (the Setup Assistant's yes)
    int accounts = -1;       // gamertags (the game program's --online-check); -1 not known
};

enum class Consoles { None, OnlyHere, OnlyOld, Same, Both };

struct Plan {
    std::wstring dir;                // the old folder
    std::wstring settings;           // its settings file ("" none)
    std::wstring hdd;                // its save folder
    bool series[2] = {};             // whose games are there (Series: Ninja Gaiden, Dead or Alive)
    int setting_lines = 0;           // lines of settings in its file
    std::vector<std::pair<int, std::wstring>> saves;  // a game and its saves title, for each title with saves there
    std::vector<std::wstring> backups;                // backup folders not here yet (relative to the folders)
    std::vector<std::pair<int, std::wstring>> games;  // games not installed here, installed there: launcher.ini's value
    std::vector<std::pair<int, std::wstring>> gpu;    // a game and its old program's graphics preference (Windows', by
                                                      // the program's path), for games whose program here has none
    Consoles consoles = Consoles::None;
    Console old_console, here_console;
    bool keep_old = false;           // Both: the old folder's console is kept (the default rule; the player may change it)
};

// What the folder holds to carry over; false (and *why) when it is not a port's folder or is this one
bool scan(const std::wstring &dir, Plan *p, std::wstring *why);
// The plan in words, for the confirmation
std::wstring describe(const Plan &p);
// Carries it over; *report says what was done (and what failed)
bool apply(const Plan &p, std::wstring *report);
// The console choice's words (here: false, the old folder's: true)
std::wstring console_choice(const Plan &p, bool old);

} // namespace migrate
} // namespace launcher
