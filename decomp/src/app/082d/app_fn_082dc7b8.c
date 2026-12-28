/*
 * app_fn_082DC7B8 -- S865 stock function at 0x082dc7b8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A statistics update over the
 * shared block at 0x04026C30: a zero count word at +2912
 * returns the constant 0x0832E881 at once; otherwise the
 * counters at +2930/+2928/+2926/+2920/+2924 and the cell
 * at 0x14245CAC are bumped under bit tests of the status
 * halfword at 0xB0010604 and the register word at
 * 0xB0010614, and the low bits of the status halfword
 * select between the ext_08308d60/ext_08309670 path and
 * the ext_08308ec0 path, both closing with ext_08309650
 * and a 0xFF latch at 0x04024478. Entry parameters are
 * overwritten or only forwarded.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309360(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309670(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t fn_082dc7b8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(0xB0010000u + 1540);
    uint32_t cnt = *(volatile uint32_t *)(uintptr_t)(0x04026C30u + 2912);
    uint32_t reg = *(volatile uint32_t *)(uintptr_t)(0xB0010000u + 1556);
    if (cnt == 0)
        return 0x0832E881u;
    if (hw & 4u) {
        *(volatile uint32_t *)(uintptr_t)0x14245CACu += 1;
        *(volatile uint16_t *)(uintptr_t)(0x04026C30u + 2930) += 1;
    } else {
        *(volatile uint32_t *)(uintptr_t)0x14245CACu = 0;
    }
    uint32_t c1 = *(volatile uint8_t *)(uintptr_t)(0x04026C30u + 2936) - 2u;
    uint32_t c0 = arg0;
    if (c1 <= 1u) {
        uint32_t m = reg & 0x7FFF0000u;
        c1 = m;
        if (m != 0) {
            c0 = reg << 2;
            if ((int32_t)(reg << 2) >= 0)
                *(volatile uint16_t *)(uintptr_t)(0x04026C30u + 2928) += 1;
            c1 = reg << 1;
            if ((int32_t)(reg << 1) >= 0)
                *(volatile uint16_t *)(uintptr_t)(0x04026C30u + 2926) += 1;
        }
    }
    uint32_t bits = hw & 0x11u;
    uint32_t out;
    if (bits != 0) {
        uint32_t node = *(volatile uint32_t *)(uintptr_t)(cnt + 12);
        uint32_t bit = (*(volatile uint8_t *)(uintptr_t)(node + 8) >> 1) & 1u;
        uint32_t r = ext_08308d60(cnt + 0x106u + 6u * bit, c1, bits, 6);
        uint32_t c2 = hw << 31;
        if (hw & 1u) {
            *(volatile uint8_t *)(uintptr_t)(0x04026C30u + 2935) = 0;
            *(volatile uint16_t *)(uintptr_t)(0x04026C30u + 2920) += 1;
        }
        uint32_t c3 = hw << 27;
        if (hw & 0x10u)
            *(volatile uint16_t *)(uintptr_t)(0x04026C30u + 2924) += 1;
        if (*(volatile uint8_t *)(uintptr_t)(0x04026C30u + 2936) != 0) {
            r = ext_08309670(r, c1, c2, c3);
            if (r != 0) {
                *(volatile uint16_t *)(uintptr_t)(r + 18) = (uint16_t)hw;
                uint32_t latch = *(volatile uint8_t *)(uintptr_t)0x142465C1u;
                *(volatile uint8_t *)(uintptr_t)(r + 10) = (uint8_t)latch;
                c2 = r;
                r = ext_08309360(0xFFu, 3, r, latch);
                c1 = 3;
                c3 = latch;
            }
        }
        *(volatile uint8_t *)(uintptr_t)(0x04026C30u + 2916) = 1;
        out = ext_08309650(r, c1, c2, c3);
    } else {
        if (*(volatile uint8_t *)(uintptr_t)(0x04026C30u + 2916) != 0 &&
            *(volatile uint32_t *)(uintptr_t)0x14245CACu > 10u)
            *(volatile uint8_t *)(uintptr_t)(0x04026C30u + 2916) = 0;
        out = ext_08309650(c0, c1, 0, 0x14245CACu);
        out = ext_08308ec0(out, c1, 0, 0x14245CACu);
        if (*(volatile uint8_t *)(uintptr_t)(0x04026C30u + 2916) == 0)
            *(volatile uint32_t *)(uintptr_t)(cnt + 56) += 0x104u;
    }
    *(volatile uint32_t *)(uintptr_t)(0x0402445Cu + 28) = 0xFFu;
    return out;
}
