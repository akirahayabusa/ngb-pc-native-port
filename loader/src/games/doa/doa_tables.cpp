// Dead or Alive's HLE tables (tools/gen_aux_tables.py, its group: the DOA port project's work dir), one group per XBE
// name (BuildProfile::tables), data only (d3d/dispatch.h, docs/35 §5b).
#include "games/games.h"

#include "d3d/dispatch.h"

#include <cstring>

namespace xd3d {

namespace {

#include "games/doa/functions.inc"
const AuxLayout kAuxLayoutsDoa[] = {
#include "games/doa/layout.inc"
};
#include "games/doa/xdk_tables.inc" // the xdk layers' (oldxdk.*, x4928.*: found while the layer is on)
#include "games/doa/device_tables.inc"
#include "games/doa/resources_tables.inc"
#include "games/doa/draw_tables.inc"
#include "games/doa/dsound_tables.inc"
#include "games/doa/input_tables.inc"
#include "games/doa/ngbextra_tables.inc"

} // namespace

} // namespace xd3d

void register_doa_hle()
{
    using namespace xd3d;
    hle_register_generated(hle_span(kAuxFuncsDoa), hle_span(kAuxLayoutsDoa),
                           {hle_xdk_table_aux_doa, hle_device_table_aux_doa, hle_resource_table_aux_doa, hle_draw_table_aux_doa, hle_dsound_table_aux_doa,
                            hle_input_table_aux_doa, hle_ngb_extra_table_aux_doa});
}
