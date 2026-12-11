// Ninja Gaiden Black x2.1's DSOUND rows XbSymbolDatabase does not give (games/ngb/hle_tables.cpp). Rows as BLACK's; the
// generators read them after BLACK's (tools/gen_ngb_hle.py, gen_aux_tables.py).
    H(0x0037b830, IDirectSoundBuffer_Lock, "s s s s s s s s", true),
    H(0x0037a95d, IDirectSoundBuffer_Unlock, "s s s s s", true),
    H(0x0037b77c, IDirectSoundBuffer_Stop, "s", true),
    H(0x0037bff7, IDirectSoundBuffer_SetMaxDistance, "s s s", true),
    H(0x0037c01b, IDirectSoundBuffer_SetMinDistance, "s s s", true),
    H(0x0037c03f, IDirectSoundBuffer_SetPosition, "s s s s s", true),
    H(0x0037c074, IDirectSoundBuffer_SetVelocity, "s s s s s", true),
    H(0x0037c0a9, IDirectSoundBuffer_SetDistanceFactor, "s s s", true),
    H(0x0037c0cd, IDirectSoundBuffer_SetRolloffFactor, "s s s", true),
    H(0x0037a942, IDirectSound_Stub3, "s s s", true),
