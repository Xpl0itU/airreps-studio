/*
 * func_082da360 — S865 CM4 image, flash 0x082DA360, 106 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x082da360  ldr r3, [pc, #0x68]
 *   0x082da362  ldr r0, [pc, #0x6c]
 *   0x082da364  push {r4, r5, r6, r7, lr}
 *   0x082da366  movs r4, #0x33
 *   0x082da368  movs r2, #0
 *   0x082da36a  movs r1, #0x14
 *   0x082da36c  strb r4, [r3, #0x10]
 *   0x082da36e  movs r5, #2
 *   0x082da370  movs r4, #8
 *   0x082da372  movs r6, #0x2f
 *   0x082da374  movs r7, #3
 *   0x082da376  strb r1, [r3]
 *   0x082da378  strb r1, [r3, #0x12]
 *   0x082da37a  strb r4, [r3, #0x16]
 *   0x082da37c  strb r2, [r3, #1]
 *   0x082da37e  strb r2, [r3, #0x13]
 *   0x082da380  strb r2, [r3, #0x11]
 *   0x082da382  strb r2, [r3, #9]
 *   0x082da384  strb r2, [r3, #8]
 *   0x082da386  strb r5, [r3, #0xc]
 *   0x082da388  strb r6, [r3, #0x14]
 *   0x082da38a  strb r2, [r3, #0x15]
 *   0x082da38c  strb r2, [r3, #0x17]
 *   0x082da38e  strb r7, [r3, #0x18]
 *   0x082da390  strb r6, [r3, #0x1a]
 *   0x082da392  strb r2, [r3, #0x1b]
 *   0x082da394  str.w r3, [r0, #0x2e0]
 *   0x082da398  ldr r3, [pc, #0x38]
 *   0x082da39a  str.w r2, [r0, #0x2b8]
 *   0x082da39e  strb r1, [r3]
 *   0x082da3a0  strb r1, [r3, #0x12]
 *   0x082da3a2  movs r1, #0x16
 *   0x082da3a4  strb r1, [r3, #0x10]
 *   0x082da3a6  strb r4, [r3, #0x16]
 *   0x082da3a8  movs r1, #0x12
 *   0x082da3aa  movs r4, #0x17
 *   0x082da3ac  strb r2, [r3, #1]
 *   0x082da3ae  strb r2, [r3, #0x13]
 *   0x082da3b0  strb r2, [r3, #0x11]
 *   0x082da3b2  strb r2, [r3, #9]
 *   0x082da3b4  strb r2, [r3, #8]
 *   0x082da3b6  strb r5, [r3, #0xc]
 *   0x082da3b8  strb r1, [r3, #0x14]
 *   0x082da3ba  strb r2, [r3, #0x15]
 *   0x082da3bc  strb r2, [r3, #0x17]
 *   0x082da3be  strb r4, [r3, #0x18]
 *   0x082da3c0  strb r1, [r3, #0x1a]
 *   0x082da3c2  strb r2, [r3, #0x1b]
 *   0x082da3c4  str.w r3, [r0, #0x2e4]
 *   0x082da3c8  pop {r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082da360(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 16)) = (uint8_t)0x00000033u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u)) = (uint8_t)0x00000014u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 18)) = (uint8_t)0x00000014u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 22)) = (uint8_t)0x00000008u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 1)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 19)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 17)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 9)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 8)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 12)) = (uint8_t)0x00000002u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 20)) = (uint8_t)0x0000002Fu;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 21)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 23)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 24)) = (uint8_t)0x00000003u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 26)) = (uint8_t)0x0000002Fu;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x042984C8u + 27)) = (uint8_t)0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x04025B98u + 736)) = (uint32_t)0x042984C8u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x04025B98u + 696)) = (uint32_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u)) = (uint8_t)0x00000014u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 18)) = (uint8_t)0x00000014u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 16)) = (uint8_t)0x00000016u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 22)) = (uint8_t)0x00000008u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 1)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 19)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 17)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 9)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 8)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 12)) = (uint8_t)0x00000002u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 20)) = (uint8_t)0x00000012u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 21)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 23)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 24)) = (uint8_t)0x00000017u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 26)) = (uint8_t)0x00000012u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04298510u + 27)) = (uint8_t)0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x04025B98u + 740)) = (uint32_t)0x04298510u;
    return 0x04025B98u;
}
