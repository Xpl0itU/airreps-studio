/*
 * app_fn_082B9A88 -- S865 stock function at 0x082b9a88.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Builds a small record at the
 * destination: a 0x23 tag at the offset given by the
 * destination's first halfword, then three payload bytes
 * derived from the source record (its +132 byte, a
 * one-hot byte from its +134 shift count, and a scaled
 * global from 0x14242326 plus the source byte at
 * +120+shift). Returns the destination. Entry a2/a3 are
 * overwritten before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082b9a88(uint32_t dst, uint32_t src, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    ext_082cf634(*(volatile uint8_t *)(uintptr_t)(src + 4), 0, 4, dst);
    uint32_t len = *(volatile uint16_t *)(uintptr_t)dst;
    *(volatile uint8_t *)(uintptr_t)(dst + len) = 0x23u;
    uint32_t out = dst + len;
    *(volatile uint8_t *)(uintptr_t)(out + 2) =
        *(volatile uint8_t *)(uintptr_t)(src + 132);
    uint32_t shift = *(volatile uint8_t *)(uintptr_t)(src + 134);
    *(volatile uint8_t *)(uintptr_t)(out + 1) = (uint8_t)sh_lsl(1u, shift);
    int32_t adj = (int32_t)*(volatile int16_t *)(uintptr_t)(0x142422A4u + 130) / 10;
    adj += *(volatile uint8_t *)(uintptr_t)(src + shift + 120);
    *(volatile uint8_t *)(uintptr_t)(out + 3) = (uint8_t)adj;
    return dst;
}
