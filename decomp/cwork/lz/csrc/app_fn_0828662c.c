/*
 * app_fn_0828662C -- S865 stock function at 0x0828662c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record stores are dead
 * (never read back, no address escapes), so no frame is
 * retained. The return value is the packed word, as the
 * render's tail leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828662c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t packed = ((0x00FFFF00u & (a0 << 8)) | a1) | 0x2C000000u;
    ext_081fc2e4(0x0830F7BFu, 0x06039CD1u, 0x00000004u, a0);
    return ext_08282cb4(packed, a0, a2, 0x08286315u);
}
