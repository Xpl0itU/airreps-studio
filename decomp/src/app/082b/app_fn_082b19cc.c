/*
 * app_fn_082B19CC -- S865 stock function at 0x082b19cc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Copies two fields from the
 * source buffer into the current record (the pointer in
 * the cell at 0x14242400): if bit 4 of the record's byte 7
 * is set it first checks byte 15 -- set means return 0,
 * clear means the record 8 bytes later is the target.
 * The low nibble of byte 7 is merged from the source,
 * ext_08309de0 processes 6 bytes, then bit 4 of byte 7 is
 * set and 1 is returned. Entry a1/a2/a3 are never read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stddef.h>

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
uint32_t fn_082b19cc(uint32_t src, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t rec = *(volatile uint32_t *)(uintptr_t)0x14242400u;
    uint32_t dst = rec;
    if ((*(volatile uint8_t *)(uintptr_t)(rec + 7) & 0x10u) != 0) {
        if ((*(volatile uint8_t *)(uintptr_t)(rec + 15) & 0x10u) != 0)
            return 0;
        dst = rec + 8;
    }
    *(volatile uint8_t *)(uintptr_t)(dst + 6) =
        *(volatile uint8_t *)(uintptr_t)(src + 3);
    uint32_t flags = *(volatile uint8_t *)(uintptr_t)(dst + 7);
    flags = (flags & ~0xFu) | (*(volatile uint8_t *)(uintptr_t)(src + 10) & 0xFu);
    *(volatile uint8_t *)(uintptr_t)(dst + 7) = (uint8_t)flags;
    ext_08309de0(dst, src + 4, 6, flags);
    *(volatile uint8_t *)(uintptr_t)(dst + 7) =
        (uint8_t)(*(volatile uint8_t *)(uintptr_t)(dst + 7) | 0x10u);
    return 1;
}
