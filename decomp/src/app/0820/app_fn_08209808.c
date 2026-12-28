/*
 * app_fn_08209808 -- S865 stock function at 0x08209808.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. With a nonzero entry flag it
 * logs once (id 0x0606BD46) and returns 0. Otherwise it
 * maintains the counter byte at 0x142329E2: a zero counter
 * is recomputed by scanning the 0x27-stride table at the
 * word in 0x142329DC up to the limit byte at 0x142329E0
 * (counting entries whose +31 halfword has bit 0 set),
 * logged (id 0x0606BD9D), and a nonzero count returns
 * (39*count + 1) & 0xFF; a zero count falls through to
 * the closing log (id 0x0606BDE9) and returns 0. Entry
 * a1/a2 are overwritten before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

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
uint32_t fn_08209808(uint32_t flag, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2;
    if (flag != 0) {
        ext_08309260(0x08338CA4u, 0x0606BD46u, 0, arg3);
        return 0;
    }
    uint32_t cur = *(volatile uint8_t *)(uintptr_t)0x142329E2u;
    if (cur == 0) {
        uint32_t lim = *(volatile uint8_t *)(uintptr_t)0x142329E0u;
        uint32_t base = *(volatile uint32_t *)(uintptr_t)0x142329DCu;
        uint32_t i = 0;
        while (i < lim) {
            uint32_t addr = 0x27u * i + base;
            if (*(volatile uint16_t *)(uintptr_t)addr != 0 &&
                (*(volatile uint16_t *)(uintptr_t)(addr + 31) & 1u))
                cur += 1;
            i += 1;
        }
        ext_08309260(0x08338CA4u, 0x0606BD9Du, 1, cur);
        cur &= 0xFFu;
        *(volatile uint8_t *)(uintptr_t)0x142329E2u = (uint8_t)cur;
        if (cur != 0)
            return (39u * cur + 1u) & 0xFFu;
    }
    ext_08309260(0x08338CA4u, 0x0606BDE9u, 1,
                 *(volatile uint8_t *)(uintptr_t)0x142329E2u);
    return 0;
}
