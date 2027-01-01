/*
 * app_fn_0825D288 -- S865 stock function at 0x0825d288.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The two early exits are the
 * render's own: a0 non-zero with mode byte 1 returns a0;
 * a0 zero with mode byte 0 returns 0 without the chain.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08240ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240e98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d1f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244074(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825d288(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t M = 0x14207D1Eu;
    uint32_t mode = *(volatile uint8_t *)(uintptr_t)M;
    if (a0 != 0 && mode == 1)
        return a0;
    if (a0 == 0 && mode == 0)
        return 0;
    *(volatile uint8_t *)(uintptr_t)M = (uint8_t)a0;
    ext_08309260(0x08339008u, 0x060B8FC6u, 1u, a0);
    ext_08240ac4(a0, 0x060B8FC6u, 1u, a0);
    ext_08240e98(a0, 0x060B8FC6u, 1u, a0);
    ext_0825d1f0(a0, 0x060B8FC6u, 1u, a0);
    if (a0 == 0)
        return 0;
    /* P1-L5A: on the a0 != 0 path stock exits by tail call
     * to 0x8244074 with r0 = 0, r1 = 0 (r1 is live in the
     * target; r2/r3 are dead there). */
    return ext_08244074(0u, 0u, a2, a3);
}
