/*
 * app_fn_081D7498 -- S865 stock function at 0x081d7498.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A channel selector: values
 * 1/2/4/8 of the entry selector store the a1/a2 pair into
 * the descriptor block at 0x14209F80 (offsets
 * 76/124/172/220, second word 20 bytes later) and submit
 * the packed pair through ext_081d9428, returning 0; all
 * other values log through ext_08309e10 and return
 * 0xFFFFFFFE. The entry a3 is overwritten before it is
 * read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081d7498(uint32_t sel, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint32_t idx = sel - 1;
    if (idx <= 7u) {
        uint32_t off;
        switch (idx) {
        case 0: off = 76; break;
        case 1: off = 124; break;
        case 3: off = 172; break;
        case 7: off = 220; break;
        default: off = 0xFFFFFFFFu; break;
        }
        if (off != 0xFFFFFFFFu) {
            *(volatile uint32_t *)(uintptr_t)(0x14209F80u + off) = arg1;
            *(volatile uint32_t *)(uintptr_t)(0x14209F80u + off + 20) = arg2;
            ext_081d9428(0x22u, sel & 0xFFFFu,
                         (arg1 & 0xFFFFu) | (arg2 << 16), 0);
            return 0;
        }
    }
    ext_08309e10(0x08339318u, 0x0600A29Eu, 1, sel);
    return ~1u;
}
