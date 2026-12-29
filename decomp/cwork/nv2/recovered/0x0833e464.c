/*
 * app_fn_0833E464 -- S865 stock function at 0x0833E464.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. On the a0 == 0 path the
 * render's first call also overwrites the argument
 * registers the second call then receives; both calls
 * are transcribed with the values the render holds. The
 * render's final byte load at a0 + 70 feeds no consumer
 * and is kept only as a load. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833e424(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833e464(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v;
    if (a0 == 0) {
        ext_083401c0(0x06016561u, 0x06016527u, 0x71Du, a3);
        v = ext_0833e424(0u, 0x06016527u, 0x71Du, a3);
    } else {
        v = ext_0833e424(a0, a1, a2, a3);
    }
    (void)*(volatile uint8_t *)(uintptr_t)(a0 + 70u);
    return v;
}
