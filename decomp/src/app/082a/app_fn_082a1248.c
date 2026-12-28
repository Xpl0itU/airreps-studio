/*
 * app_fn_082A1248 -- S865 stock function at 0x082a1248.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Tags the first output record
 * (0x28 at its length offset, 1 after it), stamps the
 * 0x7001 marker and a flag byte into the source record,
 * merges the source's +5 byte (OR 0x48) into the second
 * output record, and submits both records through
 * ext_082d11a0. Returns the source record. The entry a3
 * is only forwarded to the opening ext_081fd344 call.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a1248(uint32_t rec, uint32_t out, uint32_t out2, uint32_t arg3)
{
    uint32_t len = *(volatile uint16_t *)(uintptr_t)out;
    ext_081fd344(0, 0x0605D3B6u, 0, arg3);
    *(volatile uint8_t *)(uintptr_t)(out + len) = 0x28u;
    *(volatile uint8_t *)(uintptr_t)(out + len + 1) = 1;
    *(volatile uint16_t *)(uintptr_t)(rec + 608) = 0x7001u;
    *(volatile uint8_t *)(uintptr_t)(rec + 610) = 1;
    ext_082cf614(*(volatile uint8_t *)(uintptr_t)(rec + 4), 0, 2, out2);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(rec + 5) | 0x48u;
    uint32_t len2 = *(volatile uint16_t *)(uintptr_t)out2;
    *(volatile uint8_t *)(uintptr_t)(out2 + len2) = (uint8_t)b;
    uint32_t tail = *(volatile uint8_t *)(uintptr_t)(rec + 609);
    *(volatile uint8_t *)(uintptr_t)(out2 + len2 + 1) = (uint8_t)tail;
    ext_082d11a0(out2, 1, len2, tail);
    ext_082d11a0(out, 0, len2, tail);
    return rec;
}
