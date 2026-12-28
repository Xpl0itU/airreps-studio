/*
 * app_fn_082ADE88 -- S865 stock function at 0x082ade88.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. The body clears a scatter of
 * bytes (and one word) around the table base, calling the
 * clear callee three times in between and once more as
 * the tail call whose result is returned.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ade88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint32_t base = 0x04025B98u;
    uint32_t p = base + 0x00001025u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 2) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 3) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0x1025u) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0x1031u) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0x102Eu) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0x102Bu) = (uint8_t)0u;
    ext_082665c0(0x04026BC4u, 0u, 0x00000002u, 0x0000102Bu);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0x1030u) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0x102Fu) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0x1024u) = (uint8_t)0u;
    ext_082665c0(0x142460A8u, 0u, 0x00000438u, 0x00001024u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0x1033u) = (uint8_t)0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 0x1034u) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0x1038u) = (uint8_t)0u;
    *(volatile uint8_t *)(uintptr_t)0x14245374u = (uint8_t)0u;
    return ext_082665c0(0x14245388u, 0u, 0x00000016u, 0x14245374u);
}
