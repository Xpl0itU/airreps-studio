/*
 * app_fn_0820BFC4 -- S865 stock function at 0x0820bfc4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A null entry logs through
 * ext_08309260 and returns 0. Otherwise it probes
 * ext_0820c178 and scans the 0x27-stride table (base word
 * at 0x142329DC, limit byte at 0x142329E0): entries whose
 * +31 halfword has bit 1 set are submitted through
 * ext_0820c184 (record address + 0x15, or + 0xE when the
 * entry a2 is nonzero) with an accumulator that stops the
 * scan when it reaches a1; the scan ends through
 * ext_0820c17c, whose result is returned.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c17c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c184(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_0820bfc4(uint32_t arg0, uint32_t target, uint32_t arg2, uint32_t arg3)
{
    if (arg0 == 0) {
        ext_08309260(0x08338CA4u, 0x06070839u, 0, arg3);
        return 0;
    }
    uint32_t v = ext_0820c178(arg0, target, arg2, arg3);
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x142329DCu;
    uint32_t acc = 0, idx = 0;
    uint32_t c1 = target, c2 = arg2, c3 = arg3;
    uint32_t off = (arg2 != 0) ? 0xEu : 0x15u;
    for (;;) {
        uint32_t lim = *(volatile uint8_t *)(uintptr_t)0x142329E0u;
        c3 = lim;
        if (idx >= lim)
            break;
        uint32_t addr = 0x27u * idx + base;
        c1 = addr;
        uint32_t w = *(volatile uint16_t *)(uintptr_t)(addr + 31);
        c3 = w << 30;
        if (w & 2u) {
            uint32_t t = 7u * acc;
            c1 = addr + off;
            c2 = 7;
            acc += 1;
            v = ext_0820c184(t + arg0, c1, c2, c3);
            if (acc == target)
                break;
        }
        idx += 1;
    }
    return ext_0820c17c(v, c1, c2, c3);
}
