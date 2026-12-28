/*
 * app_fn_08363344 -- S865 stock function at 0x08363344.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Validates the record through
 * ext_0835e884 against the limit word at +104; on a
 * negative-shifted difference it bails. Otherwise it
 * merges the +101 byte's presence into bit 0 of the byte
 * at base+37 (base = word at +12) and, when that bit is
 * set, folds the +0x6C..+0x76 byte range into the buffer
 * at base+0x26 (ORing when the +101 byte equals 2),
 * clears the +100 flag byte, and sets bit 0 of the byte
 * pointed to by the +124 word. Entry a1/a2 are only
 * forwarded; a3 is overwritten before it is read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e884(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08363344(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    if (*(volatile uint8_t *)(uintptr_t)(rec + 100) == 0)
        return rec;
    uint32_t base = *(volatile uint32_t *)(uintptr_t)(rec + 12);
    uint32_t res = ext_0835e884(base + 0x48u, arg1, arg2,
                                *(volatile uint8_t *)(uintptr_t)(rec + 100));
    uint32_t diff = res - *(volatile uint32_t *)(uintptr_t)(rec + 104);
    uint32_t rv = diff;
    if ((int32_t)(diff << 3) < 0)
        return rv;
    uint32_t b101 = *(volatile uint8_t *)(uintptr_t)(rec + 101);
    uint32_t t = *(volatile uint8_t *)(uintptr_t)(base + 37);
    t = (t & ~1u) | (b101 != 0 ? 1u : 0u);
    *(volatile uint8_t *)(uintptr_t)(base + 37) = (uint8_t)t;
    if ((int32_t)(t << 31) < 0) {
        uint32_t dst = base + 0x26u;
        uint32_t p = rec + 0x6Cu;
        uint32_t end = rec + 0x76u;
        while (p != end) {
            uint32_t v = *(volatile uint8_t *)(uintptr_t)(rec + 101);
            uint32_t w = *(volatile uint8_t *)(uintptr_t)p;
            p += 1;
            rv = v;
            if (v == 2) {
                rv = *(volatile uint8_t *)(uintptr_t)dst;
                w |= rv;
            }
            *(volatile uint8_t *)(uintptr_t)dst = (uint8_t)w;
            dst += 1;
        }
    }
    *(volatile uint8_t *)(uintptr_t)(rec + 100) = 0;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(rec + 124);
    if (w != 0)
        *(volatile uint8_t *)(uintptr_t)w |= 1u;
    return rv;
}
