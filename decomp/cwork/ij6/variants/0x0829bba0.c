/*
 * app_fn_0829BBA0 -- S865 stock function at 0x0829bba0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It allocates a node through
 * ext_0829b5b2 (returning 0 on failure) and appends a
 * record at the node end (node + its first halfword):
 * a zero byte at +0, the entry byte a0 at +1, halfword
 * 0x2000 at +2 and the entry byte a1 at +4, then submits
 * the appendage through ext_08309de0 / ext_08309470 and
 * the node through ext_082d11a0, returning 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309470(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829bba0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t node = ext_0829b5b2(0xFFu, 1, 0xEu, arg3);
    if (node == 0)
        return 0;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)node;
    uint32_t app = node + len;
    *(volatile uint8_t *)(uintptr_t)app = 0;
    *(volatile uint16_t *)(uintptr_t)(app + 2) = 0x2000u;
    *(volatile uint8_t *)(uintptr_t)(app + 1) = (uint8_t)arg0;
    *(volatile uint8_t *)(uintptr_t)(app + 4) = (uint8_t)arg1;
    ext_08309de0(app, arg2, 3, 0x2000u);
    ext_08309470(app + 8, arg2, 3, 0x2000u);
    ext_082d11a0(node, 0, 3, 0x2000u);
    return 1;
}
