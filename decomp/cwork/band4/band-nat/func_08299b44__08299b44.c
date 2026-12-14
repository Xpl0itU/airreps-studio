/*
 * func_08299b44 — S865 CM4 image, flash 0x08299B44, 720 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08299b44  ldr r3, [pc, #0x2cc]
 *   0x08299b46  ldr r2, [pc, #0x2d0]
 *   0x08299b48  ldr r0, [pc, #0x2d0]
 *   0x08299b4a  push {r4, r5, lr}
 *   0x08299b4c  str r2, [r3]
 *   0x08299b4e  add.w r2, r2, #0x21000000
 *   0x08299b52  add.w r2, r2, #0x1d0000
 *   0x08299b56  str r2, [r3, #-0x54]
 *   0x08299b5a  ldr r2, [pc, #0x2c4]
 *   0x08299b5c  ldr r4, [pc, #0x2c4]
 *   0x08299b5e  ldr r3, [r2]
 *   0x08299b60  ldr r5, [pc, #0x2c4]
 *   0x08299b62  ands r3, r4
 *   0x08299b64  orr r3, r3, #0x390000
 *   0x08299b68  str r3, [r2]
 *   0x08299b6a  ldr r1, [r2]
 *   0x08299b6c  ldr r3, [pc, #0x2bc]
 *   0x08299b6e  ands r1, r0
 *   0x08299b70  orr r1, r1, #0x59
 *   0x08299b74  str r1, [r2]
 *   0x08299b76  ldr r1, [r3]
 *   0x08299b78  ands r1, r4
 *   0x08299b7a  orr r1, r1, #0x1fe0000
 *   0x08299b7e  str r1, [r3]
 *   0x08299b80  ldr r1, [r3]
 *   0x08299b82  ands r1, r0
 *   0x08299b84  orr r1, r1, #0x19
 *   0x08299b88  str r1, [r3]
 *   0x08299b8a  ldr r1, [pc, #0x2a4]
 *   0x08299b8c  ldr r2, [r1]
 *   0x08299b8e  ands r2, r4
 *   0x08299b90  orr r2, r2, #0x9c0000
 *   0x08299b94  str r2, [r1]
 *   0x08299b96  ldr r3, [r1]
 *   0x08299b98  ldr r4, [pc, #0x298]
 *   0x08299b9a  ands r3, r0
 *   0x08299b9c  orr r3, r3, #0x7e
 *   0x08299ba0  str r3, [r1]
 *   0x08299ba2  ldr r3, [pc, #0x294]
 *   0x08299ba4  ldr r1, [pc, #0x294]
 *   0x08299ba6  ldr r2, [r3]
 *   0x08299ba8  ldr r0, [pc, #0x294]
 *   0x08299baa  bic r2, r2, #0xff000000
 *   0x08299bae  orr r2, r2, #0x90000000
 *   0x08299bb2  str r2, [r3]
 *   0x08299bb4  ldr r2, [r3]
 *   0x08299bb6  bic r2, r2, #0xff0000
 *   0x08299bba  orr r2, r2, #0x7b0000
 *   0x08299bbe  str r2, [r3]
 *   0x08299bc0  ldr r2, [r3]
 *   0x08299bc2  bic r2, r2, #0xff00
 *   0x08299bc6  orr r2, r2, #0x2600
 *   0x08299bca  str r2, [r3]
 *   0x08299bcc  ldr r2, [r3]
 *   0x08299bce  bic r2, r2, #0xff
 *   0x08299bd2  orr r2, r2, #0x5a
 *   0x08299bd6  str r2, [r3]
 *   0x08299bd8  ldr r2, [r3, #4]
 *   0x08299bda  bic r2, r2, #0xff000000
 *   0x08299bde  orr r2, r2, #0x7b000000
 *   0x08299be2  str r2, [r3, #4]
 *   0x08299be4  ldr r2, [r3, #4]
 *   0x08299be6  bic r2, r2, #0xff0000
 *   0x08299bea  orr r2, r2, #0x6b0000
 *   0x08299bee  str r2, [r3, #4]
 *   0x08299bf0  ldr r2, [r3, #4]
 *   0x08299bf2  bic r2, r2, #0xff00
 *   0x08299bf6  orr r2, r2, #0x2500
 *   0x08299bfa  str r2, [r3, #4]
 *   0x08299bfc  ldr r2, [r3, #4]
 *   0x08299bfe  bic r2, r2, #0xff
 *   0x08299c02  orr r2, r2, #0x44
 *   0x08299c06  str r2, [r3, #4]
 *   0x08299c08  ldr.w r2, [r3, #0x130]
 *   0x08299c0c  bic r2, r2, #0xff000000
 *   0x08299c10  orr r2, r2, #0x90000000
 *   0x08299c14  str.w r2, [r3, #0x130]
 *   0x08299c18  ldr.w r2, [r3, #0x130]
 *   0x08299c1c  bic r2, r2, #0xff0000
 *   0x08299c20  orr r2, r2, #0x7b0000
 *   0x08299c24  str.w r2, [r3, #0x130]
 *   0x08299c28  ldr.w r2, [r3, #0x130]
 *   0x08299c2c  bic r2, r2, #0xff00
 *   0x08299c30  orr r2, r2, #0x5a00
 *   0x08299c34  str.w r2, [r3, #0x130]
 *   0x08299c38  ldr.w r2, [r3, #0x130]
 *   0x08299c3c  bic r2, r2, #0xff
 *   0x08299c40  orr r2, r2, #0x7b
 *   0x08299c44  str.w r2, [r3, #0x130]
 *   0x08299c48  str.w r1, [r3, #0x150]
 *   0x08299c4c  ldr.w r2, [r3, #0x154]
 *   0x08299c50  bic r2, r2, #0xff000000
 *   0x08299c54  orr r2, r2, #0x7b000000
 *   0x08299c58  str.w r2, [r3, #0x154]
 *   0x08299c5c  ldr.w r2, [r3, #0x154]
 *   0x08299c60  bic r2, r2, #0xff0000
 *   0x08299c64  orr r2, r2, #0x6b0000
 *   0x08299c68  str.w r2, [r3, #0x154]
 *   0x08299c6c  ldr.w r2, [r3, #0x154]
 *   0x08299c70  bic r2, r2, #0xff00
 *   0x08299c74  orr r2, r2, #0x4400
 *   0x08299c78  str.w r2, [r3, #0x154]
 *   0x08299c7c  ldr.w r2, [r3, #0x154]
 *   0x08299c80  bic r2, r2, #0xff
 *   0x08299c84  orr r2, r2, #0x25
 *   0x08299c88  str.w r2, [r3, #0x154]
 *   0x08299c8c  ldr r2, [pc, #0x1b4]
 *   0x08299c8e  add.w r3, r3, #0x130
 *   0x08299c92  ldr r3, [r2]
 *   0x08299c94  bic r3, r3, #0xff0000
 *   0x08299c98  orr r3, r3, #0x9f0000
 *   0x08299c9c  str r3, [r2]
 *   0x08299c9e  ldr r3, [r2]
 *   0x08299ca0  bic r3, r3, #0xff
 *   0x08299ca4  orr r3, r3, #0xb3
 *   0x08299ca8  str r3, [r2]
 *   0x08299caa  ldr r3, [pc, #0x19c]
 *   0x08299cac  ldr r2, [pc, #0x19c]
 *   0x08299cae  str r2, [r3]
 *   0x08299cb0  add.w r2, r2, #-0x15000000
 *   0x08299cb4  sub.w r2, r2, #0x100000
 *   0x08299cb8  sub.w r2, r2, #0x116
 *   0x08299cbc  str r2, [r3, #4]
 *   0x08299cbe  ldr r2, [pc, #0x190]
 *   0x08299cc0  str r2, [r3, #-0xc]
 *   0x08299cc4  ldr r2, [pc, #0x18c]
 *   0x08299cc6  str r1, [r3, #-0x8]
 *   0x08299cca  str r2, [r3, #-0x4]
 *   0x08299cce  ldr r2, [pc, #0x188]
 *   0x08299cd0  str r2, [r3, #8]
 *   0x08299cd2  ldr r2, [r3, #-0x30]
 *   0x08299cd6  bic r2, r2, #0xff000000
 *   0x08299cda  orr r2, r2, #0x90000000
 *   0x08299cde  str r2, [r3, #-0x30]
 *   0x08299ce2  ldr r2, [r3, #-0x30]
 *   0x08299ce6  bic r2, r2, #0xff0000
 *   0x08299cea  orr r2, r2, #0x7b0000
 *   0x08299cee  str r2, [r3, #-0x30]
 *   0x08299cf2  ldr r2, [r3, #-0x30]
 *   0x08299cf6  bic r2, r2, #0xff00
 *   0x08299cfa  orr r2, r2, #0x2600
 *   0x08299cfe  str r2, [r3, #-0x30]
 *   0x08299d02  ldr r2, [r3, #-0x30]
 *   0x08299d06  bic r2, r2, #0xff
 *   0x08299d0a  orr r2, r2, #0x5a
 *   0x08299d0e  str r2, [r3, #-0x30]
 *   0x08299d12  ldr r2, [r3, #-0x2c]
 *   0x08299d16  bic r2, r2, #0xff000000
 *   0x08299d1a  orr r2, r2, #0x7b000000
 *   0x08299d1e  str r2, [r3, #-0x2c]
 *   0x08299d22  ldr r2, [r3, #-0x2c]
 *   0x08299d26  bic r2, r2, #0xff0000
 *   0x08299d2a  orr r2, r2, #0x6b0000
 *   0x08299d2e  str r2, [r3, #-0x2c]
 *   0x08299d32  ldr r2, [r3, #-0x2c]
 *   0x08299d36  bic r2, r2, #0xff00
 *   0x08299d3a  orr r2, r2, #0x2500
 *   0x08299d3e  str r2, [r3, #-0x2c]
 *   0x08299d42  ldr r2, [r3, #-0x2c]
 *   0x08299d46  bic r2, r2, #0xff
 *   0x08299d4a  subs r3, #0x30
 *   0x08299d4c  orr r2, r2, #0x44
 *   0x08299d50  str r2, [r3, #4]
 *   0x08299d52  ldr r2, [r3, #8]
 *   0x08299d54  bic r2, r2, #0xff000000
 *   0x08299d58  orr r2, r2, #0x90000000
 *   0x08299d5c  str r2, [r3, #8]
 *   0x08299d5e  ldr r2, [r3, #8]
 *   0x08299d60  bic r2, r2, #0xff0000
 *   0x08299d64  orr r2, r2, #0x7b0000
 *   0x08299d68  str r2, [r3, #8]
 *   0x08299d6a  ldr r2, [r3, #8]
 *   0x08299d6c  bic r2, r2, #0xff00
 *   0x08299d70  orr r2, r2, #0x5a00
 *   0x08299d74  str r2, [r3, #8]
 *   0x08299d76  ldr r2, [r3, #8]
 *   0x08299d78  bic r2, r2, #0xff
 *   0x08299d7c  orr r2, r2, #0x7b
 *   0x08299d80  str r2, [r3, #8]
 *   0x08299d82  str r1, [r3, #0x14]
 *   0x08299d84  ldr r2, [r3, #0x18]
 *   0x08299d86  bic r2, r2, #0xff000000
 *   0x08299d8a  orr r2, r2, #0x7b000000
 *   0x08299d8e  str r2, [r3, #0x18]
 *   0x08299d90  ldr r2, [r3, #0x18]
 *   0x08299d92  bic r2, r2, #0xff0000
 *   0x08299d96  orr r2, r2, #0x6b0000
 *   0x08299d9a  str r2, [r3, #0x18]
 *   0x08299d9c  ldr r2, [r3, #0x18]
 *   0x08299d9e  bic r2, r2, #0xff00
 *   0x08299da2  orr r2, r2, #0x4400
 *   0x08299da6  str r2, [r3, #0x18]
 *   0x08299da8  ldr r2, [r3, #0x18]
 *   0x08299daa  bic r2, r2, #0xff
 *   0x08299dae  orr r2, r2, #0x25
 *   0x08299db2  str r2, [r3, #0x18]
 *   0x08299db4  ldr r2, [pc, #0xa4]
 *   0x08299db6  adds r3, #8
 *   0x08299db8  ldr r3, [r2]
 *   0x08299dba  bic r3, r3, #0xff0000
 *   0x08299dbe  orr r3, r3, #0x9f0000
 *   0x08299dc2  str r3, [r2]
 *   0x08299dc4  ldr r3, [r2]
 *   0x08299dc6  bic r3, r3, #0xff
 *   0x08299dca  orr r3, r3, #0xb3
 *   0x08299dce  str r3, [r2]
 *   0x08299dd0  ldr r3, [pc, #0x8c]
 *   0x08299dd2  ldr r2, [pc, #0x90]
 *   0x08299dd4  str r2, [r3]
 *   0x08299dd6  add.w r2, r2, #0x7f000000
 *   0x08299dda  str r2, [r3, #4]
 *   0x08299ddc  mov.w r1, #0x3f003f00
 *   0x08299de0  mov.w r2, #0x3f3f3f3f
 *   0x08299de4  str r4, [r3, #-0x80]
 *   0x08299de8  str r0, [r3, #-0x7c]
 *   0x08299dec  str r1, [r3, #-0xc]
 *   0x08299df0  str r2, [r3, #-0x8]
 *   0x08299df4  movs r3, #0
 *   0x08299df6  str r3, [r5]
 *   0x08299df8  str r4, [r5, #-0x10]
 *   0x08299dfc  ldr r4, [pc, #0x68]
 *   0x08299dfe  str r0, [r4]
 *   0x08299e00  ldr r0, [pc, #0x68]
 *   0x08299e02  str r1, [r0]
 *   0x08299e04  ldr r1, [pc, #0x68]
 *   0x08299e06  str r2, [r1]
 *   0x08299e08  ldr r2, [pc, #0x68]
 *   0x08299e0a  str r3, [r2]
 *   0x08299e0c  ldr r3, [pc, #0x68]
 *   0x08299e0e  ldr r2, [pc, #0x6c]
 *   0x08299e10  str r2, [r3]
 *   0x08299e12  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08299b44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    uint32_t t4;
    uint32_t t5;
    uint32_t t6;
    uint32_t t7;
    uint32_t t8;
    uint32_t t9;
    uint32_t t10;
    uint32_t t11;
    uint32_t t12;
    uint32_t t13;
    uint32_t t14;
    uint32_t t15;
    uint32_t t16;
    uint32_t t17;
    uint32_t t18;
    uint32_t t19;
    uint32_t t20;
    uint32_t t21;
    uint32_t t22;
    uint32_t t23;
    uint32_t t24;
    uint32_t t25;
    uint32_t t26;
    uint32_t t27;
    uint32_t t28;
    uint32_t t29;
    uint32_t t30;
    uint32_t t31;
    uint32_t t32;
    uint32_t t33;
    uint32_t t34;
    uint32_t t35;
    uint32_t t36;
    uint32_t t37;
    uint32_t t38;
    uint32_t t39;
    uint32_t t40;
    uint32_t t41;
    uint32_t t42;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001D0u)) = (uint32_t)0x0107FEF0u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001D0u + -84)) = (uint32_t)((0x0107FEF0u + 0x21000000u) + 0x001D0000u);
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000010u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000010u)) = (uint32_t)((t1 & 0xFE00FFFFu) | 0x00390000u);
    t2 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000010u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000010u)) = (uint32_t)((t2 & 0xFFFFFE00u) | 0x00000059u);
    t3 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000014u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000014u)) = (uint32_t)((t3 & 0xFE00FFFFu) | 0x01FE0000u);
    t4 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000014u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000014u)) = (uint32_t)((t4 & 0xFFFFFE00u) | 0x00000019u);
    t5 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000144u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000144u)) = (uint32_t)((t5 & 0xFE00FFFFu) | 0x009C0000u);
    t6 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000144u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000144u)) = (uint32_t)((t6 & 0xFFFFFE00u) | 0x0000007Eu);
    t7 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u)) = (uint32_t)((t7 & ~0xFF000000u) | 0x90000000u);
    t8 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u)) = (uint32_t)((t8 & ~0x00FF0000u) | 0x007B0000u);
    t9 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u)) = (uint32_t)((t9 & ~0x0000FF00u) | 0x00002600u);
    t10 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u)) = (uint32_t)((t10 & ~0x000000FFu) | 0x0000005Au);
    t11 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 4)) = (uint32_t)((t11 & ~0xFF000000u) | 0x7B000000u);
    t12 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 4)) = (uint32_t)((t12 & ~0x00FF0000u) | 0x006B0000u);
    t13 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 4)) = (uint32_t)((t13 & ~0x0000FF00u) | 0x00002500u);
    t14 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 4)) = (uint32_t)((t14 & ~0x000000FFu) | 0x00000044u);
    t15 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304)) = (uint32_t)((t15 & ~0xFF000000u) | 0x90000000u);
    t16 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304)) = (uint32_t)((t16 & ~0x00FF0000u) | 0x007B0000u);
    t17 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304)) = (uint32_t)((t17 & ~0x0000FF00u) | 0x00005A00u);
    t18 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304)) = (uint32_t)((t18 & ~0x000000FFu) | 0x0000007Bu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 336)) = (uint32_t)0xB39000B3u;
    t19 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 340));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 340)) = (uint32_t)((t19 & ~0xFF000000u) | 0x7B000000u);
    t20 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 340));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 340)) = (uint32_t)((t20 & ~0x00FF0000u) | 0x006B0000u);
    t21 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 340));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 340)) = (uint32_t)((t21 & ~0x0000FF00u) | 0x00004400u);
    t22 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 340));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 340)) = (uint32_t)((t22 & ~0x000000FFu) | 0x00000025u);
    t23 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000184u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000184u)) = (uint32_t)((t23 & ~0x00FF0000u) | 0x009F0000u);
    t24 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000184u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000184u)) = (uint32_t)((t24 & ~0x000000FFu) | 0x000000B3u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu)) = (uint32_t)0x907B265Au;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + 4)) = (uint32_t)(((0x907B265Au + 0xEB000000u) - 0x00100000u) - 0x00000116u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -12)) = (uint32_t)0x907B5A7Bu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -8)) = (uint32_t)0xB39000B3u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -4)) = (uint32_t)0x7B6B4425u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + 8)) = (uint32_t)0x009F00B3u;
    t25 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -48));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -48)) = (uint32_t)((t25 & ~0xFF000000u) | 0x90000000u);
    t26 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -48));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -48)) = (uint32_t)((t26 & ~0x00FF0000u) | 0x007B0000u);
    t27 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -48));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -48)) = (uint32_t)((t27 & ~0x0000FF00u) | 0x00002600u);
    t28 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -48));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -48)) = (uint32_t)((t28 & ~0x000000FFu) | 0x0000005Au);
    t29 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -44));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -44)) = (uint32_t)((t29 & ~0xFF000000u) | 0x7B000000u);
    t30 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -44));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -44)) = (uint32_t)((t30 & ~0x00FF0000u) | 0x006B0000u);
    t31 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -44));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -44)) = (uint32_t)((t31 & ~0x0000FF00u) | 0x00002500u);
    t32 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100036Cu + -44));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 4)) = (uint32_t)((t32 & ~0x000000FFu) | 0x00000044u);
    t33 = *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 8));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 8)) = (uint32_t)((t33 & ~0xFF000000u) | 0x90000000u);
    t34 = *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 8));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 8)) = (uint32_t)((t34 & ~0x00FF0000u) | 0x007B0000u);
    t35 = *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 8));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 8)) = (uint32_t)((t35 & ~0x0000FF00u) | 0x00005A00u);
    t36 = *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 8));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 8)) = (uint32_t)((t36 & ~0x000000FFu) | 0x0000007Bu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 20)) = (uint32_t)0xB39000B3u;
    t37 = *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 24));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 24)) = (uint32_t)((t37 & ~0xFF000000u) | 0x7B000000u);
    t38 = *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 24));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 24)) = (uint32_t)((t38 & ~0x00FF0000u) | 0x006B0000u);
    t39 = *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 24));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 24)) = (uint32_t)((t39 & ~0x0000FF00u) | 0x00004400u);
    t40 = *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 24));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(0xB100036Cu - 0x00000030u) + 24)) = (uint32_t)((t40 & ~0x000000FFu) | 0x00000025u);
    t41 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000358u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000358u)) = (uint32_t)((t41 & ~0x00FF0000u) | 0x009F0000u);
    t42 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000358u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000358u)) = (uint32_t)((t42 & ~0x000000FFu) | 0x000000B3u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001F4u)) = (uint32_t)0x81039C06u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001F4u + 4)) = (uint32_t)(0x81039C06u + 0x7F000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001F4u + -128)) = (uint32_t)0x453B2B2Bu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001F4u + -124)) = (uint32_t)0x3F460025u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001F4u + -12)) = (uint32_t)0x3F003F00u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001F4u + -8)) = (uint32_t)0x3F3F3F3Fu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001F0u)) = (uint32_t)0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001F0u + -16)) = (uint32_t)0x453B2B2Bu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001E4u)) = (uint32_t)0x3F460025u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001D4u)) = (uint32_t)0x3F003F00u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001D8u)) = (uint32_t)0x3F3F3F3Fu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB10001DCu)) = (uint32_t)0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000150u)) = (uint32_t)0x111100B7u;
    return 0xB10001D4u;
}
