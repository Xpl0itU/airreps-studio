/*
 * app_fn_081DC49C -- S865 stock function at 0x081dc49c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. An indexed registration: it
 * stores the index byte into the byte table at 0x1420A390
 * (stride 2), calls the word-table entry at 0x1420A74C
 * (stride 4) through ext_081cd214, logs the outcome
 * through ext_08309260 (twice on success), then calls
 * ext_081cd35c with the table word, 1000 times the byte
 * at the result + 9 and a pointer into the byte table at
 * the sign-extended index; on success it returns the
 * closing log result, on failure it sets the byte after
 * the index byte and returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd35c(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_081dc49c(uint32_t index, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    *(volatile uint8_t *)(uintptr_t)(0x1420A390u + (index << 1)) =
        (uint8_t)index;
    int32_t sx = (int32_t)(int16_t)index;
    uint32_t v = ext_081cd214(0x1420A74Cu + (index << 2), arg1, arg2, arg3);
    ext_08309260(0x08338DBCu, 0x0600F5D8u, 1, index);
    if (v != 0)
        ext_08309260(0x08338DBCu, 0x0600F625u, 1, v);
    uint32_t scaled = 1000u * *(volatile uint8_t *)(uintptr_t)(v + 9);
    uint32_t w = ext_081cd35c(
        *(volatile uint32_t *)(uintptr_t)(0x1420A74Cu + (index << 2)),
        scaled, 0x081DC63Du,
        0x1420A390u + (uint32_t)(sx << 1));
    if (w != 0)
        return ext_08309260(0x08338DBCu, 0x0600F67Au, 1, w);
    *(volatile uint8_t *)(uintptr_t)(0x1420A390u + (index << 1) + 1) = 1;
    return w;
}
