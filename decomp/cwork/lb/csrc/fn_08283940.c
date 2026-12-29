/*
 * app_fn_08283940 -- S865 stock function at 0x08283940.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render stores the four
 * arguments in its frame, rewrites three slots per arm,
 * and passes the address of the second slot to the final
 * call; the local array below is the same construction.
 * The dispatch is on a0: 0, 1 and 2 take the three arms,
 * anything else returns a0 unchanged. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08283940(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t buf[4] = { a0, a1, a2, a3 };
    uint32_t slotaddr = (uint32_t)(uintptr_t)((uint8_t *)buf + 4);
    if (a0 == 1u) {
        uint32_t w = *(volatile uint16_t *)(uintptr_t)a1;
        ext_081fc310(0x0830F83Au, 0x06038E00u, 1u, w);
        uint32_t v4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
        buf[2] = v4;
        uint32_t w2 = *(volatile uint16_t *)(uintptr_t)a1;
        *(uint16_t *)((uint8_t *)buf + 4) = (uint16_t)w2;
        buf[3] = a2;
        return ext_081fd558(0x28000001u, 0u, slotaddr, w2);
    }
    if (a0 == 2u) {
        uint32_t w32 = *(volatile uint32_t *)(uintptr_t)a1;
        ext_081fc310(0x0830F83Au, 0x06038DB9u, 1u, w32);
        buf[1] = a2;
        return ext_081fd558(0x28000002u, w32, slotaddr, w32);
    }
    if (a0 == 0u) {
        uint32_t w = *(volatile uint16_t *)(uintptr_t)a1;
        ext_081fc310(0x0830F83Au, 0x06038E4Du, 1u, w);
        uint32_t w2 = *(volatile uint16_t *)(uintptr_t)a1;
        *(uint16_t *)((uint8_t *)buf + 4) = (uint16_t)w2;
        uint32_t v4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
        buf[3] = a2;
        buf[2] = v4;
        return ext_081fd558(0x28000000u, 0u, slotaddr, v4);
    }
    return a0;
}
