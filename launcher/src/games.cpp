#include "games.h"
#include "app.h"

namespace launcher {

// Dead or Alive's shapes: 16:9 and 4:3 (hayabusa.ini widescreen; its loader keeps aspect 16:9: docs/07 of its port)
const int kAspectsDoa[2] = {0, 3};

const SeriesInfo kSeries[kSeriesCount] = {
    {L"\x5FCD\x8005\x9F99\x5251\x4F20", L"NINJA GAIDEN", 26, Str::SeriesNg, L"last_ng", kBlack},
    {nullptr, L"DEAD OR ALIVE", 25, Str::SeriesDoa, L"last_doa", kDoa2}, // 2 Ultimate first, as its launcher had it
};

// Ninja Gaiden's launcher.ini keys hold the default.xbe's path (game, game_ng04), Dead or Alive's the folder (game_dou,
// game_doa3, game_doax): each as its launcher wrote them, so an older launcher.ini keeps working.
const GameInfo kGames[kGameCount] = {
    {kSeriesNg, L"black", "black", L"Ninja Gaiden Black.exe", L"game", false, L"game", L"default.xbe", L"5443000d",
     L"savedata_backups", kLogFile, L"NINJA GAIDEN BLACK", L"NINJA GAIDEN BLACK  \x00B7  NATIVE PC PORT", Str::ModuleBlack,
     Str::GameNameBlack, Str::Title, Str::Subtitle, Str::GameIsBlack, Str::HelpFromImage, IDR_HERO, 450, Extra::None, kAspectShown, kAspectCount, Str::AspectSoon, true, true, false, L"system.dat save*.dat", false, true, false, false,
     true, true},
    {kSeriesNg, L"ng04", "ng04", L"Ninja Gaiden.exe", L"game_ng04", false, L"game_ng04", L"default.xbe", L"54430003",
     L"savedata_backups_ng2004", kLogFile, L"NINJA GAIDEN", L"NINJA GAIDEN  \x00B7  NATIVE PC PORT", Str::ModuleNg04,
     Str::GameNameNg04, Str::TitleNg04, Str::SubtitleNg04, Str::GameIsNg04, Str::HelpFromImageNg04, IDR_HERO_NG04, 450,
     Extra::HurricanePacks, kAspectShown, kAspectCount, Str::AspectSoon, true, true, false, L"system.dat save*.dat", false, true, false, false,
     false, false},
    {kSeriesDoa, L"doa1", "doa1u", L"Dead or Alive 1 Ultimate.exe", L"game_dou", true, L"game_dou", L"Doa1.xbe", L"54430006",
     nullptr, L"doa1.log", L"1 ULTIMATE", L"DEAD OR ALIVE ULTIMATE  \x00B7  NATIVE PC PORT", Str::TabDoa1, Str::NameDoa1,
     Str::NameDoa1, Str::SubDoa1, Str::GameIsDoaU, Str::HelpFromImage, IDR_HERO_DOA1, 506, Extra::TitleUpdate, kAspectsDoa, 2, Str::AspectNote, false, false, true, nullptr, true, true, true, true,
     false, false},
    {kSeriesDoa, L"doa2", "doa2u", L"Dead or Alive 2 Ultimate.exe", L"game_dou", true, L"game_dou", L"DOA2.xbe", L"54430006",
     nullptr, L"doa2.log", L"2 ULTIMATE", L"DEAD OR ALIVE ULTIMATE  \x00B7  NATIVE PC PORT", Str::TabDoa2, Str::NameDoa2,
     Str::NameDoa2, Str::SubDoa2, Str::GameIsDoaU, Str::HelpFromImage, IDR_HERO_DOA2, 506, Extra::TitleUpdate, kAspectsDoa, 2, Str::AspectNote, false, false, true, L"ups.dat", true, true, true, true,
     false, false},
    {kSeriesDoa, L"doa3", "doa3", L"Dead or Alive 3.exe", L"game_doa3", true, L"game_doa3", L"default.xbe", L"54430001",
     nullptr, L"doa3.log", L"3", L"DEAD OR ALIVE 3  \x00B7  NATIVE PC PORT", Str::TabDoa3, Str::NameDoa3, Str::NameDoa3,
     Str::SubDoa3, Str::GameIsDoa3, Str::HelpFromImage, IDR_HERO_DOA3, 506, Extra::None, kAspectsDoa, 2, Str::AspectNote, false, false, true, nullptr, true, false, false, false,
     false, false},
    {kSeriesDoa, L"doax", "doax", L"Dead or Alive Xtreme Beach Volleyball.exe", L"game_doax", true, L"game_doax",
     L"default.xbe", L"54430007", nullptr, L"doax.log", L"XTREME", L"DEAD OR ALIVE XTREME  \x00B7  NATIVE PC PORT",
     Str::TabDoax, Str::NameDoax, Str::NameDoax, Str::SubDoax, Str::GameIsDoax, Str::HelpFromImage, IDR_HERO_DOAX, 506,
     Extra::None, kAspectsDoa, 2, Str::AspectNote, false, false, true, L"doaxuser.dat", true, false, false, false,
     false, false},
};

const GameInfo &game() { return kGames[g.module]; }
const SeriesInfo &series() { return kSeries[game().series]; }

int game_by_key(const wchar_t *key)
{
    for (int i = 0; i < kGameCount; i++)
        if (!wcscmp(key, kGames[i].key)) return i;
    return kBlack;
}

unsigned games_of(install::Edition e)
{
    using install::Edition;
    switch (e) {
    case Edition::None: return 0;
    case Edition::Ng04:
    case Edition::Ng04Europe:
    case Edition::Ng04JpDemo: return 1u << kNg04;
    case Edition::Ultimate: return 1u << kDoa1 | 1u << kDoa2;
    case Edition::Doa3:
    case Edition::Doa3Europe:
    case Edition::Doa3Japan:
    case Edition::Doa3Asia: return 1u << kDoa3;
    case Edition::Xtreme: return 1u << kDoax;
    default: return 1u << kBlack; // Black's editions
    }
}

int first_game(unsigned games)
{
    for (int i = 0; i < kGameCount; i++)
        if (games & 1u << i) return i;
    return kBlack;
}

int game_for(unsigned games)
{
    if (games & 1u << g.module) return g.module;
    const int first = first_game(games);
    const GameId s = kSeries[kGames[first].series].first;
    return games & 1u << s ? s : first; // Ultimate's disc: 2 Ultimate, as its launcher
}

// Dead or Alive 3's European disc keeps its saves under a title of its own (its launcher's game_title)
std::wstring saves_title() { return g.game_edition == install::Edition::Doa3Europe ? L"4D53002D" : game().title_id; }

} // namespace launcher
