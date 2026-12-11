// The launcher's text in Simplified Chinese and English.
#pragma once

enum class Lang { Zh, En };
extern Lang g_lang;
// Dead or Alive's wording (strings_doa.inc) where it words a text otherwise: set while a Dead or Alive game is shown
extern bool g_text_doa;

enum class Str {
#define X(name, zh, en) name,
#include "strings.inc"
#undef X
    Count
};

const wchar_t *S(Str s);
