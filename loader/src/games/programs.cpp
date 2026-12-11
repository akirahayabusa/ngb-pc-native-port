// Every game's programs (games.h StubProgram): looked up by the stub's NGB_GAME and by a game's title ID. A game adds
// its list here; the numbers (NGB_GAME) and title IDs are each one game's only.
#include "games/games.h"

#include <initializer_list>
#include <wchar.h>

namespace {

std::initializer_list<StubPrograms (*)()> lists()
{
    static const std::initializer_list<StubPrograms (*)()> all = {ninja_gaiden_programs, doa_programs};
    return all;
}

} // namespace

const StubProgram *stub_program(int id)
{
    for (StubPrograms (*list)() : lists())
        for (const StubProgram *p = list().data, *end = p + list().count; p != end; p++)
            if (p->id == id) return p;
    return nullptr;
}

const StubProgram *stub_program_for_title(uint32_t title_id)
{
    if (!title_id) return nullptr;
    for (StubPrograms (*list)() : lists())
        for (const StubProgram *p = list().data, *end = p + list().count; p != end; p++)
            if (p->title_id == title_id) return p;
    return nullptr;
}

// Only programs under the same launcher.ini key start each other: that key is one folder, one disc (Dead or Alive
// Ultimate's game_dou holds Doa1.xbe and DOA2.xbe). Their file names differ in case on the disc, so case is ignored.
const StubProgram *stub_program_for_xbe(const StubProgram *self, const wchar_t *xbe)
{
    if (!self || !self->xbe || !self->ini_key || !xbe) return nullptr;
    for (StubPrograms (*list)() : lists())
        for (const StubProgram *p = list().data, *end = p + list().count; p != end; p++)
            if (p->xbe && p->ini_key && !_wcsicmp(p->ini_key, self->ini_key) && !_wcsicmp(p->xbe, xbe)) return p;
    return nullptr;
}
