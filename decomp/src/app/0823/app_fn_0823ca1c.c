/*
 * app_fn_0823CA1C -- S865 stock function at 0x0823ca1c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. Four registration calls run in
 * order; the probe result then selects between the
 * constant 0x08339238 and 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1078(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c74c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823ca1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    ext_081d1078(0u, 0x0823C811u, 0u, 0x00000001u);
    ext_081d1078(0x00000001u, 0x0823C871u, 0u, 0x00000001u);
    ext_081d1078(0x00000003u, 0x0823CCE1u, 0u, 0x00000001u);
    ext_081d1078(0x00000004u, 0x0823CCE5u, 0u, 0x00000001u);
    uint32_t v = ext_0823c74c(0x0823C965u, 0x0823CCE5u, 0u, 0x00000001u);
    if (v != 0)
        /* Task OY-B: re-applied OC P1B fix (was reverted) — stock
           tail-calls the log veneer 0x08309260 on this path. */
        return ext_08309260(0x08339238u, 0x0609D290u, 0u, 1u);
    return 0;
}
