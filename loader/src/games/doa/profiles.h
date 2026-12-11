// Dead or Alive's builds (docs/35 §2.4): Dead or Alive Ultimate (DOA1, DOA2, the disc's start program, its updater and
// title update), Dead or Alive 3 (US, Europe, Japan, Asia) and Dead or Alive Xtreme Beach Volleyball. Gathered by
// build_profile.h; moved from the DOA port's loader/src/build_profile.h at doa-v1.1.0-final (3b92946), values unchanged.
// Each profile's SHA-256 (and the disc-1 aliases) is written above it for shared/known_xbes.inc (docs/35 step 5).
#pragma once

// DEAD OR ALIVE ULTIMATE (title 54430006, XBEs of 2004-09/10; XDK 5849, plain D3D8 / DSOUND: tables by name,
// tools/gen_aux_tables.py "DOA2" / "DOA1"). Each of the two discs has all of it: the same files but for the XBEs'
// signatures and certificates and a marker file, doa1.txt or doa2.txt, which tells default.xbe the game to start
// (docs/00, docs/01 of the DOA port project). Disc 2's programs are the profiles; disc 1's are them signed again (header
// and certificate only). Initializer tables from _rtinit / _cinit; rdtsc only in QueryPerformanceCounter; both games run
// on XAPI fibers.

