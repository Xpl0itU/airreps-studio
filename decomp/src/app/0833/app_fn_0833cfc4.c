/*
 * app_fn_0833CFC4 -- S865 stock function at 0x0833cfc4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. Each pop step is the render's exact
 * sequence, including the conditional second hop when
 * the popped link lands on the sentinel (list head + 8).
 * The loop stops when an entry's key word equals the
 * reference entry's, and returns the step count.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833cf48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833cfc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    if (*(volatile uint32_t *)(uintptr_t)a1 == 0)
        return 0;
    uint32_t sentinel = a1 + 0x00000008u;
    uint32_t nxt = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = nxt;
    if (nxt == sentinel) {
        nxt = *(volatile uint32_t *)((uint8_t *)(uintptr_t)sentinel + 4);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = nxt;
    }
    uint32_t ref = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) + 12);
    uint32_t i = 0;
    for (;;) {
        nxt = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) + 4);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = nxt;
        if (nxt == sentinel) {
            nxt = *(volatile uint32_t *)((uint8_t *)(uintptr_t)sentinel + 4);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = nxt;
        }
        uint32_t key = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) + 12);
        ext_0833cf48(key, 0x00000024u * i + a0, 0x00000001u, a2);
        i++;
        if (ref == key)
            break;
    }
    return i;
}
