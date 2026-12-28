/*
 * app_fn_08236466 -- S865 stock function at 0x08236466.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. The entry IT block reads the
 * caller's Z flag to pick the unit (8 or 4); under the
 * chain's standing entry configuration (APSR = 0, Z clear)
 * the 4 arm is taken, as transcribed. A coefficient comes
 * from the byte table at 0x083155BA (index <= 6) or is
 * 0x10 (index > 6); the mode selects a full-width or a
 * halfword multiply path, each with its own rounding
 * adjustment, and the result is scaled by 1/8 plus a
 * constant 4. The entry a1 is never read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>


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
uint32_t fn_08236466(uint32_t value, uint32_t arg1, uint32_t index, uint32_t mode)
{
    (void)arg1;
    uint32_t unit = 4;
    uint32_t coef;
    if (index > 6)
        coef = 0x10u;
    else
        coef = *(volatile uint8_t *)(uintptr_t)(0x083155BAu + index);
    uint32_t factor = (mode == 8) ? 1u : 2u;
    uint32_t base = (uint32_t)((int32_t)(unit * factor) >> 1);
    uint32_t scaled;
    if (mode == 4 || mode == 8) {
        uint32_t prod = factor * coef * value;
        uint32_t adj = prod + 7u;
        if ((int32_t)adj < 0)
            adj = prod + 0xEu;
        scaled = base + (uint32_t)((int32_t)adj >> 3);
    } else {
        int32_t prod = (int32_t)(int16_t)(coef & 0xFFFFu)
                     * (int32_t)(int16_t)(value & 0xFFFFu);
        uint32_t sum = (uint32_t)prod;
        if (mode != 2)
            sum += unit;
        scaled = base + (uint32_t)((int32_t)(sum + 7u) >> 3);
    }
    return scaled + 4u;
}
