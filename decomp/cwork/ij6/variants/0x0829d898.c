/*
 * app_fn_0829D898 -- S865 stock function at 0x0829d898.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It allocates a node through
 * ext_0829b5b2 (returning 0 on failure) and appends at
 * the node end (node + its first halfword): byte 6, the
 * record's first two bytes and its +2 word, then submits
 * the appendage through ext_08309de0 and the node
 * through ext_082d11a0, returning 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829d898(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2;
    uint32_t node = ext_0829b5b2(0xFFu, 4, 0xAu, arg3);
    if (node == 0)
        return 0;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)node;
    uint32_t app = node + len;
    *(volatile uint8_t *)(uintptr_t)app = 6;
    *(volatile uint8_t *)(uintptr_t)(app + 1) =
        *(volatile uint8_t *)(uintptr_t)rec;
    *(volatile uint8_t *)(uintptr_t)(app + 2) =
        *(volatile uint8_t *)(uintptr_t)(rec + 1);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(rec + 2);
    *(volatile uint32_t *)(uintptr_t)(app + 3) = w;
    ext_08309de0(app, app, 3, w);
    ext_082d11a0(node, 0, 3, w);
    return 1;
}
