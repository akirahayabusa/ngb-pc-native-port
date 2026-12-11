// A game's own values on the command line (games.h game_option): --game-option name=value. The programs a game starts
// (XLaunchNewImage, kernel/k_misc.cpp relaunch) get the command line it was given, so they keep its values: Dead or
// Alive Ultimate's disc in the drive stays that of the game the player started.
#include "games/games.h"

#include "common.h"

namespace {

bool is_option(const std::wstring &option, const std::wstring &name)
{
    return option.size() > name.size() && option.compare(0, name.size(), name) == 0 && option[name.size()] == L'=';
}

} // namespace

bool game_option(const char *name, std::wstring &value)
{
    const std::wstring n = widen(name);
    for (const std::wstring &o : g_cfg.game_options)
        if (is_option(o, n)) {
            value = o.substr(n.size() + 1);
            return true;
        }
    return false;
}

void game_option_set(const char *name, const std::wstring &value)
{
    const std::wstring n = widen(name), option = n + L"=" + value;
    for (std::wstring &o : g_cfg.game_options)
        if (is_option(o, n)) {
            for (size_t i = 0; i + 1 < g_cfg.args.size(); i++)
                if (g_cfg.args[i] == L"--game-option" && g_cfg.args[i + 1] == o) g_cfg.args[i + 1] = option;
            o = option;
            return;
        }
    g_cfg.game_options.push_back(option);
    g_cfg.args.push_back(L"--game-option"); // after the XBE: relaunch replaces the XBE by its index (g_cfg.xbe_arg)
    g_cfg.args.push_back(option);
}
