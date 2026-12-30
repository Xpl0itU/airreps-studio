/*
 * app_fn_08254A7C -- S865 stock function at 0x08254a7c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame slots are dead (stored but
 * never read back, and the frame address never escapes),
 * so no frame is retained. The zero path returns the
 * constant the render leaves in the return register,
 * transcribed exactly.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08254a7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_08309830(0x00000002u, a1, a2, a3);
    if (v == 0)
        return ext_08309e10(0x08339008u, 0x060AFBDDu, 0u, 0u);
    *(volatile uint16_t *)(uintptr_t)v = (uint16_t)a0;
    ext_0824079c(0u, 0x00000003u, 0x00000002u, 0xFFFFu);
    uint32_t r = ext_08309260(0x08339008u, 0x060AFB99u, 0x00000002u, a0);
    /* stock calls the 0x08309260 veneer with a plain bl;
     * keep the compiled form a call, not a sibcall into
     * the veneer */
    __asm__ volatile ("" : "+r"(r));
    return r;
}
