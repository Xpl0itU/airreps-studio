/*
 * app_fn_082A8F7C -- S865 stock function at 0x082a8f7c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It allocates through
 * ext_082abdb2 (returning 1 on failure), zeroes the bytes
 * at the node end (node + its first halfword) + 5 and +6,
 * sets +7 to 1, submits through ext_08309150 /
 * ext_082abc2c and returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a8f7c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1;
    uint32_t node = ext_082abdb2(0x203Au, 3, arg2, arg3);
    if (node == 0)
        return 1;
    uint32_t end = node + *(volatile uint16_t *)(uintptr_t)node;
    *(volatile uint8_t *)(uintptr_t)(end + 5) = 0;
    *(volatile uint8_t *)(uintptr_t)(end + 6) = 0;
    *(volatile uint8_t *)(uintptr_t)(end + 7) = 1;
    ext_08309150(arg0, 3, 1, end);
    ext_082abc2c(node, 3, 1, end);
    return 0;
}
