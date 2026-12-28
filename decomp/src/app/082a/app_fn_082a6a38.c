/*
 * app_fn_082A6A38 -- S865 stock function at 0x082a6a38.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. A node is allocated
 * through ext_082abdb2; on failure the function returns 1.
 * Two bytes from the record-derived sum pointer are stamped
 * into the node, then a byte above 2 routes to the
 * ext_082665c0 clear, otherwise the table at 0x142423D0 is
 * indexed by that byte (stride 8) through ext_08309de0;
 * ext_08309150 and ext_082abc2c finish, and 0 is returned.
 * a2/a3 pass through to the allocator only and stay
 * neutral (2 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082a6a38(uint32_t rec, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t first_half = *(volatile uint16_t *)(uintptr_t)rec;
    uint32_t node = ext_082abdb2(0x1004u, 11, a2, a3);
    if (node == 0)
        return 1;
    uint32_t sum = rec + first_half;
    uint32_t dst = *(volatile uint16_t *)(uintptr_t)node + node;
    uint32_t tag = *(volatile uint8_t *)((uint8_t *)(uintptr_t)sum + 3);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 6) = (uint8_t)tag;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 7) = 2;
    tag = *(volatile uint8_t *)((uint8_t *)(uintptr_t)sum + 3);
    uint32_t arg1;
    uint32_t arg3;
    if (tag > 2) {
        arg1 = 0;
        arg3 = dst;
        ext_082665c0(dst + 8, 0, 8, dst);
    } else {
        arg3 = 0x142423D0u;
        arg1 = 0x142423D0u + (tag << 3);
        ext_08309de0(dst + 8, arg1, 8, arg3);
    }
    ext_08309150(rec, arg1, 8, arg3);
    ext_082abc2c(node, arg1, 8, arg3);
    return 0;
}
