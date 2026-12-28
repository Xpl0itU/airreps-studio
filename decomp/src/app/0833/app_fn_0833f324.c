/*
 * app_fn_0833F324 -- S865 stock function at 0x0833f324.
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

uint32_t ext_0833fd60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08340150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833f324(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    const uint32_t g = 0x14206D9Cu;
    const uint32_t ra = 0x0402463Cu;
    const uint32_t rb = 0x04024640u;
    const uint32_t rc = 0x04024638u;
    uint32_t r0v = a0;
    if (*(volatile uint32_t *)(uintptr_t)g == 0)
        r0v = ext_083401c0(0x06017CF6u + 0x4Fu, 0x06017CF6u, 0x228u, 0u);
    uint32_t c2 = *(volatile uint32_t *)(uintptr_t)g;
    uint32_t nv = c2 - 1u;
    *(volatile uint32_t *)(uintptr_t)g = nv;
    if (nv != 0) return r0v;
    ext_0833fd60(1u, ra, c2, a3);
    uint32_t t = ext_08340150(
        *(volatile uint32_t *)(uintptr_t)rc,
        *(volatile uint32_t *)(uintptr_t)ra, rb, a3);
    int ok = *(volatile uint32_t *)(uintptr_t)rb > 0x46u
        && *(volatile uint32_t *)(uintptr_t)0x14208658u > 0x018CBA80u;
    if (ok) {
        uint32_t cnt = *(volatile uint32_t *)(uintptr_t)0x04024648u + 1u;
        if (cnt >= 0x14u) cnt = 0;
        *(volatile uint32_t *)(uintptr_t)0x04024648u = cnt;
        *(volatile uint32_t *)(uintptr_t)rc = 0u;
        *(volatile uint32_t *)(uintptr_t)ra = 0u;
        *(volatile uint32_t *)(uintptr_t)rb = 0u;
        return t;
    }
    *(volatile uint32_t *)(uintptr_t)rc = 0u;
    *(volatile uint32_t *)(uintptr_t)ra = 0u;
    *(volatile uint32_t *)(uintptr_t)rb = 0u;
    return 0;
}
