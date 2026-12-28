/*
 * app_fn_0833CD94 -- S865 stock function at 0x0833cd94.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block arms transcribed to the plain conditionals
 * they evaluate to; behaviour transcribed block by block
 * in the render's exact statement order, with every load
 * and reload the render performs. The render's frame
 * spill slots are dead, so no frame is retained. The
 * return value is the middle callee's result, which is
 * also stored into the second node's list field.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833c300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833cd94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x1420B254u;
    if (g == 0)
        ext_083401c0(0x06014B4Bu + 0x0000003Au, 0x06014B4Bu, 0x00000B9Au, g);
    *(volatile uint32_t *)(uintptr_t)a0 = a1 | 0x80000000u;
    uint32_t f12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
    if (f12 == 0)
        ext_083401c0(0x06014BA5u + 0x0000003Au, 0x06014BA5u, 0x00000BA2u, g);
    uint32_t n1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t n2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t lst = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)n1 + 8) = n2;
    n1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)n2 + 4) = n1;
    if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)lst + 4) == a0)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)lst + 4) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16) = 0u;
    uint32_t cnt = *(volatile uint32_t *)(uintptr_t)lst - 1;
    *(volatile uint32_t *)(uintptr_t)lst = cnt;
    uint32_t res = ext_0833c300(0u, n1, cnt, lst);
    uint32_t m1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 8);
    uint32_t m2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 12);
    uint32_t lst2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 20);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)m1 + 8) = m2;
    m1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)m2 + 4) = m1;
    if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)lst2 + 4) == f12 + 4)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)lst2 + 4) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 12);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 20) = res;
    uint32_t cnt2 = *(volatile uint32_t *)(uintptr_t)lst2 - 1;
    *(volatile uint32_t *)(uintptr_t)lst2 = cnt2;
    uint32_t idx = *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 44);
    if (idx > *(volatile uint32_t *)(uintptr_t)0x1420B25Cu)
        *(volatile uint32_t *)(uintptr_t)0x1420B25Cu = idx;
    uint32_t ent = 0x1420B114u + 0x00000014u * idx;
    uint32_t nd = *(volatile uint32_t *)((uint8_t *)(uintptr_t)ent + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 8) = nd;
    uint32_t nx = *(volatile uint32_t *)((uint8_t *)(uintptr_t)nd + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 12) = nx;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)nx + 4) = f12 + 4;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)nd + 8) = f12 + 4;
    uint32_t idx2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 44);
    uint32_t ent2 = 0x1420B114u + idx2 * 0x00000014u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 20) = ent2;
    uint32_t c = *(volatile uint32_t *)(uintptr_t)ent2;
    *(volatile uint32_t *)(uintptr_t)ent2 = c + 1;
    uint32_t idx3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)f12 + 44);
    uint32_t top = *(volatile uint32_t *)(uintptr_t)0x1420B108u;
    if (idx3 > *(volatile uint32_t *)((uint8_t *)(uintptr_t)top + 44))
        *(volatile uint32_t *)(uintptr_t)0x1420B2DCu = 0x00000001u;
    return res;
}
