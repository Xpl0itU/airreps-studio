/*
 * app_fn_082A7B70 -- S865 stock function at 0x082a7b70.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The null-lookup path returns 1; the
 * working path returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08298fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a7b70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t v = ext_082abdb2(0x00002018u, 0x00000009u, a2, a3);
    if (v == 0)
        return 1;
    uint32_t e = v + *(volatile uint16_t *)(uintptr_t)v + 6;
    ext_08298fc4(e, 0x00000008u, a2, a3);
    ext_08309150(a0, 0x00000008u, a2, a3);
    ext_082abc2c(v, 0x00000008u, a2, a3);
    return 0;
}
