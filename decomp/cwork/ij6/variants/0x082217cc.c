/*
 * app_fn_082217CC -- S865 stock function at 0x082217cc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the 8-byte entry copy at _frame + 984 is a real call
 * buffer for ext_083056a8. The table at 0x142347F1 holds a
 * count byte followed by 8-byte entries; each entry is
 * copied to the frame and, when the probe is non-null,
 * checked through ext_083056a8, with a match on the byte
 * at _frame + 991 against the tag byte setting the found
 * flag. The scan ends with the ext_08309260 log call and
 * returns the flag. a2/a3 are unused and stay neutral
 * (2 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_082217cc(uint32_t probe, uint32_t tag_byte, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame;
    uint32_t found = 0;
    uint32_t idx = 0;
    while (*(volatile uint8_t *)(0x142347F1u) > idx) {
        uint8_t *entry = (uint8_t *)(uintptr_t)(0x142347F1u + 1 + (idx << 3));
        *(uint32_t *)(_frame + 984) = *(volatile uint32_t *)entry;
        *(uint32_t *)(_frame + 988) = *(volatile uint32_t *)(entry + 4);
        if (probe != 0) {
            uint32_t r = ext_083056a8(probe, (uint32_t)(uintptr_t)(_frame + 985), 6,
                                      (uint32_t)(uintptr_t)(_frame + 992));
            if (r == 0 && *(volatile uint8_t *)(_frame + 991) == tag_byte)
                found = 1;
        }
        idx++;
    }
    ext_08309260(0x08338C88u, 0x060853D3u, 1, found);
    return found;
}
