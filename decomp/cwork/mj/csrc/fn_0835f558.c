/*
 * app_fn_0835F558 -- S865 stock function at 0x0835f558.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The signed test on the
 * sign-extended byte at 0x04025B98 + 340 is the render's
 * (fN == fV) branch on (value - 0). The final call's
 * fourth argument is the entry a3, which the render
 * preserves through its frame save area.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08347138(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835f558(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint32_t hw0 = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t base = a0 + hw0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base - 2);
    uint32_t hw2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 2);
    uint32_t ret = ext_08366168(1u, 0x060D01E6u, 1u, hw2);
    uint32_t prod = 0x1B4u * b + 0x04025B98u;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)prod + 1412);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)w + 192) = hw2 << 1;
    int32_t s8 = *(volatile int8_t *)((uint8_t *)(uintptr_t)0x04025B98u
                                     + 340);
    if (s8 >= 0)
        return ret;
    uint32_t buf = ext_08364e20(0xCu, w, 0x04025B98u, (uint32_t)s8);
    if (buf == 0)
        return 0;
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)buf;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)buf + hw) = 0x00090008u;
    uint32_t e = buf + hw;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)e + 4) = 0x23u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)e + 6) = 8u;
    uint32_t hw2b = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 2);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)e + 8) = hw2b;
    ext_08347138(0x14245EA8u, buf, hw2b, e);
    return ext_08366168(1u, 0x060D0223u, 0u, a3);
}
