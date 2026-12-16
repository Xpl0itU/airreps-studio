/*
 * fn_082fca70 — S705 CM4 image, flash 0x082fca70, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   vsqrt.f32 s0, s0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082fca70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    union { uint32_t u; float f; } in, out;
    in.u = a0;
    if (in.f <= 0.0f) {
        out.f = 0.0f;
    } else {
        float x = in.f;
        for (int i = 0; i < 24; i++) {
            x = 0.5f * (x + in.f / x);
        }
        out.f = x;
    }
    return out.u;
}
