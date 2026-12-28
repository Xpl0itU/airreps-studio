/*
 * app_fn_082E53E4 -- S865 stock function at 0x082e53e4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame stores are explicit
 * zero stores to slots nothing reads, so no frame is
 * retained. Masks the flags word of the sub-record at
 * obj+12 with 0x0F0F0FC3, calls ext_081fd344, then clears
 * bits in bytes 7 and 19 of the record at obj+16 and
 * returns the call result. Entry a1/a2/a3 are never read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e53e4(uint32_t obj, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t sub = *(volatile uint32_t *)(uintptr_t)(obj + 12);
    uint32_t rec = *(volatile uint32_t *)(uintptr_t)(obj + 16);
    *(volatile uint32_t *)(uintptr_t)(sub + 8) =
        *(volatile uint32_t *)(uintptr_t)(sub + 8) & 0x0F0F0FC3u;
    uint32_t res = ext_081fd344(1, 0x060D2727u, 6, 0);
    *(volatile uint8_t *)(uintptr_t)(rec + 7) =
        (uint8_t)(*(volatile uint8_t *)(uintptr_t)(rec + 7) & 0x7Du);
    *(volatile uint8_t *)(uintptr_t)(rec + 19) =
        (uint8_t)(*(volatile uint8_t *)(uintptr_t)(rec + 19) & 0x1Fu);
    return res;
}
