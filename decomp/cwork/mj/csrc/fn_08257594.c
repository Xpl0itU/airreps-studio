/*
 * app_fn_08257594 -- S865 stock function at 0x08257594.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record store is dead, so no
 * frame is retained. The two arms differ only in the
 * notify call's second argument (2 when the flag was
 * already set, 1 when this call sets it), as the render
 * leaves them. The return value is the log call's result,
 * or the first argument when the state word is clear.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08257594(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x1423B1C0u
                                          + 4);
    if (cur == 0)
        return a0;
    uint32_t flag = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1423B1C0u
                                          + 8);
    uint32_t mode;
    if (flag != 0) {
        mode = 2;
    } else {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1423B1C0u + 8) =
            (uint8_t)1u;
        mode = 1;
    }
    uint32_t u = ext_08309ea0(a0, a1, a2, a3);
    uint32_t v = ext_08309850(cur, mode, u, 0u);
    uint32_t s = ext_08309260(0x08338F98u, 0x060B37F1u, 0x00000001u, v);
    if (v == 0)
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1423B1C0u + 8) =
            (uint8_t)0u;
    return s;
}
