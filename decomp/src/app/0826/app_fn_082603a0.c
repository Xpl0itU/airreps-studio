/*
 * app_fn_082603A0 -- S865 stock function at 0x082603a0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame store is
 * a dead save (no frame pointer escapes), so the frame is
 * dropped. Returns 0x31.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082219fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825f724(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309920(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082603a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    if (a0 == 0)
        ext_08267e20(0x060BCDB6u + 0x5Cu, 0x060BCDB6u, 0x04F9u, a3);
    ext_08309260(0x08339008u, 0x060BCE18u, 0u, a3);
    /* P1-L5A: stock passes a fifth, stack argument
     * 0x0825F9B1 (a code address) at [sp] to 0x8309920. */
    uint32_t t = ext_08309920(0x08317FDBu, 0x1770u, 0u, 0u, 0x0825F9B1u);
    *(volatile uint32_t *)(uintptr_t)0x1423B3D8u = t;
    uint32_t u = ext_082219fc(t, 0x1770u, 0u, 0x1423B3D8u);
    ext_0825f724(u, 0x1770u, 0u, 0x1423B3D8u);
    /* P1-L5A: stock exits by tail call to 0x81fa474 with
     * r0 = 0x31, r1 = 0x14208150 (r2/r3 dead at target). */
    return ext_081fa474(0x31u, 0x14208150u, 0u, 0x1423B3D8u);
}
