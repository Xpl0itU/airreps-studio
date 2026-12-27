/*
 * app_fn_0826EF6C -- S865 stock function at 0x0826ef6c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826ec20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826ef6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t w57 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 57);
    if (w57 != 0x20060000u) return 0u;
    uint8_t fbuf[24];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 24; zp++) *zp = 0;
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    uint32_t div = (b1 == 2u) ? 0x12u : 4u;
    uint32_t n = (((a2 - 2u) / div) & 0xFFu) - 1u;
    uint32_t endp = a1 + 2u + div * n;
    ext_08283798((uint32_t)(uintptr_t)(fbuf + 6), endp, 2u, n);
    uint32_t w85 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 85);
    uint32_t f982 = *(uint16_t *)(fbuf + 6);
    uint32_t w4 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(uint16_t *)(fbuf + 16) = (uint16_t)a2;
    *(uint16_t *)(fbuf + 18) = (uint16_t)w4;
    *(uint32_t *)(fbuf + 20) = a1;
    if (w85 == f982) {
        return ext_081fd558(w57, 0u, (uint32_t)(uintptr_t)(fbuf + 16), f982);
    }
    *(uint8_t *)(fbuf + 8) = 4u;
    *(uint16_t *)(fbuf + 11) = (uint16_t)w85;
    *(uint16_t *)(fbuf + 9) = (uint16_t)(f982 + 1u);
    ext_0826ec20(w4, (uint32_t)(uintptr_t)(fbuf + 8), w85, f982 + 1u);
    return ext_081fd558(w57, 0x81u, (uint32_t)(uintptr_t)(fbuf + 16),
                        f982 + 1u);
}
