/*
 * app_fn_081E180C -- S865 stock function at 0x081e180c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the block at _frame + 968 is a real call buffer for
 * ext_08309fb0 and its +988 slot is reloaded afterwards.
 * It submits the frame block, then updates the flag byte
 * at 0x1420B080 + a1: the bit (1 << a0, byte
 * sign-extended) is cleared from the byte when set,
 * otherwise the byte is kept. It clears the byte at
 * 0xA2030C50, pulses ext_08308fc0, sets or clears the
 * (1 << (3*a1)) bit of the word at 0xA21103B0 by the
 * updated flag byte, sets the 0xA2030C50 byte, pulses
 * ext_08308fc0 again and submits the frame slot through
 * ext_0830a390; on success it records the frame block
 * and logs through ext_08309260, returning its result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081e180c(uint32_t arg0, uint32_t index, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    ext_08309fb0((uint32_t)(uintptr_t)(_frame + 968) + 0x14u, index, arg2, arg3);
    uint32_t mask = 1u << ((index << 3) & 0xFFu);
    if (((index << 3) & 0xFFu) >= 32u)
        mask = 0;
    uint32_t sh = (arg0 & 0xFFu) >= 32u ? 0u : (1u << (arg0 & 0xFFu));
    int32_t s = (int32_t)(int8_t)(sh << 24 >> 24);
    uint32_t byte = *(volatile uint8_t *)(uintptr_t)(0x1420B080u + index);
    uint32_t nb = (arg2 == 1) ? ((uint32_t)(s | (int32_t)byte) & 0xFFu)
                              : (byte & ~(uint32_t)s);
    *(volatile uint8_t *)(uintptr_t)(0x1420B080u + index) = (uint8_t)nb;
    *(volatile uint8_t *)(uintptr_t)0xA2030C50u = 0;
    ext_08308fc0(3, index, arg2, 0);
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)(0x1420B080u + index);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0xA21103B0u;
    w = (b2 != 0) ? (w | mask) : (w & ~mask);
    *(volatile uint32_t *)(uintptr_t)0xA21103B0u = w;
    *(volatile uint8_t *)(uintptr_t)0xA2030C50u = 1;
    ext_08308fc0(3, index, w, 1);
    uint32_t v = ext_0830a390(*(uint32_t *)(_frame + 988), index, w, 1);
    if (v == 0)
        return v;
    *(uint32_t *)(_frame + 968) = index;
    *(uint32_t *)(_frame + 972) = arg2;
    *(uint32_t *)(_frame + 976) =
        *(volatile uint8_t *)(uintptr_t)(0x1420B080u + index);
    return ext_08309260(0x08339318u, 0x06013DC3u, 4, arg0);
}
