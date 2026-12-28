/*
 * app_fn_082CF5E8 -- S865 stock function at 0x082cf5e8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It allocates a node through
 * ext_08309bb0 at a2 + 0x1C (returning 0 on failure),
 * submits it through ext_082665c0, stamps halfword 0x1C
 * at +0, the entry byte a0 at +26, halfword a2 at +16
 * and the entry byte a1 at +27, and returns the node.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cf5e8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t node = ext_08309bb0(arg2 + 0x1Cu, 1, arg2, arg3);
    if (node == 0)
        return 0;
    ext_082665c0(node, 0, 0x14u, arg3);
    *(volatile uint16_t *)(uintptr_t)node = 0x1Cu;
    *(volatile uint8_t *)(uintptr_t)(node + 26) = (uint8_t)arg0;
    *(volatile uint16_t *)(uintptr_t)(node + 16) = (uint16_t)arg2;
    *(volatile uint8_t *)(uintptr_t)(node + 27) = (uint8_t)arg1;
    return node;
}
