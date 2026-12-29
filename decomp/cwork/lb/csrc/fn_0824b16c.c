/*
 * app_fn_0824B16C -- S865 stock function at 0x0824b16c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: three destination slots
 * inside the frame record at frame + 992 are passed to
 * the copy callee, and the first of them is passed again
 * to the final callee. Every callee's fourth argument is
 * the entry a3, unchanged throughout.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08255668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824b16c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t flag_addr = 0x1423AE24u;
    if (*(volatile uint8_t *)(uintptr_t)flag_addr != 0)
        ext_08309260(0x08339008u, 0x060A5E07u, 0u, a3);
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 992);
    ext_08309de0(rec + 0x00000004u, 0x1423AE32u, 0x00000006u, a3);
    ext_08309de0(rec + 0x0000000Au, 0x1423AE7Eu, 0x00000006u, a3);
    ext_08309de0(rec + 0x00000010u, 0x1423AECAu, 0x00000006u, a3);
    uint32_t res = ext_08255668(0x00000016u, 0u, rec + 0x00000004u, 0x00000012u);
    if (res == 0)
        *(volatile uint8_t *)(uintptr_t)flag_addr = (uint8_t)0x00000001u;
    return res;
}
