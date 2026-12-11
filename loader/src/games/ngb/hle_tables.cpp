// Ninja Gaiden Black's HLE tables (d3d/dispatch.h, docs/35 §5b), one group for every build of its main program but the
// European one (the addresses the port uses are the same in all, build_profile.h): its library functions
// (tools/gen_ngb_tables.py), its entries and its D3D data layout. The D3D8LTCG and DSOUND libraries are BLACK's XDK
// 5849 builds, so BLACK's replacements apply by name at x2.1's addresses and LTCG conventions (tools/gen_ngb_hle.py:
// games/ngb/*_table.inc); the rows below are the ones XbSymbolDatabase does not give.
#include "games/games.h"

#include "d3d/dispatch.h"

namespace xd3d {

namespace {

#define H(addr, fn, params, ret) {addr, #fn, #fn, params, ret}
#define HN(addr, name, fn, params, ret) {addr, name, #fn, params, ret}

const HleEntry kNgbDevice[] = {
#include "games/ngb/device_table.inc"
};

// The generated entries plus the functions XbSymbolDatabase does not name here, identified by their neighbours and sizes
// against BLACK's D3D section (docs/02 §2, docs/04):
//   0x3CEAB0 (564 bytes, after Get2DSurfaceDesc) = BLACK 0x26D6D0 D3D_GetLevelInfo, 8 stack arguments (ret 0x20);
//   0x3CA170 (106 bytes) = BLACK 0x269AC0 D3D_CreateSurfaceHeader (eax = data, edi = parent, format, size on the stack);
//   0x3C8580 (70 bytes, calls the two above) = BLACK 0x26C780 D3DTexture_GetSurfaceLevel2 (eax = texture, level on the stack).
const HleEntry kNgbResources[] = {
#include "games/ngb/resources_table.inc"
    {0x003ceab0u, "D3D_GetLevelInfo", "D3D_GetLevelInfo", "s s s s s s s s", false},
    {0x003ca170u, "D3D_CreateSurfaceHeader", "D3D_CreateSurfaceHeader", "eax edi s s", true},
    {0x003c8580u, "D3DTexture_GetSurfaceLevel2", "D3DTexture_GetSurfaceLevel2", "eax s", true},
    // XbSymbolDatabase names it Get2DSurfaceDesc here (edi = pixel container, ebx = level, esi = desc), as in BLACK.
    {0x003cea10u, "Get2DSurfaceDesc", "D3D_Get2DSurfaceDesc", "edi ebx esi", false},
};

const HleEntry kNgbDraw[] = {
#include "games/ngb/draw_table.inc"
};

// The generated entries plus DSOUND methods XbSymbolDatabase does not name here; 0x37A942 is the IDirectSound method the
// library implements as `xor eax, eax; ret 0xC` (audio/dsound.cpp IDirectSound_Stub3).
const HleEntry kNgbDsound[] = {
#include "games/ngb/dsound_table.inc"
#include "games/ngb/dsound_rows.inc"
};

// The entry points its code calls (docs/02 §2; 0x3DA5D4 is XAPI's `jmp XInitDevices` thunk, the body 0x3D996F is what
// XbSymbolDatabase names). All stdcall with stack parameters (XbSymbolDatabase).
const HleEntry kNgbInput[] = {
#include "games/ngb/input_table.inc"
};

const HleEntry kNgbExtra[] = {
#include "games/ngb/extra_table.inc"
};

#undef H
#undef HN

const LibFunc kNgbD3D[] = {
#include "games/ngb/d3d_functions.inc"
};
const LibFunc kNgbDSound[] = {
#include "games/ngb/dsound_functions.inc"
};
const LibFunc kNgbXpp[] = {
#include "games/ngb/xpp_functions.inc"
};

} // namespace

// The D3D8LTCG 5849 data of x2.1's build (xd3d.h DataLayout); tools/gen_aux_tables.py carries it over to the builds of
// the same libraries by code matching.
constexpr DataLayout kLayoutNgb = {0x003D83C8, 0x003D5F20, 0x003D9588, 0x003D83D8, 0x003D5D10, 0x003D93A8, 0x003D83D0, 0x003D8678};

} // namespace xd3d

void register_ngb_hle()
{
    using namespace xd3d;
    hle_register({"NGB", kLayoutNgb, {hle_span(kNgbD3D), hle_span(kNgbDSound), hle_span(kNgbXpp)},
                  {hle_span(kNgbDevice), hle_span(kNgbResources), hle_span(kNgbDraw), hle_span(kNgbDsound), hle_span(kNgbInput),
                   hle_span(kNgbExtra)}});
}
