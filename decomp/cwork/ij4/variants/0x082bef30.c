/*
 * app_fn_082BEF30 -- S865 stock function at 0x082bef30.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame slots are dead (the one
 * mid-body frame store is never read back), so no frame
 * is retained. The state-0 arm's shift of the clz result
 * is transcribed as the render computes it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bef30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    uint32_t st = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t glob = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    if (st == 0) {
        uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 5);
        uint32_t sh = (b5 ? (uint32_t)__builtin_clz(b5) : 32u) >> 5;
        (void)sh;
        ext_082d31c8(glob + 0x000002E8u, a0, 0x00000001u, 0x00000054u);
        *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)0x00000001u;
        return 1;
    }
    if (st == 1) {
        uint32_t node = ext_082abd14(0x00000015u, 0x0000000Du, a2, st);
        if (node == 0)
            return 2;
        uint32_t dst = node + *(volatile uint16_t *)(uintptr_t)node;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 2) = (uint8_t)0u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 3) =
            *(volatile uint16_t *)(uintptr_t)
                *(volatile uint32_t *)((uint8_t *)(uintptr_t)
                    *(volatile uint32_t *)(uintptr_t)0x14242DCCu + 680);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 5) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 559);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 6) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 560);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 7) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)glob + 564);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 11) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)glob + 568);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 15) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)glob + 572);
        uint32_t last = *(volatile uint32_t *)((uint8_t *)(uintptr_t)glob + 576);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 19) = last;
        ext_082abc2c(node, 0x0000000Du, last, dst);
        return 0;
    }
    ext_08267dd4(0x0832E881u, 0x0832FEFDu, 0x0000050Du, st);
    return 1;
}
