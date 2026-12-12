#include "migrate.h"

#include "app.h"

#include <shlobj.h>

namespace launcher {
namespace migrate {

namespace {

// A path from the old folder's launcher.ini: relative ones are from that folder
std::wstring from_dir(const std::wstring &dir, const std::wstring &p)
{
    return p.size() > 1 && (p[1] == L':' || p[0] == L'\\') ? p : dir + L"\\" + p;
}

std::wstring old_ini(const std::wstring &dir, const wchar_t *key)
{
    wchar_t v[1024] = L"";
    GetPrivateProfileStringW(L"launcher", key, L"", v, 1024, (dir + L"\\launcher.ini").c_str());
    return v;
}

bool read_bytes(const std::wstring &path, std::vector<char> *out)
{
    FILE *f = _wfopen(path.c_str(), L"rb");
    if (!f) return false;
    char b[4096];
    size_t n;
    out->clear();
    while ((n = fread(b, 1, sizeof b, f)) > 0) out->insert(out->end(), b, b + n);
    fclose(f);
    return true;
}

// A console in a save folder: there, registered (online_registered.txt: "serial = " and the EEPROM's 12 digits at
// 0x34, the loader's registered_here), and its gamertags when the game program can tell (--online-check)
Console console_in(const std::wstring &hdd)
{
    Console c;
    std::vector<char> ee, reg;
    c.have = read_bytes(hdd + L"\\online_eeprom.bin", &ee) && ee.size() >= 0x40 && exists(hdd + L"\\online_accounts.bin");
    if (!c.have) return c;
    c.registered = read_bytes(hdd + L"\\online_registered.txt", &reg) && reg.size() >= 21 && !memcmp(reg.data(), "serial = ", 9) &&
                   !memcmp(reg.data() + 9, ee.data() + 0x34, 12);
    if (exists(game_exe())) {
        auto r = online_tool(L"--online-check", L"migrate_check.txt", 10000, hdd);
        if (r.count("local") && r["local"][0] == "ok") c.accounts = r.count("local_account") ? (int)r["local_account"].size() : 0;
    }
    return c;
}

// Copies a folder (with what is in it) into `into`, keeping its name
bool copy_folder(const std::wstring &from, const std::wstring &into)
{
    SHCreateDirectoryExW(nullptr, into.c_str(), nullptr);
    std::wstring f = from, t = into;
    f.push_back(L'\0'); // SHFileOperation's lists end with two nulls
    t.push_back(L'\0');
    SHFILEOPSTRUCTW op = {};
    op.wFunc = FO_COPY;
    op.pFrom = f.c_str();
    op.pTo = t.c_str();
    op.fFlags = FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR | FOF_NOERRORUI | FOF_SILENT;
    return SHFileOperationW(&op) == 0 && !op.fAnyOperationsAborted;
}

std::vector<std::wstring> subfolders(const std::wstring &dir)
{
    std::vector<std::wstring> out;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return out;
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && wcscmp(fd.cFileName, L".") && wcscmp(fd.cFileName, L".."))
            out.push_back(fd.cFileName);
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return out;
}

// A game's backups folder (relative to the package; save_actions.cpp backup_root for the shown game)
std::wstring backups_of(int m, const std::wstring &title)
{
    return kGames[m].backups ? std::wstring(kGames[m].backups) : L"savedata_backups\\" + title;
}

// The titles a game's saves are kept under (Dead or Alive 3's European disc has its own: games.cpp saves_title)
std::vector<std::wstring> titles_of(int m)
{
    std::vector<std::wstring> t = {kGames[m].title_id};
    if (!wcscmp(kGames[m].key, L"doa3")) t.push_back(L"4D53002D");
    return t;
}

const wchar_t *const kConsoleFiles[] = {L"online_eeprom.bin", L"online_accounts.bin", L"online_registered.txt"};

std::wstring console_words(const Console &c)
{
    std::wstring s = S(c.registered ? Str::ConsoleRegistered : Str::ConsoleNotRegistered);
    if (c.accounts >= 0) {
        wchar_t b[64];
        swprintf(b, 64, S(Str::ConsoleAccounts), c.accounts);
        s += b;
    }
    return s;
}

std::wstring join(const std::vector<std::wstring> &v)
{
    std::wstring s;
    for (const std::wstring &x : v) s += (s.empty() ? L"" : S(Str::ListComma)) + x;
    return s;
}

// Windows' graphics preference for a program (Settings > Display > Graphics: "GpuPreference=n;"), kept by its path
const wchar_t kGpuKey[] = L"Software\\Microsoft\\DirectX\\UserGpuPreferences";
std::wstring gpu_pref(const std::wstring &exe)
{
    wchar_t v[128] = L"";
    DWORD size = sizeof v - sizeof(wchar_t), type = 0;
    if (RegGetValueW(HKEY_CURRENT_USER, kGpuKey, exe.c_str(), RRF_RT_REG_SZ, &type, v, &size)) return L"";
    return v;
}

} // namespace

bool scan(const std::wstring &dir_in, Plan *p, std::wstring *why)
{
    *p = Plan();
    std::wstring dir = dir_in;
    while (dir.size() > 3 && (dir.back() == L'\\' || dir.back() == L'/')) dir.pop_back();
    p->dir = dir;
    if (!_wcsicmp(dir.c_str(), g.dir.c_str())) return *why = S(Str::MigrateSame), false;
    for (int m = 0; m < kGameCount; m++)
        if (exists(dir + L"\\" + kGames[m].exe)) p->series[kGames[m].series] = true;
    if (!p->series[0] && !p->series[1]) return *why = S(Str::MigrateNotPort), false;
    auto in_series = [&](int m) { return p->series[kGames[m].series]; };

    // settings: hayabusa.ini, or an older Ninja Gaiden port's black.ini
    for (const wchar_t *name : {kSettingsFile, L"black.ini"})
        if (p->settings.empty() && exists(dir + L"\\" + name)) p->settings = dir + L"\\" + name;
    if (!p->settings.empty()) {
        hini::File f;
        hini::load(p->settings, &f);
        for (const std::string &l : hini::lines(f)) p->setting_lines += !hini::key_of(l).empty();
    }

    // saves and backups, per title (1 and 2 Ultimate share one)
    std::wstring hdd = old_ini(dir, L"hdd");
    p->hdd = hdd.empty() ? dir + L"\\savedata" : from_dir(dir, hdd);
    if (!_wcsicmp(p->hdd.c_str(), save_hdd().c_str())) return *why = S(Str::MigrateSame), false;
    std::vector<std::wstring> seen, seen_backups;
    for (int m = 0; m < kGameCount; m++) {
        if (!in_series(m)) continue;
        for (const std::wstring &t : titles_of(m)) {
            if (std::find(seen.begin(), seen.end(), t) != seen.end()) continue;
            seen.push_back(t);
            saves::set_title(t, kGames[m].tdata_saves);
            if (saves::has_saves(saves::our_root(p->hdd))) p->saves.push_back({m, t});
            const std::wstring b = backups_of(m, t);
            if (std::find(seen_backups.begin(), seen_backups.end(), b) != seen_backups.end()) continue;
            seen_backups.push_back(b);
            for (const std::wstring &sub : subfolders(dir + L"\\" + b))
                if (!exists(g.dir + L"\\" + b + L"\\" + sub)) p->backups.push_back(b + L"\\" + sub);
        }
    }
    saves::set_title(saves_title(), game().tdata_saves); // the shown game's again

    // games installed there and not here (one launcher.ini key may serve two games: 1 and 2 Ultimate)
    std::vector<std::wstring> keys;
    for (int m = 0; m < kGameCount; m++) {
        const GameInfo &gi = kGames[m];
        if (!in_series(m) || exists(game_path(m)) || std::find(keys.begin(), keys.end(), gi.folder_key) != keys.end()) continue;
        const std::wstring v = old_ini(dir, gi.folder_key);
        std::wstring xbe = v.empty() ? dir + L"\\" + gi.folder + L"\\" + gi.xbe : gi.key_holds_folder ? from_dir(dir, v) + L"\\" + gi.xbe : from_dir(dir, v);
        if (!exists(xbe)) continue;
        keys.push_back(gi.folder_key);
        p->games.push_back({m, gi.key_holds_folder ? xbe.substr(0, xbe.size() - wcslen(gi.xbe) - 1) : xbe});
    }

    // the graphics preference: each game's old program's (Ninja Gaiden Black's oldest package: "Ninja Gaiden Black Any.exe")
    for (int m = 0; m < kGameCount; m++) {
        if (!in_series(m) || !gpu_pref(game_exe_of(m)).empty()) continue;
        std::wstring v = gpu_pref(dir + L"\\" + kGames[m].exe);
        if (v.empty() && m == kBlack) v = gpu_pref(dir + L"\\Ninja Gaiden Black Any.exe");
        if (!v.empty()) p->gpu.push_back({m, v});
    }

    // the online console
    p->old_console = console_in(p->hdd);
    p->here_console = console_in(save_hdd());
    if (p->old_console.have && p->here_console.have) {
        std::vector<char> a, b;
        read_bytes(p->hdd + L"\\online_eeprom.bin", &a);
        read_bytes(save_hdd() + L"\\online_eeprom.bin", &b);
        p->consoles = a == b ? Consoles::Same : Consoles::Both;
    } else {
        p->consoles = p->old_console.have ? Consoles::OnlyOld : p->here_console.have ? Consoles::OnlyHere : Consoles::None;
    }
    if (p->consoles == Consoles::Both) { // registered, then more accounts, then Ninja Gaiden's (the user, 2026-12-12)
        const Console &o = p->old_console, &h = p->here_console;
        if (o.registered != h.registered) p->keep_old = o.registered;
        else if (o.accounts >= 0 && h.accounts >= 0 && o.accounts != h.accounts) p->keep_old = o.accounts > h.accounts;
        else p->keep_old = p->series[kSeriesNg];
    }
    if (!p->setting_lines && p->saves.empty() && p->backups.empty() && p->games.empty() && p->gpu.empty() && p->consoles != Consoles::OnlyOld &&
        p->consoles != Consoles::Both)
        return *why = S(Str::MigrateNothing), false;
    return true;
}

std::wstring describe(const Plan &p)
{
    std::wstring s;
    wchar_t b[1024];
    auto line = [&](Str fmt, const std::wstring &a) {
        swprintf(b, 1024, S(fmt), a.c_str());
        s += b;
        s += L"\n";
    };
    line(Str::MigrateFrom, p.dir);
    if (p.setting_lines) {
        std::vector<std::wstring> series;
        for (int i = 0; i < kSeriesCount; i++)
            if (p.series[i]) series.push_back(S(kSeries[i].tab));
        line(Str::MigrateSettings, join(series));
    }
    if (!p.saves.empty()) {
        std::vector<std::wstring> names;
        for (const auto &t : p.saves) names.push_back(S(kGames[t.first].name));
        line(Str::MigrateSaves, join(names));
    }
    if (!p.backups.empty()) line(Str::MigrateBackups, std::to_wstring(p.backups.size()));
    if (!p.games.empty()) {
        std::vector<std::wstring> names;
        for (const auto &t : p.games) // every game in that folder (1 and 2 Ultimate share one)
            for (int m = 0; m < kGameCount; m++)
                if (!wcscmp(kGames[m].folder_key, kGames[t.first].folder_key)) names.push_back(S(kGames[m].name));
        line(Str::MigrateGames, join(names));
    }
    if (!p.gpu.empty()) {
        std::vector<std::wstring> names;
        for (const auto &t : p.gpu) names.push_back(S(kGames[t.first].name));
        line(Str::MigrateGpu, join(names));
    }
    if (p.consoles == Consoles::OnlyOld) line(Str::MigrateConsoleCopy, console_words(p.old_console));
    if (p.consoles == Consoles::Same) line(Str::MigrateConsoleSame, L"");
    if (p.consoles == Consoles::Both) line(Str::MigrateConsoleBoth, L"");
    s += S(Str::MigrateUntouched);
    if (unsaved()) s += S(Str::MigrateUnsaved);
    return s;
}

// The console choice's two rows (the confirmation's control)
std::wstring console_choice(const Plan &p, bool old)
{
    wchar_t b[256];
    swprintf(b, 256, S(old ? Str::MigrateKeepOld : Str::MigrateKeepHere), console_words(old ? p.old_console : p.here_console).c_str());
    return b;
}

bool apply(const Plan &p, std::wstring *report)
{
    std::vector<std::wstring> done, failed;
    if (unsaved()) save_settings(); // the page's changes first: the old values go over what is saved

    // settings: each game of its series takes the lines that apply to it; a shared key only where there is none here
    if (!p.settings.empty()) {
        hini::File old, now;
        bool ok = hini::load(p.settings, &old);
        if (!hini::load(settings_path(), &now)) now.head = hini::new_head();
        for (int m = 0; ok && m < kGameCount; m++) {
            if (!p.series[kGames[m].series]) continue;
            const char *s = kGames[m].section;
            for (const std::string &l : hini::lines_for(old, s)) {
                const std::string k = hini::key_of(l);
                if (k.empty()) continue;
                if (hini::is_global(k) ? hini::get(now, s, k).empty() : hini::applies(s, k, hini::value_of(l))) hini::set_line(now, s, k, l);
            }
        }
        (ok && hini::save(settings_path(), now) ? done : failed).push_back(S(Str::MigratedSettings));
    }

    // saves: this folder's moved into a backup, then the old folder's copied in
    bool saves_ok = true;
    for (const auto &t : p.saves) {
        saves::set_title(t.second, kGames[t.first].tdata_saves);
        std::wstring made, err;
        saves_ok = saves::replace(saves::our_root(p.hdd), saves::our_root(save_hdd()), g.dir + L"\\" + backups_of(t.first, t.second),
                                  L"before-migrate", &made, &err) && saves_ok;
    }
    saves::set_title(saves_title(), game().tdata_saves);
    if (!p.saves.empty()) (saves_ok ? done : failed).push_back(S(Str::MigratedSaves));
    bool backups_ok = true;
    for (const std::wstring &b : p.backups) {
        const std::wstring to = g.dir + L"\\" + b.substr(0, b.rfind(L'\\'));
        backups_ok = copy_folder(p.dir + L"\\" + b, to) && backups_ok;
    }
    if (!p.backups.empty()) (backups_ok ? done : failed).push_back(S(Str::MigratedBackups));

    // games: launcher.ini points at them; the shown game, when it is one of them, is read again (its Play button, the
    // install folder), as choosing a game does
    for (const auto &t : p.games) {
        ini_set(kGames[t.first].folder_key, t.second);
        if (!wcscmp(kGames[t.first].folder_key, game().folder_key)) {
            g.game = saved_game();
            set_dest(folder_of(g.game));
        }
    }
    if (!p.games.empty()) done.push_back(S(Str::MigratedGames));

    // the graphics preference: by the program's path, so the old folder's does not hold for this one's
    if (!p.gpu.empty()) {
        bool ok = true;
        for (const auto &t : p.gpu)
            ok = !RegSetKeyValueW(HKEY_CURRENT_USER, kGpuKey, game_exe_of(t.first).c_str(), REG_SZ, t.second.c_str(),
                                  (DWORD)((t.second.size() + 1) * sizeof(wchar_t))) && ok;
        (ok ? done : failed).push_back(S(Str::MigratedGpu));
    }

    // the online console: the old one copied in (when none is here, or the player kept it over this one: this one's
    // files moved into savedata\online_console_before_migrate first); the dashboard when there is none here
    const std::wstring hdd = save_hdd();
    if (p.consoles == Consoles::OnlyOld || (p.consoles == Consoles::Both && p.keep_old)) {
        bool ok = true;
        SHCreateDirectoryExW(nullptr, hdd.c_str(), nullptr);
        if (p.consoles == Consoles::Both) {
            const std::wstring keep = hdd + L"\\online_console_before_migrate";
            SHCreateDirectoryExW(nullptr, keep.c_str(), nullptr);
            for (const wchar_t *f : kConsoleFiles)
                if (exists(hdd + L"\\" + f))
                    ok = MoveFileExW((hdd + L"\\" + f).c_str(), (keep + L"\\" + f).c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED) && ok;
        }
        for (const wchar_t *f : kConsoleFiles)
            if (ok && exists(p.hdd + L"\\" + f)) ok = CopyFileW((p.hdd + L"\\" + f).c_str(), (hdd + L"\\" + f).c_str(), FALSE) != 0;
        if (ok && !exists(hdd + L"\\Partition2\\xodash\\xonlinedash.xbe") && exists(p.hdd + L"\\Partition2\\xodash\\xonlinedash.xbe"))
            for (const wchar_t *f : {L"xodash", L"fonts", L"Audio", L"xboxdash.xbe"})
                if (exists(p.hdd + L"\\Partition2\\" + f)) ok = copy_folder(p.hdd + L"\\Partition2\\" + f, hdd + L"\\Partition2") && ok;
        (ok ? done : failed).push_back(S(Str::MigratedConsole));
    }

    g.online_for.clear(); // look again: the console, the saves, the games
    g.saves_read = false;
    g.dlc_read = false;
    g.checked_game.clear(); // the game's folder may be the same path as before, with a game in it now
    check_game();
    wchar_t b[1024];
    if (failed.empty()) swprintf(b, 1024, S(Str::MigrateDone), join(done).c_str());
    else swprintf(b, 1024, S(Str::MigrateFailed), join(failed).c_str());
    *report = b;
    return failed.empty();
}

} // namespace migrate
} // namespace launcher
