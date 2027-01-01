/*
 * app_fn_082131D4 -- S865 stock function at 0x082131d4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record store on the match
 * path is dead, so no frame is retained. The scan walks
 * four 0x18-stride entries comparing the word at +16;
 * a match logs and returns the entry address, otherwise
 * the first argument is returned unchanged.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082131d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t p = 0x14233018u;
    for (uint32_t i = 0;; i++) {
        if (i == 4)
            return a0;
        uint32_t v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 16);
        p += 0x00000018u;
        if (v == a0) {
            ext_08309260(0x08339484u, 0x060762F0u, 0x00000002u, i);
            /* OC Phase 1 (NX R1 F16): stock tail-branches
             * via 0x0820e48e to the clear routine with
             * (entry, 0, 0x18, entry + 0x18); the entry
             * stays live without it. Restore the call. */
            uint32_t entry = 0x00000018u * i + 0x14233018u;
            return ext_0820e48e(entry, 0u, 0x00000018u, entry + 0x00000018u);
        }
    }
}
