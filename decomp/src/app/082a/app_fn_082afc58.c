/*
 * app_fn_082AFC58 -- S865 stock function at 0x082afc58.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Straight-line body: register
 * block stores at 0x14242404, a chain of calls sharing
 * their tail arguments, then the register block at
 * 0xB0010000 with its read-modify-write halfword updates,
 * transcribed in the render's exact order.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082aed98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aeda8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082afc14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5ba8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7878(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082afc58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint32_t G = 0x14242404u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 122) = 0xE2BAu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 124) = 0x00280030u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 128) = 0x20u;
    uint32_t t = ext_082afc14(a0, a1, a2, 0x20u);
    t = ext_08309de0(0x14242C0Cu, 0x0832F9EAu, 0x18u, 0x20u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 2049) = 3u;
    t = ext_082aed98(t, 0x0832F9EAu, 0x18u, 3u);
    t = ext_082aeda8(t, 0x0832F9EAu, 0x18u, 3u);
    t = ext_082b5ba8(t, 0x0832F9EAu, 0x18u, 3u);
    t = ext_082b7878(t, 0x0832F9EAu, 0x18u, 3u);
    const uint32_t M = 0xB0010000u;
    *(volatile uint32_t *)(uintptr_t)0x14242C50u = 0x0429708Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)M + 748) = 0x0429708Cu;
    uint32_t v = 0x0429708Cu + 0x40u;
    *(volatile uint32_t *)(uintptr_t)0x14242C4Cu = v;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)M + 760) = v;
    *(volatile uint32_t *)(uintptr_t)0x14242400u = 0x04249340u;
    uint32_t hw = *(volatile uint16_t *)((uint8_t *)(uintptr_t)M + 758);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)M + 758) =
        (uint16_t)(hw | 0x1000u);
    uint32_t hw2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)M + 758);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)M + 758) =
        (uint16_t)(hw2 & ~0x4000u);
    return t;
}
