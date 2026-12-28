/*
 * app_fn_082AC05E -- S865 stock function at 0x082ac05e.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It builds a node through
 * ext_082abd14 (returning 0 on failure), stamps the entry
 * byte at node end + 2, and fills +3/+5 by arm: for
 * a2 == 1 from the +680 pointer's halfword and the
 * record's +22 halfword ((x | 0x8) ^ 0x3300 ^ 0x6); for
 * any other a2 from the +684 pointer chain (+8
 * halfword, and the +47 halfword shifted into bits
 * 5..7). Returns the node.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082ac05e(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t node = ext_082abd14(5, 0x1Du, arg2, arg3);
    if (node == 0)
        return 0;
    uint32_t dst = node + *(volatile uint16_t *)(uintptr_t)node;
    *(volatile uint8_t *)(uintptr_t)(dst + 2) = (uint8_t)arg0;
    uint32_t v2;
    if (arg2 == 1) {
        uint32_t inner = *(volatile uint32_t *)(uintptr_t)(arg1 + 680);
        *(volatile uint16_t *)(uintptr_t)(dst + 3) =
            *(volatile uint16_t *)(uintptr_t)inner;
        v2 = (*(volatile uint16_t *)(uintptr_t)(arg1 + 22) | 0x8u) ^
             0x3300u ^ 0x6u;
    } else {
        uint32_t p = *(volatile uint32_t *)(uintptr_t)(arg1 + 684);
        uint32_t inner = *(volatile uint32_t *)(uintptr_t)(p + 8);
        *(volatile uint16_t *)(uintptr_t)(dst + 3) =
            *(volatile uint16_t *)(uintptr_t)inner;
        v2 = (*(volatile uint16_t *)(uintptr_t)(p + 47) << 5) & 0xE0u;
    }
    *(volatile uint16_t *)(uintptr_t)(dst + 5) = (uint16_t)v2;
    return node;
}
