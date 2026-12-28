/*
 * app_fn_082976AC -- S865 stock function at 0x082976ac.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. When both flag bytes at
 * 0x14241A08/0x14241A09 are set it logs through
 * ext_081fc310 and returns 1. Otherwise it runs an init
 * chain (ext_08296910, ext_0829688c, ext_082968cc,
 * ext_0829693c, ext_082971d0, each fed the previous
 * result), zeroes the 8-byte record pointed to by the
 * word at 0x14241898, sets the 0x14241A09 flag, and on
 * success clears both flags and returns 1; a failed
 * ext_082971d0 recovered by ext_08297580 also returns 1,
 * otherwise it logs through ext_081fc33c, clears the
 * 0x14241A09 flag and returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296910(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829693c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082971d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297580(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082976ac(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    if (*(volatile uint8_t *)(uintptr_t)0x14241A09u != 0 &&
        *(volatile uint8_t *)(uintptr_t)0x14241A08u != 0) {
        ext_081fc310(0x0830F84Du, 0x0604F029u, 0,
                     *(volatile uint8_t *)(uintptr_t)0x14241A08u);
        return 1;
    }
    uint32_t v = ext_08296910(arg0, arg1, arg2, arg3);
    *(volatile uint8_t *)(uintptr_t)0x14241A09u = 1;
    v = ext_0829688c(v, arg1, arg2, arg3);
    uint32_t p = *(volatile uint32_t *)(uintptr_t)0x14241898u;
    *(volatile uint16_t *)(uintptr_t)(p + 4) = 0;
    *(volatile uint16_t *)(uintptr_t)(p + 6) = 0;
    *(volatile uint8_t *)(uintptr_t)p = 0;
    *(volatile uint8_t *)(uintptr_t)(p + 1) = 0;
    *(volatile uint8_t *)(uintptr_t)(p + 2) = 0;
    *(volatile uint8_t *)(uintptr_t)(p + 3) = 0;
    v = ext_082968cc(v, arg1, 0, p);
    v = ext_0829693c(v, arg1, 0, p);
    v = ext_082971d0(v, arg1, 0, p);
    if (v == 0) {
        v = ext_08297580(v, arg1, 0, p);
        if (v == 0) {
            *(volatile uint8_t *)(uintptr_t)0x14241A08u = 1;
            return 1;
        }
    }
    *(volatile uint8_t *)(uintptr_t)0x14241A09u = 0;
    ext_081fc33c(0x0830F84Du, 0x0604F201u, 0, p);
    return 0;
}
