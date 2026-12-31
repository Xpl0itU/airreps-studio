/*
 * app_fn_0833FA28 -- S865 stock function at 0x0833fa28.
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

uint32_t ext_0833bce4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833f950(uint32_t, uint32_t, uint32_t, uint32_t, float);
uint32_t fn_0833fa28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t p = *(volatile uint32_t *)(uintptr_t)0x14206DA8u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 20) = 1u;
    uint32_t q = *(volatile uint32_t *)(uintptr_t)0x1422F668u;
    /* OC fix (NX R3 F15a): both exits converge on
     * 0x0833FA4C and tail-call 0x0833BCE4 at 0x0833FA50.
     * On the gate-zero exit the registers are r0=a0,
     * r1=0 (the gate word), r2=1, r3=the gate cell
     * address. */
    if (q == 0) return ext_0833bce4(a0, 0u, 1u, 0x1422F668u);
    *(volatile uint32_t *)(uintptr_t)0x1422F668u = 0u;
    /* OC fix (NX R3 F15b): stock loads s0 from the float
     * cell at 0x14206DA0 (vldr s0, [r3] at 0x0833FA40)
     * before calling 0x0833F950, whose body multiplies
     * s0. The float parameter carries it (hard-float
     * ABI: first FP argument lands in s0). */
    float fv = *(volatile float *)(uintptr_t)0x14206DA0u;
    uint32_t r = ext_0833f950(0x3E8u, 1u, 1u, 0x14206DA0u, fv);
    return ext_0833bce4(r, 1u, 1u, 0x14206DA0u);
}
