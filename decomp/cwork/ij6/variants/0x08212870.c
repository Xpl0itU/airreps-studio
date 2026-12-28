/*
 * app_fn_08212870 -- S865 stock function at 0x08212870.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Fetches the record for id
 * 0xA00 via ext_082124a4; two flag bits in the record
 * (bit 0 of the halfword at +14, bit 6 of the byte at
 * +16) gate a notification call to ext_0820e4b2, after
 * which the record's +4 field is returned; on any earlier
 * exit the record pointer itself (or 0) is returned. The
 * entry a0 is overwritten before it is read; a1/a2/a3 are
 * only forwarded to callees.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082124a4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08212870(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0;
    uint32_t rec = ext_082124a4(0xA00u, arg1, arg2, arg3);
    if (rec == 0)
        return 0;
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(rec + 14);
    if ((hw & 1u) == 0)
        return rec;
    uint32_t byte16 = *(volatile uint8_t *)(uintptr_t)(rec + 16);
    if ((byte16 & 0x40u) == 0)
        return rec;
    uint32_t field = *(volatile uint32_t *)(uintptr_t)(rec + 4);
    ext_0820e4b2(0x08310E50u, arg1, hw << 31, byte16 << 25);
    return field;
}