// DOA2.xbe: 30d5bd3ff363afb72ea4d5058537013e284df0930f1921d345aeaf44af288a0c (disc 1: 33d1088d4413615be9056d6c0c4865df1fb4c51fa47162d4262792e327f4ffbe)
inline const uint32_t kDoa2Qpc[] = {0x002BAD6F};
inline const BuildProfile kProfileDoa2 = {
    "DEAD OR ALIVE ULTIMATE: DOA2.xbe (Dead or Alive 2 Ultimate)",
    0x54430006, 46, Game::DeadOrAlive2, Program::Main,
    {{0x497580, 0x49758C}, {0x497590, 0x4976B0}, {0x4976B4, 0x4976CC}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x003B845C, 0x002BB809, 0x00F2A4C0, kDoa2Qpc, 1, 0x002BAD6F, "DOA2", L"Dead or Alive 2 Ultimate",
};
// Doa1.xbe: 938b6017aecbecacec39ddee93c8faa91d2fbacd972a317606ee7562c7653108 (disc 1: 8d4c14a7443f6d3aca4577fde7759abbb9863aeb97833f7f8af0054b59d40787)
inline const uint32_t kDoa1Qpc[] = {0x000ADB82};
inline const BuildProfile kProfileDoa1 = {
    "DEAD OR ALIVE ULTIMATE: Doa1.xbe (Dead or Alive 1 Ultimate)",
    0x54430006, 109, Game::DeadOrAlive1, Program::Main,
    {{0x2B2280, 0x2B228C}, {0x2B2290, 0x2B22D0}, {0x2B22D4, 0x2B22EC}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x0022265C, 0x000ADB02, 0x0096FA28, kDoa1Qpc, 1, 0x000ADB82, "DOA1", L"Dead or Alive 1 Ultimate",
};
// Their title update (TDATA\54430006\$u from Xbox Live; docs/09 of the DOA port): the disc's programs built again with the
// same libraries, further on by one shift; installed, it runs instead of the disc's.
// doa2.xbe: 4a9e2a25e129faced5ec2ceb1a6ff8a4b81eb271d5ea23474c67a37874d97b4e (DOA2.xbe, the libraries 0x39E0 further on)
inline const uint32_t kDoa2TuQpc[] = {0x002BE54F};
inline const BuildProfile kProfileDoa2Tu = {
    "DEAD OR ALIVE ULTIMATE: title update doa2.xbe (Dead or Alive 2 Ultimate)",
    0x54430006, 46, Game::DeadOrAlive2, Program::Main,
    {{0x49D500, 0x49D50C}, {0x49D510, 0x49D634}, {0x49D638, 0x49D650}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x003BBE3C, 0x002BEFB7, 0x00F30900, kDoa2TuQpc, 1, 0x002BE54F, "DOA2TU", L"Dead or Alive 2 Ultimate",
};
// doa1.xbe: f4777aa2f252e8d3c9afcee4f875c98b96f5946bb2ab67c0cf8eeca1729b12c7 (Doa1.xbe, the libraries 0x300 further on)
inline const uint32_t kDoa1TuQpc[] = {0x000ADE62};
inline const BuildProfile kProfileDoa1Tu = {
    "DEAD OR ALIVE ULTIMATE: title update doa1.xbe (Dead or Alive 1 Ultimate)",
    0x54430006, 109, Game::DeadOrAlive1, Program::Main,
    {{0x2B2580, 0x2B258C}, {0x2B2590, 0x2B25D0}, {0x2B25D4, 0x2B25EC}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x0022295C, 0x000ADDE2, 0x0096FD20, kDoa1TuQpc, 1, 0x000ADE62, "DOA1TU", L"Dead or Alive 1 Ultimate",
};
// default.xbe: 07e468c8e535696e69764404427729a11b41fe21233695bb227bcb1ff97fa288 (disc 1: 7d449965fd0a46f64befaad699efea62ccb3b7c9f700497ff6eea726390aad2e)
// XAPI only: reads the marker file and starts DOA2.xbe or Doa1.xbe. No tables of its name: no library section to hook.
inline const BuildProfile kProfileDoaBoot = {
    "DEAD OR ALIVE ULTIMATE: default.xbe (starts DOA2.xbe or Doa1.xbe)",
    0x54430006, 26, Game::DeadOrAlive2, Program::Boot,
    {{0, 0}, {0, 0}, {0, 0}},
    {nullptr},
    0, 0, 0, nullptr, 0, 0, "DOABOOT", L"Dead or Alive Ultimate",
};
// update.xbe: e34e715e0078fea5d16ac65e8d368ed86f4c0ed8989d9ea1e9e43f6e1beb85fe
// "Online Updater Application" (libraries UPDATE and XONLINLS, XDK 5849, plain D3D8 / DSOUND): the game starts it when
// Xbox Live asks for the title update (Insignia does, docs/09). _rtinit 0x1A877 / _cinit 0x1A81F, no fibers; 37 fs sites;
// the rdtsc of .text is QueryPerformanceCounter's.
inline const uint32_t kDoaUpQpc[] = {0x00017DF4};
inline const BuildProfile kProfileDoaUpdater = {
    "DEAD OR ALIVE ULTIMATE: update.xbe (Xbox Live title updater)",
    0x54430006, 37, Game::DeadOrAlive2, Program::Updater,
    {{0x94160, 0x9416C}, {0x94170, 0x941B0}, {0x941B4, 0x941CC}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x0008CA34, 0, 0, kDoaUpQpc, 1, 0x00017DF4, "DOAUP", L"Dead or Alive Ultimate",
};

// DEAD OR ALIVE 3 (title 54430001, XBE of 2001-10-26; D3D8 1.0.3925, DSOUND 3936, XAPI 3911, plain, not LTCG; xdk/3925).
// default.xbe: e523dd15d0765899a43a1824c023e0219d129e9a8b41e8213e4e645755d2bfa3
// Initializer tables from _rtinit (0x168411) and _cinit (0x1683B9); it runs on XAPI fibers. Its only rdtsc (0x1810D2) is
// in a function that does not use the result.
inline const BuildProfile kProfileDoa3 = {
    "DEAD OR ALIVE 3",
    0x54430001, 28, Game::DeadOrAlive3, Program::Main,
    {{0x219640, 0x21964C}, {0x219650, 0x2196F4}, {0x2196F8, 0x21970C}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x001E59E0, 0x00164FEF, 0x00B228C8, nullptr, 0, 0, "DOA3", L"Dead or Alive 3",
};
// ... its European disc ("Dead or Alive 3 (Europe, Australia) (En,Ja,Fr,De,Es,It)"): the same game built again on
// 2002-02-14 with XDK 4134 (D3D8 1.0.4134; xdk/4134), published as title 4D53002D, PAL region. Its own addresses: the init
// tables at .data's start as the US disc's, XAPI's QueryPerformanceCounter (an rdtsc the US disc does not have),
// SwitchToFiber 0x18D343, the CRI lock (the same code as the US disc's).
// default.xbe: 2d1b63b072fdefcd97174afeb28a111ce9443633f3f2a12122a8dea3fca037ab
inline const uint32_t kDoa3EuQpc[] = {0x0018C0B8};
inline const BuildProfile kProfileDoa3Eu = {
    "DEAD OR ALIVE 3 (Europe)",
    0x4D53002D, 28, Game::DeadOrAlive3, Program::Main,
    {{0x252A60, 0x252A6C}, {0x252A70, 0x252B6C}, {0x252B70, 0x252B84}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x00211140, 0x0018D343, 0x0040ABB8, kDoa3EuQpc, 1, 0x0018C0B8, "DOA3EU", L"Dead or Alive 3",
};
// ... its Japanese disc ("Dead or Alive 3 (Japan) (En,Ja,Fr,De,Es,It)"): the European disc's game built 6 days earlier
// (2002-02-08), title 54430001 as the US disc's. Its libraries are the European disc's 0x940 further back, byte for byte
// but addresses (tools/gen_aux_tables.py SAME_LIBRARIES); its own .text and .data addresses.
// default.xbe: 469cb086048020d04fbc45b05fd5c470b479f06013d77d736c0ea11df5de85df
inline const uint32_t kDoa3JpQpc[] = {0x0018B748};
inline const BuildProfile kProfileDoa3Jp = {
    "DEAD OR ALIVE 3 (Japan)",
    0x54430001, 28, Game::DeadOrAlive3, Program::Main,
    {{0x252060, 0x25206C}, {0x252070, 0x25216C}, {0x252170, 0x252184}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x00210800, 0x0018C9D3, 0x0040A178, kDoa3JpQpc, 1, 0x0018B748, "DOA3JP", L"Dead or Alive 3",
};
// ... its Asian disc ("Dead or Alive 3 (Asia, Korea) (En,Fr,De,Es,It)"): built again on 2002-11-28, title 54430001; the
// European disc's libraries 0x3D40 further back, byte for byte but addresses, and its data files the European disc's
// byte for byte. Its own .text and .data addresses.
// default.xbe: c7a0371905698076e1a70854a46b042cd302c833b742f41b4d368f02671e390e
inline const uint32_t kDoa3AsQpc[] = {0x00188AA0};
inline const BuildProfile kProfileDoa3As = {
    "DEAD OR ALIVE 3 (Asia)",
    0x54430001, 28, Game::DeadOrAlive3, Program::Main,
    {{0x24EA80, 0x24EA8C}, {0x24EA90, 0x24EB48}, {0x24EB4C, 0x24EB60}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x0020D400, 0x00189D2B, 0x00406B18, kDoa3AsQpc, 1, 0x00188AA0, "DOA3AS", L"Dead or Alive 3",
};

// DEAD OR ALIVE XTREME BEACH VOLLEYBALL (title 54430007, XBE of 2003-01-10; XDK 4928, plain, not LTCG; xdk/4928)
// default.xbe: 053d44e885fa33c1d15d909a533f39dfbd976e97eeaf67e4fdef8438ea7e5c54
inline const uint32_t kDoaxQpc[] = {0x001830D3};
inline const BuildProfile kProfileDoax = {
    "DEAD OR ALIVE XTREME BEACH VOLLEYBALL",
    0x54430007, 35, Game::DeadOrAliveXtreme, Program::Main,
    {{0x281A20, 0x281A2C}, {0x281A30, 0x281EA0}, {0x281EA4, 0x281EB8}},
    {"D3D", "DSOUND", "XPP", nullptr},
    0x00231E54, 0x0018305A, 0x003B5258, kDoaxQpc, 1, 0x001830D3, "DOAX", L"Dead or Alive Xtreme Beach Volleyball",
};

// ---- What these builds need of the shared code (docs/35 §2.4 (1)): BuildProfile fields to come, the names a draft
// until the Ninja Gaiden session adds them on doa-merge; then each moves into its profile above and this table goes.
// In doa-native every one of them was asked as running_doa() (or a profile field there): docs/13 of the DOA port.
struct CriLockSites {
    uint32_t lock, unlock; // the CRI middleware's lock made of thread priorities (kernel/cri_lock.cpp): its two functions
};
// Dead or Alive Ultimate's two discs hold the same files but one: doa1.txt or doa2.txt, which says which disc it is and so
// which game is the main one. 1 looks for d:\doa2.txt when a game is over and starts 2 if it is there (0x3A680: on that
// disc 1 only runs for 2's online lobby). One folder serves both discs here, so only the marker of the game the player
// started is there to the game, and the other program started from it is told which that was.
struct DiscPair {
    const char *marker; // this game's marker file, at the disc's root
    const char *other;  // the other game's program on the same disc
};
struct VoicePorts {
    uint32_t microphone, headphone; // XPP's device types of the Xbox Communicator, {connected, changed, previous} port bits
};
struct DoaNeeds {
    const BuildProfile *profile;
    int pad_ports;                // 4: a port for each controller (input/ports.cpp) and two keyboard players
    bool widescreen_flag_43;      // a 4:3 picture when the game asks for no D3DPRESENTFLAG_WIDESCREEN (d3d/device.cpp)
    bool draw_base_vertex;        // DrawIndexedVertices from the device's base vertex (d3d/draw.cpp; docs/35: check for all)
    const DiscPair *disc_pair;    // one of two programs on a disc that start each other; nullptr: none
    uint32_t save_xnaddr_call;    // where its saves ask XNetGetTitleXnAddr for the address they are encrypted with; 0: none
    const CriLockSites *cri_lock; // nullptr: none
    const VoicePorts *voice;      // nullptr: no Communicator
};
inline const CriLockSites kCriLockDoa3 = {0x0016A450, 0x0016A490};
inline const CriLockSites kCriLockDoa3Eu = {0x00192F40, 0x00192F80};
inline const CriLockSites kCriLockDoa3Jp = {0x001925D0, 0x00192610};
inline const CriLockSites kCriLockDoa3As = {0x0018F920, 0x0018F960};
inline const CriLockSites kCriLockDoax = {0x00189C40, 0x00189C80};
inline const DiscPair kDiscPairDoa1 = {"doa1.txt", "DOA2.xbe"};
inline const DiscPair kDiscPairDoa2 = {"doa2.txt", "Doa1.xbe"};
inline const VoicePorts kVoiceDoa2 = {0x003B8594, 0x003B85A0};
inline const VoicePorts kVoiceDoa1 = {0x00222794, 0x002227A0};
inline const VoicePorts kVoiceDoa2Tu = {0x003BBF74, 0x003BBF80};
inline const VoicePorts kVoiceDoa1Tu = {0x00222A94, 0x00222AA0};
inline const DoaNeeds kDoaNeeds[] = {
    // profile          pads  4:3   base  disc pair       save id     CRI lock         voice
    {&kProfileDoa2,       4, true, true, &kDiscPairDoa2, 0x0002129C, nullptr,         &kVoiceDoa2},
    {&kProfileDoa1,       4, true, true, &kDiscPairDoa1, 0x000A4786, nullptr,         &kVoiceDoa1},
    {&kProfileDoa2Tu,     4, true, true, &kDiscPairDoa2, 0x00021485, nullptr,         &kVoiceDoa2Tu},
    {&kProfileDoa1Tu,     4, true, true, &kDiscPairDoa1, 0x000A49C6, nullptr,         &kVoiceDoa1Tu},
    {&kProfileDoaBoot,    4, true, true, nullptr,        0,          nullptr,         nullptr},
    {&kProfileDoaUpdater, 4, true, true, nullptr,        0,          nullptr,         nullptr},
    {&kProfileDoa3,       4, true, true, nullptr,        0,          &kCriLockDoa3,   nullptr},
    {&kProfileDoa3Eu,     4, true, true, nullptr,        0,          &kCriLockDoa3Eu, nullptr},
    {&kProfileDoa3Jp,     4, true, true, nullptr,        0,          &kCriLockDoa3Jp, nullptr},
    {&kProfileDoa3As,     4, true, true, nullptr,        0,          &kCriLockDoa3As, nullptr},
    {&kProfileDoax,       4, true, true, nullptr,        0,          &kCriLockDoax,   nullptr},
};
