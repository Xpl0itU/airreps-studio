/*
 * app_fn_082E3C5C -- S865 stock function at 0x082e3c5c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The frame is retained for three cells
 * the callees share: the pointer cell at +980 and the
 * buffer at +984 (with a word stored at +968). Slot
 * records live at 0x04026C30 + 0x24C*index, the index
 * coming from the byte at field-2 minus 0x1A (field =
 * record + its first halfword). A zero gate byte at
 * slot+2948 skips the main update; a failed
 * ext_082d5294 classification or an out-of-range byte at
 * field+7 fills the slot's +3272/+3273 bytes with 0xFF.
 * The tail reports through ext_08309540 and returns an
 * ext_083098b0 / ext_08309150 result. Entry a3 is
 * overwritten before it is read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5294(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e3028(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309110(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083092a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309540(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309780(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083098b0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082e3c5c(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t field = rec + *(volatile uint16_t *)(uintptr_t)rec;
    uint32_t idx = (*(volatile uint8_t *)(uintptr_t)(field - 2) - 0x1Au) & 0xFFu;
    uint32_t off = idx * 0x24Cu;
    uint32_t slot = 0x04026C30u + off;
    uint32_t gate = *(volatile uint8_t *)(uintptr_t)(slot + 2948);
    if (gate != 0) {
        uint32_t res = ext_082d5294(rec, arg1, arg2, gate);
        if ((int32_t)(res << 30) < 0 ||
            *(volatile uint8_t *)(uintptr_t)(field + 7) > 3) {
            *(volatile uint8_t *)(uintptr_t)(slot + 3272) = 0xFFu;
            *(volatile uint8_t *)(uintptr_t)(slot + 3273) = 0xFFu;
        } else {
            *(volatile uint8_t *)(uintptr_t)(slot + 3272) =
                *(volatile uint8_t *)(uintptr_t)(field + 6);
            *(volatile uint8_t *)(uintptr_t)(slot + 3273) =
                *(volatile uint8_t *)(uintptr_t)(field + 7);
            uint32_t a980 = off + 0xB84u + 0x04026C30u;
            *(volatile uint32_t *)(_frame + 980) = a980;
            ext_08309780(a980, arg1, arg2,
                         *(volatile uint8_t *)(uintptr_t)(field + 7));
            uint32_t v = *(volatile uint8_t *)(uintptr_t)(slot + 3272);
            uint32_t w = *(volatile uint32_t *)(uintptr_t)(0x04026C30u + ((v + 0x56Au) << 2) + 4);
            if (w != 0)
                *(volatile uint32_t *)(uintptr_t)(slot + 3504) = w;
            uint32_t v2 = *(volatile uint8_t *)(uintptr_t)(slot + 3273);
            uint32_t w2 = *(volatile uint32_t *)(uintptr_t)(0x04026C30u + ((v2 + 0x56Eu) << 2) + 4);
            *(volatile uint32_t *)(uintptr_t)(slot + 3508) = w2;
            ext_082e3028(*(volatile uint32_t *)(_frame + 980), arg1, arg2, w2);
            uint32_t last = ext_081fd2b0(off + 0xD90u + 0x04026C30u, arg1, arg2, w2);
            ext_08309500(0x30D40u, 0x04026C30u + off + 0xC04u,
                         (uint32_t)(uintptr_t)(_frame + 984), w2);
            uint32_t w3 = *(volatile uint32_t *)(uintptr_t)(slot + 3164);
            uint32_t rr = ext_083092a0((uint32_t)(uintptr_t)(_frame + 984), w3 + 0x6Cu,
                                       0x04026C30u + off + 0xC44u, w2);
            *(volatile uint32_t *)(uintptr_t)(0x1424609Cu + 4) = 0xFFFFFFFFu;
            ext_08309110(rr, w3 + 0x6Cu, 0xFFFFFFFFu, 0x1424609Cu);
            ext_08309540(0x060D1F71u, 2, last,
                         *(volatile uint32_t *)(_frame + 984));
        }
    }
    *(volatile uint32_t *)(_frame + 968) =
        *(volatile uint8_t *)(uintptr_t)(slot + 2965);
    uint32_t idx2 = (*(volatile uint8_t *)(uintptr_t)(field - 2) - 0x1Au) & 0xFFu;
    uint32_t b3 = *(volatile uint8_t *)(uintptr_t)(slot + 3272);
    ext_08309540(0x060D1FCAu, 3, idx2, b3);
    uint32_t b4 = *(volatile uint8_t *)(uintptr_t)(field + 10);
    if (b4 != 0)
        return ext_083098b0(rec, 0, idx2, b4);
    return ext_08309150(rec, 3, idx2, b4);
}
