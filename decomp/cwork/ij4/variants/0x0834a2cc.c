/*
 * app_fn_0834A2CC -- S865 stock function at 0x0834a2cc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block scaffolding transcribed to the plain
 * conditional they evaluate to; behaviour transcribed
 * block by block. The render's frame spill slots are
 * dead, so no frame is retained. The callee's first
 * argument is the entry a3, as the render leaves it in
 * the first argument register.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834ae68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834a2cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_0834ae68(a3, a1, a2, a3);
    uint32_t d = v - a1;
    if ((0x0FFF0000u & d) != 0) {
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint16_t)1u;
        return v;
    }
    uint32_t q = (d >> 2) & 0x00003FFFu;
    int32_t s = (int32_t)((q - a2) << 16) >> 16;
    if (s >= 0)
        s = (int32_t)(q << 16) >> 16;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint16_t)s;
    return v;
}
