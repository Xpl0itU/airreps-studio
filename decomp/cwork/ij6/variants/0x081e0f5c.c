/*
 * app_fn_081E0F5C -- S865 stock function at 0x081e0f5c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained: the
 * +984/+988 slots carry the per-bit words and the
 * +976/+980 slots take the fc6 records. It logs the word
 * pair at 0x1420AD70 through ext_08309260, then for each
 * bit position 0..63 rotates a single-bit mask across
 * the pair and, when the masked combination is nonzero,
 * either submits the position through ext_081e100c (up
 * to 0x1B) or logs it through ext_08309260 and records
 * it through ext_08308db0. Returns the first word.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e100c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_081e0f5c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    uint32_t w0 = *(volatile uint32_t *)(uintptr_t)0x1420AD70u;
    uint32_t w1 = *(volatile uint32_t *)(uintptr_t)(0x1420AD70u + 4);
    ext_08309260(0x08339318u, 0x06013954u, 0, arg3);
    uint32_t i = 0;
    while (i != 0x40u) {
        uint32_t rot = (1u << ((i - 0x20u) & 0xFFu)) |
                       (1u >> ((0x20u - i) & 0xFFu));
        uint32_t a = rot & w1;
        uint32_t b = (1u << (i & 0xFFu)) & w0;
        *(uint32_t *)(_frame + 984) = b;
        *(uint32_t *)(_frame + 988) = a;
        uint32_t comb = *(uint32_t *)(_frame + 984) |
                        *(uint32_t *)(_frame + 988);
        if (comb != 0) {
            if ((i & 0xFFu) > 0x1Bu) {
                ext_08309260(0x08338EF0u, 0x0601398Eu, 1, i);
                *(uint32_t *)(_frame + 980) = 11u * i + 0x1420AC89u;
                *(uint32_t *)(_frame + 976) = 0x0830A4E4u;
                ext_08308db0(0x08338EF0u, 0x0830CA94u, 0x328u, 1);
            } else {
                ext_081e100c(i, 0x06013954u, b, i & 0xFFu);
            }
        }
        i += 1;
    }
    return w0;
}
