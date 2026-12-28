/*
 * app_fn_082EC2DE -- S865 stock function at 0x082ec2de.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore, flag
 * bookkeeping and the shift-helper scaffolding dropped;
 * behaviour transcribed block by block. The render's
 * IT-block arms test the sign of (field - 7) and later of
 * (7 - field); both are transcribed as the signed
 * conditionals they are.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082eb394(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ec2de(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0)
        return 0;
    if ((int32_t)a0 >= 0x40000000)
        return 0x7FFFu;
    uint32_t t = ext_082eb394(a0, a1, a2, a3) - 1u;
    uint32_t e = (uint32_t)((int32_t)(t << 16) >> 17);
    int32_t s = (int32_t)(e - 7u);
    uint32_t x = a0;
    uint32_t sh;
    if (s <= 0) {
        sh = (uint32_t)s * 0xFFFFFFFEu;
        x = x << (sh & 0xFFu);
    } else {
        sh = (uint32_t)(s << 1);
        x = (uint32_t)((int32_t)x >> (sh & 0xFFu));
    }
    uint32_t u = x - 0x8000u;
    int32_t sx = (int32_t)(u << 16) >> 16;
    int32_t p1 = sx * (int32_t)(int16_t)0xFD68;
    uint32_t m1 = (uint32_t)((p1 >> 15) + 0x6A3) & 0xFFFFu;
    uint32_t v = (uint32_t)sx * m1;
    v = (uint32_t)((int32_t)v >> 15);
    v = v - 0xBC3u;
    v = (uint32_t)((int32_t)(int16_t)v * (int32_t)(int16_t)sx);
    v = 0x2D29u + (uint32_t)((int32_t)v >> 15);
    v &= 0xFFFFu;
    v = (uint32_t)sx * v;
    uint32_t y = (uint32_t)((int32_t)((0x5A87u
                        + (uint32_t)((int32_t)v >> 15)) << 16) >> 16);
    int32_t s2 = 7 - s;
    if (s2 <= 0)
        y = y << ((e - 0xEu) & 0xFFu);
    else
        y = (uint32_t)((int32_t)y >> ((uint32_t)s2 & 0xFFu));
    return y;
}
