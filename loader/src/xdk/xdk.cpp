// The XDK layers' choice (xdk/xdk.h): by the builds of the D3D8 and DSOUND libraries the program links.
#include "xdk/xdk.h"

#include "common.h"
#include "xbe.h"

namespace xd3d {

XdkHooks g_xdk;

uint32_t xbe_library_build(const Xbe *xbe, const char *name)
{
    if (xbe)
        for (const XbeLibrary &l : xbe->libraries)
            if (l.name == name) return l.build;
    return 0;
}

namespace {

// DSOUND's mix bins: a bit mask in 3936 (Dead or Alive 3's American disc), DSMIXBINS structures from 4134 (its other
// discs) on. A build between the two is not known: the nearer one's form, said in the log.
bool dsound_mask_bins(uint32_t build)
{
    constexpr uint32_t MASK_LAST = 3936, STRUCT_FIRST = 4134;
    if (!build || build >= STRUCT_FIRST) return false;
    if (build <= MASK_LAST) return true;
    const bool mask = build - MASK_LAST < STRUCT_FIRST - build;
    logf("hooks: DSOUND %u is not a known build: its mix bins taken as %u's (%s)", build, mask ? MASK_LAST : STRUCT_FIRST,
         mask ? "a bit mask" : "structures");
    return mask;
}

} // namespace

void xdk_install(const Xbe *xbe)
{
    g_xdk = {};
    // LTCG builds name their D3D library D3D8LTCG (Ninja Gaiden Black, BLACK): 5849's, no layer
    const uint32_t d3d8 = xbe_library_build(xbe, "D3D8");
    if (d3d8 && d3d8 < 4361) {
        oldxdk_install(d3d8);
    } else if (d3d8 && d3d8 < 5000) {
        if (d3d8 != 4928) logf("hooks: D3D8 %u: taken as 4928's (the only build of these seen: xdk/x4928.cpp)", d3d8);
        x4928_install();
    }
    const uint32_t dsound = xbe_library_build(xbe, "DSOUND");
    g_xdk.dsound_mask_bins = dsound_mask_bins(dsound);
    if (g_xdk.dsound_mask_bins) logf("hooks: DSOUND %u: mix bins are a bit mask", dsound);
}

} // namespace xd3d
