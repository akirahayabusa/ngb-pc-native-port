// Every game's programs (games.h StubProgram): looked up by the stub's NGB_GAME and by a game's title ID. A game adds
// its list here; the numbers (NGB_GAME) and title IDs are each one game's only.
#include "games/games.h"

#include <initializer_list>

namespace {

std::initializer_list<StubPrograms (*)()> lists()
{
    static const std::initializer_list<StubPrograms (*)()> all = {ninja_gaiden_programs};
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
