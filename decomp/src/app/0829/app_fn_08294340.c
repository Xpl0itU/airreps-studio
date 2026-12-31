/*
 * app_fn_08294340 -- S865 stock function at 0x08294340.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 *
 * Task OI (2026-12-31): stock calls 0x0826be5c (bl), then
 * tail-branches (pop {r4, lr}; b.w) to 0x082832ec with
 * r0 = that call's result, r1 = 0x0602A89D, r2 = 1 and
 * r3 = the first halfword read. The render tail-called
 * 0x0826be5c itself and dropped the second hop; restored
 * here (NX-OA §3).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826be5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294340(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_082832d0(a0, a1, a2, a3);
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 - 2);
    ext_081fc2e4(0x0830F7C8u, 0x0602A89Du, 1u, h);
    uint32_t h2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 - 2);
    uint32_t v = ext_0826be5c(a0 - h2, 0x0602A89Du, 1u, h);
    return ext_082832ec(v, 0x0602A89Du, 1u, h);
}
