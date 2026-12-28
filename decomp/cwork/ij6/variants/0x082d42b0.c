/*
 * app_fn_082D42B0 -- S865 stock function at 0x082d42b0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Unless the halfword behind the
 * record's +680 pointer equals 0x80, it first probes
 * ext_08309bb0 and submits through ext_082abc2c (with the
 * probe result + 12 on success, the entry arguments on
 * failure), then logs through ext_081fd344. It then looks
 * the record up through ext_082abf4c (0 on a miss) and on
 * a hit submits once or twice more through ext_082abc2c,
 * returning 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abf4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d42b0(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t head = *(volatile uint32_t *)(uintptr_t)(rec + 680);
    uint32_t probe = *(volatile uint16_t *)(uintptr_t)head;
    uint32_t v, c2, c3;
    if (probe == 0x80u) {
        v = rec;
        c2 = arg2;
        c3 = arg3;
    } else {
        v = ext_08309bb0(0x12u, 2, arg2, arg3);
        if (v != 0) {
            ext_082abc2c(v, ~0x7Eu, 0, v + 12);
            c3 = v + 12;
        } else {
            ext_082abc2c(v, arg1, arg2, arg3);
            c3 = arg3;
        }
        v = ext_081fd344(0, 0x0605A662u, 1, c3);
        c2 = 1;
        c3 = 0;
    }
    v = ext_082abf4c(v, arg1, c2, c3);
    if (v == 0)
        return 0;
    ext_082abc2c(v, arg1, c2, c3);
    if (c3 != 0)
        ext_082abc2c(v, arg1, 2, c3 + c2);
    return 1;
}
