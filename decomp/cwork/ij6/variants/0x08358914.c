/*
 * app_fn_08358914 -- S865 stock function at 0x08358914.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A table-driven configuration
 * pass: it logs through ext_08366578, indexes the
 * 0x170-stride table at 0x04026C30 by the byte at
 * 0x0402445C minus 5, copies fields between the table
 * entry and the record block at 0x0402445C, submits the
 * entry through ext_0834baf4 / ext_0835e598 /
 * ext_083579b0 / ext_08357972 / ext_08347acc, picks one
 * of two tail handlers (ext_08358614 with pointer
 * 0x04015DED, or ext_08366488 with 0x082D8DD1) by bit 0
 * of the byte at the entry's +0x15E4 pointer + 7, stores
 * the pointer at +20 and increments the counter halfword
 * at 0x14245CF6 + 32. Entry a0/a1/a2 are overwritten
 * before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08347acc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08357972(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083579b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366488(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08358914(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2;
    ext_08366578(0x0402447Cu, 0, 0x14u, arg3);
    uint32_t idx = (*(volatile uint8_t *)(uintptr_t)0x0402445Cu - 5u) & 0xFFu;
    uint32_t rec = 0x0402445Cu;
    uint32_t tbl = 0x04026C30u + 0x170u * idx;
    *(volatile uint16_t *)(uintptr_t)(rec + 40) =
        *(volatile uint16_t *)(uintptr_t)(tbl + 0x1668);
    *(volatile uint8_t *)(uintptr_t)(tbl + 0x1601) = 1;
    *(volatile uint8_t *)(uintptr_t)(rec + 86) = 1;
    uint32_t sub = tbl + 0x15D4u;
    uint32_t p8 = *(volatile uint32_t *)(uintptr_t)(tbl + 0x15E4);
    uint32_t w11 = *(volatile uint32_t *)(uintptr_t)(tbl + 0x15E0);
    *(volatile uint32_t *)(uintptr_t)(rec + 36) = sub;
    ext_0834baf4(0x22u, 0, 0x1601u, tbl + 0x15E0u);
    *(volatile uint16_t *)(uintptr_t)(tbl + 0x1668) =
        *(volatile uint16_t *)(uintptr_t)(p8 + 10);
    *(volatile uint32_t *)(uintptr_t)(0xB0010000u + 388) = w11;
    *(volatile uint8_t *)(uintptr_t)(tbl + 0x1677) = 0;
    ext_0835e598(p8 + 0x6Cu, 0, 0, 0x1677u);
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)(tbl + 0x16B1);
    if (b2 != 0)
        ext_083579b0(sub, 0, 0, b2);
    ext_08357972(sub, 0, 0, b2);
    uint32_t hi = *(volatile uint8_t *)(uintptr_t)(tbl + 0x1738);
    uint32_t lo = *(volatile uint8_t *)(uintptr_t)(tbl + 0x1737);
    uint32_t v = ext_08347acc(lo, hi, 0x1737u, tbl);
    *(volatile uint8_t *)(uintptr_t)(rec + 47) = 0;
    uint32_t ptr;
    if (*(volatile uint8_t *)(uintptr_t)(p8 + 7) & 1u) {
        *(volatile uint8_t *)(uintptr_t)(rec + 32) = 2;
        v = ext_08358614(v, hi, 0x1737u, 2);
        ptr = 0x04015DEDu;
    } else {
        *(volatile uint8_t *)(uintptr_t)(rec + 32) = 1;
        v = ext_08366488(v, hi, 0x1737u, 1);
        ptr = 0x082D8DD1u;
    }
    *(volatile uint32_t *)(uintptr_t)(rec + 20) = ptr;
    *(volatile uint16_t *)(uintptr_t)(0x14245CF6u + 32) += 1;
    return v;
}
