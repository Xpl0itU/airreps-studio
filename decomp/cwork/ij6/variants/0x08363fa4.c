/*
 * app_fn_08363FA4 -- S865 stock function at 0x08363fa4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. A set byte at
 * rec + 1 first runs ext_0834e868 with the rec byte
 * (plus bit 6 when the linked byte's low bit is set);
 * the byte at rec + 1 is then cleared, and when the byte
 * at 0x0402445C equals the rec's first byte it is set to
 * 0xFF with an ext_0835e578 call. The record is returned.
 * a1/a2 pass through only and a3 is unused, so they stay
 * neutral (3 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834e868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e578(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08363fa4(uint32_t rec, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t *p = (uint8_t *)(uintptr_t)rec;
    uint32_t r = rec;
    if (*(volatile uint8_t *)(p + 1) != 0) {
        uint32_t inner = *(volatile uint32_t *)(p + 16);
        uint32_t b0 = *(volatile uint8_t *)p;
        uint32_t v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)inner + 7);
        uint32_t arg = b0 | (((v & 1u) != 0) ? 0x40u : 0u);
        r = ext_0834e868(arg, a1, a2, v << 31);
    }
    *(volatile uint8_t *)(p + 1) = 0;
    uint32_t first = *(volatile uint8_t *)p;
    uint32_t cur = *(volatile uint8_t *)(0x0402445Cu);
    if (cur == first) {
        *(volatile uint8_t *)(0x0402445Cu) = 0xFFu;
        ext_0835e578(r, cur, 0xFFu, 0x0402445Cu);
    }
    return rec;
}
