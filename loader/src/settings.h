// Port settings remembered between launches (hayabusa.ini next to black.exe): what PC SETTINGS
// change. Command-line flags win over the file for that session. Test runs (--background) neither read nor
// write it.
#pragma once

#include <cstdio>
#include <string>

// hayabusa.ini lines a game's own code keeps (BLACK's key bindings): read with the file, written back with it. Registered
// by that code at static initialisation (settings_add_lines), so the file keeps them whichever program runs.
struct IniLines {
    bool (*read)(const char *key, const char *value); // false: not one of its lines
    void (*write)(FILE *f);
};
bool settings_add_lines(const IniLines &lines); // returns true, for a static initialiser

void settings_mark_cli(const char *key); // a command-line flag set this setting: the file must not override it
void settings_cli_set(const std::string &key_value); // --set key=value: a hayabusa.ini line from the command line (tests)
void settings_cli_flag(const char *key, const std::string &value); // a command-line setting (--fov 90): hayabusa.ini's line "key = value", applied after the file and before --set lines, the file not overriding it
void settings_load(const char *section); // after the command line, once the root folder is current; section: this
                                         // game's in hayabusa.ini (StubProgram::ini_section, shared/hayabusa_ini.h)
void settings_save();
void settings_dump(const std::wstring &path); // --dump-settings: every setting as hayabusa.ini lines, and the command line's keys
