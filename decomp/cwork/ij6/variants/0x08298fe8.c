/*
 * app_fn_08298FE8 -- S865 stock function at 0x08298fe8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the entry words spilled at _frame + 1008/+1012 form the
 * byte buffer whose +5/+6/+7 bytes are read back and
 * whose address is passed to the register calls. A
 * fixed register-programming sequence through
 * ext_083093c0 / ext_081fd318 / ext_081fd32c /
 * ext_081fd31c / ext_081fd1ae / ext_08309d90: it masks
 * the word at 0x14208918 to 5 bits (0xE when zero),
 * submits the buffer bytes at +6/+5/+7 (sign-extended,
 * clamped to 0x1F, or 0xF / 0x1B for negative bytes),
 * sets bit 0x20 of the 0x14208918 byte twice, and
 * finishes with the ext_08309d90(1) result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd1ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd318(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd31c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd32c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083093c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08298fe8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1008) = arg0;
    *(uint32_t *)(_frame + 1012) = arg1;
    uint32_t F = (uint32_t)(uintptr_t)(_frame + 1008);

    ext_083093c0(0xCu, 3, 3, 1);
    ext_083093c0(0x22u, 0, 0, 1);
    ext_081fd1ae(0xD7u, 0, 0, 1);
    ext_083093c0(0x22u, 0, 0, 0);
    ext_083093c0(0xCu, 3, 3, 0);
    ext_081fd318(0xDu, 0x14208918u, 1, 0);
    uint32_t m = *(volatile uint32_t *)(uintptr_t)0x14208918u & 0x1Fu;
    if (m == 0x1Fu)
        m = 0xEu;
    *(volatile uint32_t *)(uintptr_t)0x14208918u = m;
    ext_081fd32c(0, 0x14208918u, 1, m);
    ext_081fd318(0xAu, F + 6, 1, m);
    uint32_t b6 = *(uint8_t *)(_frame + 1014);
    uint32_t v6 = (b6 < 0x80u) ? (b6 & 0x1Fu) : 0xFu;
    ext_083093c0(0x21u, 4, 0, v6);
    uint32_t rb = *(volatile uint8_t *)(uintptr_t)0x14208918u;
    ext_083093c0(0x23u, 5, 0, rb | 0x20u);
    rb = *(volatile uint8_t *)(uintptr_t)0x14208918u;
    ext_083093c0(0x24u, 5, 0, rb | 0x20u);
    ext_081fd318(9, F + 5, 1, rb | 0x20u);
    uint32_t b5 = *(uint8_t *)(_frame + 1013);
    uint32_t v5 = (b5 < 0x80u) ? (b5 & 0x1Fu) : 0xFu;
    ext_081fd32c(v5, F + 5, 1, (uint32_t)(int32_t)(int8_t)b5);
    ext_081fd318(0xBu, F + 7, 1, (uint32_t)(int32_t)(int8_t)b5);
    uint32_t b7 = *(uint8_t *)(_frame + 1015);
    uint32_t v7 = (b7 < 0x80u) ? (b7 & 0x1Fu) : 0x1Bu;
    uint32_t s7 = (uint32_t)(int32_t)(int8_t)b7;
    ext_081fd31c(v7, F + 7, 1, s7);
    ext_08309d90(0, F + 7, 1, s7);
    ext_081fd1ae(0x3E8u, F + 7, 1, s7);
    return ext_08309d90(1, F + 7, 1, s7);
}
