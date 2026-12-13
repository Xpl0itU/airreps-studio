/*
 * func_0821c848 — S865 CM4 image, flash 0x0821C848, 44 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0821c848  push {r4, r5, r6, lr}
 *   0x0821c84a  movs r1, #3
 *   0x0821c84c  mov r5, r0
 *   0x0821c84e  movs r0, #0xc
 *   0x0821c850  bl #0x82186b8
 *   0x0821c854  mov r4, r0
 *   0x0821c856  cbz r0, #0x821c864
 *   0x0821c858  movs r3, #0
 *   0x0821c85a  mov r2, r3
 *   0x0821c85c  mov r1, r5
 *   0x0821c85e  movs r0, #1
 *   0x0821c860  bl #0x821c0a4
 *   0x0821c864  mov r3, r4
 *   0x0821c866  ldr r1, [pc, #0xc]
 *   0x0821c868  ldr r0, [pc, #0xc]
 *   0x0821c86a  pop.w {r4, r5, r6, lr}
 *   0x0821c86e  movs r2, #1
 *   0x0821c870  b.w #0x8309260
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c0a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821c848(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    uint32_t c2;
    c1 = ext_082186b8(0x0000000Cu, 0x00000003u, a2, a3);
    if (c1 == 0) {
        return 0x08339484u;
    }
    c2 = ext_0821c0a4(0x00000001u, a0, 0x00000000u, 0x00000000u);
    return 0x08339484u;
}
