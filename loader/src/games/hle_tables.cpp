// Every game's HLE tables registered (d3d/dispatch.h, docs/35 §5b): called once by install_d3d_hooks.
#include "games/games.h"

namespace xd3d {
void hle_impls_ngb(); // games/ngb/d3d_ngb.cpp: the XDK 5849 LTCG replacements its tables and the generated ones use
}

void register_game_hle()
{
    xd3d::hle_impls_ngb();
    register_black_hle();
    register_ngb_hle();
    register_ninja_gaiden_aux_hle();
    register_doa_hle();
}
