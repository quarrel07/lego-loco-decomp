// MSPDB41.DLL stand-ins. Only what a compile without debug information calls.
#include "win/win.h"

// SigForPbCb(pb, cb, sig): MSPDB41's checksum, read from its code: the standard
// reflected CRC-32 table, starting from `sig`, with no inversion before or after.
WFN(p_sig, "SigForPbCb", 0) {
    static u32 table[256];
    if (!table[1])
        for (u32 i = 0; i < 256; i++) {
            u32 c = i;
            for (int k = 0; k < 8; k++) c = c & 1 ? (c >> 1) ^ 0xEDB88320u : c >> 1;
            table[i] = c;
        }
    u32 p = a[0], sig = a[2];
    for (s32 n = (s32)a[1]; n > 0; n--) sig = table[(W1(p++) ^ sig) & 0xff] ^ (sig >> 8);
    return sig;
}
