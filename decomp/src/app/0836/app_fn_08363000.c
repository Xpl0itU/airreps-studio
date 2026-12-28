/*
 * app_fn_08363000 -- S865 stock function at 0x08363000.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's one mid-body frame store is dead
 * (never read back), so no frame is retained. The four
 * block copies and the field copies are transcribed in
 * the render's order; the return value is the final block
 * copy's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08363000(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    ext_08342ba0(a0 + 0x00000102u, a1 + 0x00000102u, 0x00000012u, a3);
    ext_08342ba0(a0 + 0x00000114u, a1 + 0x00000114u, 0x00000008u, a3);
    ext_08342ba0(a0 + 0x0000011Cu, a1 + 0x0000011Cu, 0x0000001Cu, a3);
    ext_08342ba0(a0 + 0x00000138u, a1 + 0x00000138u, 0x00000008u, a3);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) + 8) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) + 8);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) + 15) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) + 15);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 252) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 252);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 244) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 244);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 240) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 240);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 247) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 247);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 241) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 241);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 245) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 245);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 2) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 2);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 364) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 364);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 362) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 362);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 363) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 363);
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)0x142423EFu;
    if (flag != 0) {
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 420) =
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 420);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 422) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 422);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 423) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 423);
        ext_08366168(0x00000001u, 0x060D282Du, 0x00000002u, flag);
    }
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 408) = 0xFFFFFFFFu;
    return ext_08342ba0(a0 + 0x00000150u, a1 + 0x00000150u, 0x00000006u,
                        0xFFFFFFFFu);
}
