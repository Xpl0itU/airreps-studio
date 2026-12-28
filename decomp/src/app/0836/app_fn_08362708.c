/*
 * app_fn_08362708 -- S865 stock function at 0x08362708.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The argument registers the later
 * callees receive (0x100D, the sub-object pointer) are
 * unchanged by the earlier calls and are passed
 * literally. The return value is the last callee's
 * result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834b45c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835f008(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361ca4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08362d14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364cc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08362708(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x04025B98u + 0x100D) =
        (uint8_t)(*(volatile uint8_t *)((uint8_t *)(uintptr_t)0x04025B98u
                                        + 0x100D) + 1);
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 15) = (uint8_t)1u;
    ext_08362d14(a0, a1, 0x0000100Du, p);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x04025B98u + 184) =
        (uint8_t)0u;
    ext_0835f008(a0, a1, 0x0000100Du, p);
    ext_08364cc4(a0 + 0x0000011Cu, 0x0000000Au, 0x0000100Du, p);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    ext_08361ca4(0x00000001u, b, 0x0000100Du, p);
    uint32_t z = ext_0834b45c(*(volatile uint8_t *)(uintptr_t)a0, b,
                              0x0000100Du, p);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 50) = (uint16_t)0u;
    return z;
}
