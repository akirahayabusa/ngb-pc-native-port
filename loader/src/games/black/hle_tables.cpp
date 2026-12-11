// BLACK's HLE tables (d3d/dispatch.h, docs/35 §5b): its library functions (tools/gen_section_table.py from black-pc's
// notes/functions.csv), its entries (the rows in games/black/*_table.inc, written by hand) and its D3D data layout.
#include "games/games.h"

#include "d3d/dispatch.h"

namespace xd3d {

namespace {

#define H(addr, fn, params, ret) {addr, #fn, #fn, params, ret}
#define HN(addr, name, fn, params, ret) {addr, name, #fn, params, ret}
#define NATIVE(addr, name) {addr, name, nullptr, "", false}

const HleEntry kDevice[] = {
#include "games/black/device_table.inc"
};
const HleEntry kResources[] = {
#include "games/black/resources_table.inc"
};
const HleEntry kDraw[] = {
#include "games/black/draw_table.inc"
};
const HleEntry kDsound[] = {
#include "games/black/dsound_table.inc"
};
const HleEntry kInput[] = {
#include "games/black/input_table.inc"
};

#undef H
#undef HN
#undef NATIVE

const LibFunc kD3D[] = {
#include "games/black/d3d_functions.inc"
};
const LibFunc kDSound[] = {
#include "games/black/dsound_functions.inc"
};
const LibFunc kXpp[] = {
#include "games/black/xpp_functions.inc"
};

// The D3D8LTCG 5849 data of BLACK's build (xd3d.h DataLayout; XbSymbolDatabase)
constexpr DataLayout kLayoutBlack = {0x0027BFF8, 0x00279B50, 0x0027CEB0, 0x0027C008, 0x00279948, 0x00279758, 0x0027C000, 0x0027C2A8};

} // namespace

} // namespace xd3d

void register_black_hle()
{
    using namespace xd3d;
    hle_register({"BLACK", kLayoutBlack, {hle_span(kD3D), hle_span(kDSound), hle_span(kXpp)},
                  {hle_span(kDevice), hle_span(kResources), hle_span(kDraw), hle_span(kDsound), hle_span(kInput)}});
}
