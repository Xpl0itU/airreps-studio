/*
 * app_fn_082E025C -- S865 stock function at 0x082e025c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A pure probe: it walks the
 * descriptor chain (record end byte, 0x1B4-stride table at
 * 0x04025B98, the +1689 pointer and the +1692 signed byte;
 * on the alternate arm the 0x170-stride table at
 * 0x04026C30 with its +15D5 byte, +15E0 pointer and the
 * +16DC signed byte) performing exactly the render's
 * loads in order, and returns the entry record unchanged.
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
uint32_t fn_082e025c(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t end = rec + *(volatile uint16_t *)(uintptr_t)rec;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(end - 2);
    uint32_t desc = 0x1B4u * b + 0x04025B98u;
    uint32_t v = *(volatile uint8_t *)(uintptr_t)(desc + 1403);
    if ((v & 5u) != 0) {
        uint32_t p = desc + *(volatile uint8_t *)(uintptr_t)(desc + 1689);
        (void)*(volatile int8_t *)(uintptr_t)(p + 1692);
        return rec;
    }
    if ((int32_t)(v << 24) < 0) {
        (void)*(volatile int8_t *)(uintptr_t)(desc + 1692);
        return rec;
    }
    uint32_t tbl2 = 0x170u * b + 0x04026C30u;
    uint32_t bb = *(volatile uint8_t *)(uintptr_t)(tbl2 + 0x15D5u);
    if (bb != 0) {
        uint32_t p2 = *(volatile uint32_t *)(uintptr_t)(tbl2 + 0x15E0u);
        uint32_t bit = (*(volatile uint8_t *)(uintptr_t)(p2 + 8) >> 1) & 1u;
        uint32_t addr = 6u * bit + 0x170u * b + 0x04026C30u;
        (void)*(volatile int8_t *)(uintptr_t)(addr + 0x16DCu);
    }
    return rec;
}
