/*
 * app_fn_08212574 -- S865 stock function at 0x08212574.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It resolves a node through
 * ext_08212ec4 (returning 0 on a miss) and dispatches on
 * the node's +18 halfword: 0x200/0x800/0x80/0x100 call
 * ext_0820e4b2 with 0x08310E1A, 0x400 with 0x08310E24,
 * 0x40/0x20 with 0x08310E12, each returning the node's
 * +4 word; any other value returns the node itself.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08212574(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t node = ext_08212ec4(arg0, arg1, arg2, arg3);
    if (node == 0)
        return 0;
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(node + 18);
    uint32_t addr;
    switch (hw) {
    case 0x200u: case 0x800u: case 0x80u: case 0x100u:
        addr = 0x08310E1Au;
        break;
    case 0x400u:
        addr = 0x08310E24u;
        break;
    case 0x40u: case 0x20u:
        addr = 0x08310E12u;
        break;
    default:
        return node;
    }
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(node + 4);
    ext_0820e4b2(addr, arg1, arg2, arg3);
    return w;
}
