/*
 * app_fn_08205BAC -- S865 stock function at 0x08205bac.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. When the byte at 0x14232515 is
 * zero it logs through ext_08309260 (id 0x06066164) and
 * returns 0. Otherwise it scans 8 table entries (base
 * 0x1423206C, stride 0x94) through ext_0820c214, counting
 * the hits whose +140 halfword has bit 1 set, logs the
 * count (id 0x060661C1) and returns it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08205bac(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2;
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)0x14232515u;
    if (flag == 0) {
        ext_08309260(0x08338C6Cu, 0x06066164u, flag, arg3);
        return 0;
    }
    uint32_t hits = 0;
    uint32_t base = 0x1423206Cu;
    for (uint32_t i = 0; i != 8u; i++) {
        uint32_t v = ext_0820c214(0x0830FE9Eu, base, 7, arg3);
        if (v != 0 &&
            (*(volatile uint16_t *)(uintptr_t)(base + 140) & 2u))
            hits += 1;
        base += 0x94u;
    }
    ext_08309260(0x08338C6Cu, 0x060661C1u, 1, hits);
    return hits & 0xFFu;
}
