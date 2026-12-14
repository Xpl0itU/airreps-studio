/*
 * boot_0800854c — boot region, flash 0x0800854C, 24 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py nat backend:
 * register-file simulation) from the original:
 *   0x0800854c  push {r3, lr}
 *   0x0800854e  mov r2, r0
 *   0x08008550  mov r0, r1
 *   0x08008552  ldr r1, [pc, #0xc]
 *   0x08008554  lsls r3, r2, #3
 *   0x08008556  strh r3, [r1, #0x30]
 *   0x08008558  bl #0x80084b4
 *   0x0800855c  movs r0, #0
 *   0x0800855e  pop {r3, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080084b4(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800854c"), used))
uint32_t boot_0800854c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    *(uint16_t *)(((uint8_t *)(uintptr_t)0x04021D34u + 48)) = (uint16_t)(a0 << 3);
    c1 = ext_080084b4(a1, 0x04021D34u, a0, (a0 << 3));
    return 0x00000000u;
}
