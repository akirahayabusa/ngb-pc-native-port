// The files the port keeps in its own folder, named once for the game programs and the launcher: the settings and the
// log. hayabusa.* since 2026-12-11 (the user: the runtime's name, hayabusa.dll, for all of them); black.ini / black.log
// before.
#pragma once

#include <windows.h>

#include <string>

inline constexpr const wchar_t *kSettingsFile = L"hayabusa.ini";
inline constexpr const wchar_t *kLogFile = L"hayabusa.log";
// The launcher (docs/37 §16, the user 2026-12-12; before: "Hayabusa OG Xbox Collection PC Launcher.exe" (never
// released), "Ninja Gaiden Black&2004 PC Launcher.exe", Dead or Alive's "Dead or Alive PC
// Launcher.exe"): the game programs name it when the game is not installed
inline constexpr const char *kLauncherFile = "XBOX OG NINJA x DOA PC Launcher.exe";

// An install from before 2026-12-11 updated in place: its black.ini becomes hayabusa.ini, so the player's settings stay,
// done by whichever of the game program and the launcher starts first. Nothing when hayabusa.ini is there already (then
// black.ini is left alone) or there is no black.ini.
inline void settings_file_carry_over(const std::wstring &dir)
{
    const std::wstring now = dir + L"\\" + kSettingsFile, before = dir + L"\\black.ini";
    if (GetFileAttributesW(now.c_str()) == INVALID_FILE_ATTRIBUTES && GetFileAttributesW(before.c_str()) != INVALID_FILE_ATTRIBUTES)
        MoveFileExW(before.c_str(), now.c_str(), 0);
}
