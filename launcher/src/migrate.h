// From an older folder (docs/37 §10): a Ninja Gaiden 3.x or Dead or Alive 1.x port's folder, or an earlier package
// of this one, carried into this package. Asked for at any time (the Install and Online pages' card), shown first as a
// plan, then done; the old folder is only read.
//   - settings: its hayabusa.ini (or black.ini) for each game of its series, the lines that apply to that game (as the
//     first write of a file without sections shares them out); a shared key only where this file has none yet
//   - saves: each title's, over this folder's (which are moved into a backup first); backups not here yet
//   - games: launcher.ini points at the games installed there (only for games not installed here); or, when the player
//     chooses so (the user 2026-12-12), they are moved into this folder's own game folders: on the same drive renamed at
//     once, else copied on a worker, checked (install::check_game), pointed at, and only then the old folder put in the
//     Recycle Bin; a game whose folder here is not empty, or that fails, stays where it is (and pointed at)
//   - the online console: copied when there is none here; when both have one, the player keeps one of them (the
//     default: the registered one, then the one with more accounts, then Ninja Gaiden's, the user 2026-12-12) and the
//     other's files go into a backup folder in the save folder
//   - Windows' graphics preference (power saving / high performance) of each game's old program, where this one's has none
//   - not the caches (the games build them again)
#pragma once

#include "install.h"
#include <cstdint>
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

// A game of the old folder that may move into this one (one per launcher.ini key: 1 and 2 Ultimate move together)
struct GameMove {
    int game = 0;            // kGames
    std::wstring from, to;   // its folder there; its default folder here (default_game_folder's)
    bool same_drive = false; // renamed at once; else copied (bytes), checked, then the old one into the Recycle Bin
    uint64_t bytes = 0;      // its files, when copied
    std::wstring blocked;    // why it cannot move (it stays where it is); "" it can
};
struct MoveResult {
    int game = 0;
    bool moved = false;
    std::wstring note; // why it stayed; or, moved, what is left to do (the old folder not put in the Recycle Bin)
};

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
    std::vector<GameMove> moves;    // for each of games: where it would move
    uint64_t move_bytes = 0;        // to copy (the moves to another drive), and free here (free_space)
    uint64_t move_free = 0;
    bool move = false;              // the player's choice: the games move here (default: they stay where they are)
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
// Whether the games can move: one of them can, and the copies fit
bool can_move(const Plan &p);
// The moves chosen (p.move): on the calling thread (a worker), progress into pr (cancel: a copy half made is removed,
// the game stays). Each game moved is pointed at in launcher.ini at once (before its old folder goes).
void move_games(const std::vector<GameMove> &moves, install::Progress &pr, std::vector<MoveResult> *out);
// The console choice's words (here: false, the old folder's: true)
std::wstring console_choice(const Plan &p, bool old);

} // namespace migrate
} // namespace launcher
