/*
 * app_fn_0827EEB0 -- S865 stock function at 0x0827eeb0.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a9a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082830f6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827eeb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint8_t fbuf[16];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 16; zp++) *zp = 0;
    uint32_t slot = (uint32_t)(uintptr_t)(fbuf + 8);
    ext_081fc2e4(0x0830F840u, 0x06038819u, 0u, a3);
    uint32_t v = ext_08281a9a(slot, 0x14241571u, 0x10u, a3);
    v = ext_08281a9a(v, 0x14241571u + 0x8Au, 0x20u, a3);
    v = ext_08281a9a(v, 0x14241571u + 0x4Au, 0x20u, a3);
    ext_081fc2e4(0x0830F840u, 0x060387F5u, 0u, a3);
    ext_081fc2e4(0x0830F840u, 0x060387D3u, 0u, a3);
    *(uint32_t *)(fbuf + 0) = 0x10u;
    ext_082830f6(0x14241571u - 0x10u, 0x50u, slot, slot);
    ext_081fc2e4(0x0830F840u, 0x060387B0u, 0u, slot);
    uint32_t w = *(volatile uint32_t *)(fbuf + 8);
    return w - 0xF4240u * (w / 0xF4240u);
}
