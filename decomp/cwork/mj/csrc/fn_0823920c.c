/*
 * app_fn_0823920C -- S865 stock function at 0x0823920c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained for the count word at
 * frame + 1004, which is zeroed, passed to the callee and
 * read back. The four size fields are rounded up to a
 * multiple of four in the render's order and their total
 * is stored through the second argument.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ee9b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ee9d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823920c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = a0;
    *(uint32_t *)(_frame + 1004) = a1;
    *(uint32_t *)(_frame + 1008) = a2;
    if (a0 == 0)
        return 0xFFFFFFFFu;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 52) == 0)
        return 0xFFFFFFFFu;
    *(volatile uint32_t *)(_frame + 1004) = 0u;
    uint32_t slot = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 56) != 0)
        ext_082ee9b8(slot, a0 + 0x00000030u, a0 + 0x00000024u, a0 + 0x00000028u);
    else
        ext_082ee9d8(slot, a0 + 0x00000030u, a0 + 0x00000024u, a0 + 0x00000028u);
    uint32_t cnt = *(volatile uint32_t *)(_frame + 1004);
    uint32_t f36 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36);
    uint32_t f40 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 40);
    uint32_t f48 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 48);
    uint32_t a1v = (cnt + 3) & ~0x00000003u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 44) = a1v;
    uint32_t b = (f48 + 3) & ~0x00000003u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 48) = b;
    uint32_t c = (f36 + 3) & ~0x00000003u;
    uint32_t d = (f40 + 3) & ~0x00000003u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36) = c;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 40) = d;
    *(volatile uint32_t *)(uintptr_t)a1 = b + c + a1v + d;
    return 0;
}
