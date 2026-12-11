#include "strings.h"

Lang g_lang = Lang::Zh;

namespace {

struct Pair {
    const wchar_t *zh, *en;
};

const Pair kText[(int)Str::Count] = {
#define X(name, zh, en) {zh, en},
#include "strings.inc"
#undef X
};

const struct {
    Str name;
    Pair text;
} kDoaText[] = {
#define X(name, zh, en) {Str::name, {zh, en}},
#include "strings_doa.inc"
#undef X
};

// Each text's wording while a Dead or Alive game is shown: its own where strings_doa.inc has one
struct DoaTable {
    const Pair *text[(int)Str::Count];
    DoaTable()
    {
        for (int i = 0; i < (int)Str::Count; i++) text[i] = &kText[i];
        for (const auto &v : kDoaText) text[(int)v.name] = &v.text;
    }
};
const DoaTable kDoa;

} // namespace

bool g_text_doa = false;

const wchar_t *S(Str s)
{
    const Pair &p = g_text_doa ? *kDoa.text[(int)s] : kText[(int)s];
    return g_lang == Lang::Zh ? p.zh : p.en;
}
