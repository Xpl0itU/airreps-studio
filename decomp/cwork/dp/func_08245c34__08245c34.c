/*
 * func_08245c34 — S865 CM4 image, flash 0x08245C34, 892 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08245c34  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08245c38  mov r8, r0
 *   0x08245c3a  ldrb r0, [r0, #0x10]
 *   0x08245c3c  cmp r0, #0x25
 *   0x08245c3e  sub sp, #0x20
 *   0x08245c40  bne.w #0x8245ec6
 *   0x08245c44  ldrb.w r4, [r8, #0x11]
 *   0x08245c48  and r0, r4, #0xdf
 *   0x08245c4c  cmp r0, #0x10
 *   0x08245c4e  bne.w #0x8245ec0
 *   0x08245c52  ldr r0, [pc, #0x2f8]
 *   0x08245c54  movs r5, #1
 *   0x08245c56  strb r4, [r0, #1]
 *   0x08245c58  ldr r4, [pc, #0x2f4]
 *   0x08245c5a  strb r5, [r0]
 *   0x08245c5c  strb r3, [r4, #6]
 *   0x08245c5e  ldrh.w r3, [sp, #0x40]
 *   0x08245c62  strb r3, [r4, #7]
 *   0x08245c64  ldrb r5, [r4, #0x16]
 *   0x08245c66  ldrb.w r3, [sp, #0x44]
 *   0x08245c6a  strb r3, [r4, #8]
 *   0x08245c6c  movs r3, #0
 *   0x08245c6e  strd r3, r3, [sp, #8]
 *   0x08245c72  str r1, [r4]
 *   0x08245c74  strh r2, [r4, #4]
 *   0x08245c76  cbnz r5, #0x8245cba
 *   0x08245c78  movs r1, #8
 *   0x08245c7a  add.w r0, sp, r1
 *   0x08245c7e  bl #0x8246f7c
 *   0x08245c82  ldrb.w r3, [sp, #8]
 *   0x08245c86  cmp r3, #0xaa
 *   0x08245c88  bne.w #0x8245edc
 *   0x08245c8c  ldrb.w r3, [sp, #9]
 *   0x08245c90  strb r3, [r4, #0x15]
 *   0x08245c92  ldrb.w r3, [sp, #0xa]
 *   0x08245c96  strb r3, [r4, #0x14]
 *   0x08245c98  ldrb.w r3, [sp, #0xc]
 *   0x08245c9c  ldrb.w r2, [sp, #0xb]
 *   0x08245ca0  lsls r3, r3, #0x10
 *   0x08245ca2  add.w r3, r3, r2, lsl #24
 *   0x08245ca6  ldrb.w r2, [sp, #0xd]
 *   0x08245caa  add.w r3, r3, r2, lsl #8
 *   0x08245cae  ldrb.w r2, [sp, #0xe]
 *   0x08245cb2  add r3, r2
 *   0x08245cb4  str r3, [r4, #0x10]
 *   0x08245cb6  movs r3, #1
 *   0x08245cb8  strb r3, [r4, #0x16]
 *   0x08245cba  ldr r6, [pc, #0x298]
 *   0x08245cbc  ldrb.w r3, [r6, #0x38]
 *   0x08245cc0  cbnz r3, #0x8245cd2
 *   0x08245cc2  add.w r0, r6, #0x36
 *   0x08245cc6  bl #0x8246fb4
 *   0x08245cca  cbnz r0, #0x8245cd2
 *   0x08245ccc  movs r3, #1
 *   0x08245cce  strb.w r3, [r6, #0x38]
 *   0x08245cd2  ldr r5, [pc, #0x278]
 *   0x08245cd4  movs r0, #0
 *   0x08245cd6  bl #0x824529e
 *   0x08245cda  movs r0, #2
 *   0x08245cdc  bl #0x824529e
 *   0x08245ce0  mov r0, r5
 *   0x08245ce2  bl #0x82445b8
 *   0x08245ce6  movs r0, #0
 *   0x08245ce8  bl #0x824529e
 *   0x08245cec  ldrh r2, [r4, #4]
 *   0x08245cee  ldrb r3, [r4, #6]
 *   0x08245cf0  strh r2, [r5, #2]
 *   0x08245cf2  ldrh r2, [r4, #6]
 *   0x08245cf4  strh r2, [r5, #4]
 *   0x08245cf6  strb r3, [r5, #8]
 *   0x08245cf8  mov r0, r5
 *   0x08245cfa  movs r3, #1
 *   0x08245cfc  strb r3, [r5, #6]
 *   0x08245cfe  bl #0x8245278
 *   0x08245d02  mov r0, r5
 *   0x08245d04  bl #0x8245044
 *   0x08245d08  movs r0, #7
 *   0x08245d0a  bl #0x8245292
 *   0x08245d0e  ldrb r1, [r5]
 *   0x08245d10  movw r3, #0x101
 *   0x08245d14  movs r2, #6
 *   0x08245d16  cmp r1, #1
 *   0x08245d18  strh r3, [r5, #0xe]
 *   0x08245d1a  strb r2, [r5, #0x10]
 *   0x08245d1c  beq.w #0x8245ee2
 *   0x08245d20  movs r3, #0
 *   0x08245d22  strh r3, [r5, #0xe]
 *   0x08245d24  ldr r7, [pc, #0x230]
 *   0x08245d26  ldr r3, [r7]
 *   0x08245d28  cmp r3, #0
 *   0x08245d2a  beq.w #0x8245ec0
 *   0x08245d2e  ldr r3, [r3, #4]
 *   0x08245d30  cbz r3, #0x8245d34
 *   0x08245d32  blx r3
 *   0x08245d34  mov.w sb, #0
 *   0x08245d38  add.w r3, sp, #6
 *   0x08245d3c  add.w r2, sp, #5
 *   0x08245d40  add r1, sp, #8
 *   0x08245d42  add.w r0, sp, #7
 *   0x08245d46  strb.w sb, [sp, #5]
 *   0x08245d4a  strb.w sb, [sp, #6]
 *   0x08245d4e  strb.w sb, [sp, #7]
 *   0x08245d52  strb.w sb, [sp, #8]
 *   0x08245d56  bl #0x8244de4
 *   0x08245d5a  ldr r3, [pc, #0x200]
 *   0x08245d5c  ldrb.w ip, [r4, #8]
 *   0x08245d60  ldrb.w r1, [sp, #5]
 *   0x08245d64  ldrb.w r2, [sp, #7]
 *   0x08245d68  ldrb.w sl, [sp, #6]
 *   0x08245d6c  ldrb.w lr, [sp, #8]
 *   0x08245d70  strb r1, [r3]
 *   0x08245d72  movs r0, #4
 *   0x08245d74  strb.w sl, [r3, #1]
 *   0x08245d78  strb r1, [r3, #4]
 *   0x08245d7a  strb r2, [r3, #2]
 *   0x08245d7c  strb.w lr, [r3, #3]
 *   0x08245d80  strb r2, [r3, #5]
 *   0x08245d82  strh.w sb, [r3, #8]
 *   0x08245d86  strh r0, [r3, #0xa]
 *   0x08245d88  cmp.w ip, #0
 *   0x08245d8c  beq #0x8245d9c
 *   0x08245d8e  ldr r0, [r7]
 *   0x08245d90  ldrb r0, [r0]
 *   0x08245d92  cmp r0, #0
 *   0x08245d94  bne.w #0x8245eea
 *   0x08245d98  movs r0, #0x50
 *   0x08245d9a  strb r0, [r3, #1]
 *   0x08245d9c  strb r2, [r3, #0xe]
 *   0x08245d9e  strb r2, [r3, #0x11]
 *   0x08245da0  movs r2, #0
 *   0x08245da2  strh r2, [r3, #0x14]
 *   0x08245da4  movs r2, #4
 *   0x08245da6  strb r1, [r3, #0xc]
 *   0x08245da8  strb.w sl, [r3, #0xd]
 *   0x08245dac  strb r1, [r3, #0x10]
 *   0x08245dae  strb.w lr, [r3, #0xf]
 *   0x08245db2  strh r2, [r3, #0x16]
 *   0x08245db4  cmp.w ip, #0
 *   0x08245db8  beq #0x8245dc8
 *   0x08245dba  ldr r2, [r7]
 *   0x08245dbc  ldrb r2, [r2]
 *   0x08245dbe  cmp r2, #0
 *   0x08245dc0  bne.w #0x8245ef2
 *   0x08245dc4  movs r2, #0x50
 *   0x08245dc6  strb r2, [r3, #0xd]
 *   0x08245dc8  ldr r7, [pc, #0x194]
 *   0x08245dca  movs r3, #1
 *   0x08245dcc  strb r3, [r4, #0x15]
 *   0x08245dce  ldrb r3, [r7, #3]
 *   0x08245dd0  movs r2, #2
 *   0x08245dd2  strb.w r2, [r8, #0x16]
 *   0x08245dd6  cmp r3, #0
 *   0x08245dd8  bne.w #0x8245efa
 *   0x08245ddc  strb r2, [r7, #3]
 *   0x08245dde  ldrb r3, [r7, #3]
 *   0x08245de0  strb.w r3, [r8, #0x16]
 *   0x08245de4  strb r3, [r7, #2]
 *   0x08245de6  movw r3, #0x301
 *   0x08245dea  strh r3, [r7]
 *   0x08245dec  movs r3, #2
 *   0x08245dee  strb r3, [r7, #5]
 *   0x08245df0  ldrb r3, [r7, #4]
 *   0x08245df2  ldr r2, [pc, #0x170]
 *   0x08245df4  cmp r3, #0
 *   0x08245df6  it eq
 *   0x08245df8  movs r3, #2
 *   0x08245dfa  strb r3, [r7, #4]
 *   0x08245dfc  movs r3, #0
 *   0x08245dfe  strd r3, r3, [r2]
 *   0x08245e02  ldr r2, [pc, #0x164]
 *   0x08245e04  strh r3, [r6, #0x34]
 *   0x08245e06  strd r3, r3, [r2]
 *   0x08245e0a  ldrb r2, [r5, #1]
 *   0x08245e0c  strh r3, [r6, #0x30]
 *   0x08245e0e  cmp r2, #0x10
 *   0x08245e10  strb.w r3, [r6, #0x37]
 *   0x08245e14  bne.w #0x8245f3e
 *   0x08245e18  ldr r2, [pc, #0x150]
 *   0x08245e1a  movs r1, #0x7f
 *   0x08245e1c  strb r1, [r2]
 *   0x08245e1e  ldr r2, [pc, #0x150]
 *   0x08245e20  strb r3, [r2]
 *   0x08245e22  ldr r2, [pc, #0x150]
 *   0x08245e24  ldrb r1, [r5]
 *   0x08245e26  ldrb r3, [r2]
 *   0x08245e28  cmp r3, #1
 *   0x08245e2a  bne.w #0x8245f84
 *   0x08245e2e  ldrb.w r3, [r6, #0x38]
 *   0x08245e32  cmp r3, #0
 *   0x08245e34  bne.w #0x8245f84
 *   0x08245e38  strb r3, [r2]
 *   0x08245e3a  ldr r2, [pc, #0x130]
 *   0x08245e3c  ldr r7, [pc, #0x138]
 *   0x08245e3e  ldrb r0, [r2]
 *   0x08245e40  ldr r2, [pc, #0x138]
 *   0x08245e42  strb.w r3, [r6, #0x38]
 *   0x08245e46  strb r0, [r2]
 *   0x08245e48  ldr r2, [pc, #0x124]
 *   0x08245e4a  ldrb r2, [r2]
 *   0x08245e4c  add r0, r2
 *   0x08245e4e  lsrs r0, r0, #1
 *   0x08245e50  strb r0, [r7]
 *   0x08245e52  ldr r7, [pc, #0x12c]
 *   0x08245e54  strb r2, [r7]
 *   0x08245e56  bl #0x82451ee
 *   0x08245e5a  movs r3, #0
 *   0x08245e5c  strb r3, [r4, #0xb]
 *   0x08245e5e  ldr r3, [r4]
 *   0x08245e60  movs r6, #0
 *   0x08245e62  cmp r3, #1
 *   0x08245e64  mov.w r3, #0xa
 *   0x08245e68  strb r3, [r4, #0x17]
 *   0x08245e6a  mov.w r2, #0x14
 *   0x08245e6e  ite eq
 *   0x08245e70  movs r3, #9
 *   0x08245e72  movs r3, #6
 *   0x08245e74  mov r1, r6
 *   0x08245e76  add r0, sp, #0xc
 *   0x08245e78  strb r3, [r4, #0x18]
 *   0x08245e7a  str r6, [sp, #8]
 *   0x08245e7c  bl #0x82665c0
 *   0x08245e80  movs r2, #8
 *   0x08245e82  add.w r1, sp, r2
 *   0x08245e86  movs r0, #0x40
 *   0x08245e88  bl #0x824701c
 *   0x08245e8c  movs r2, #8
 *   0x08245e8e  add r1, sp, #0x10
 *   0x08245e90  movs r0, #0x48
 *   0x08245e92  bl #0x824701c
 *   0x08245e96  movs r2, #8
 *   0x08245e98  add r1, sp, #0x18
 *   0x08245e9a  movs r0, #0x50
 *   0x08245e9c  bl #0x824701c
 *   0x08245ea0  ldrb r1, [r4, #0x18]
 *   0x08245ea2  ldrb r0, [r4, #0x17]
 *   0x08245ea4  bl #0x8245082
 *   0x08245ea8  ldrh r3, [r5]
 *   0x08245eaa  cmp.w r3, #0x3000
 *   0x08245eae  bne #0x8245eba
 *   0x08245eb0  ldr r0, [pc, #0x98]
 *   0x08245eb2  mov r2, r6
 *   0x08245eb4  mov r1, r6
 *   0x08245eb6  bl #0x824521a
 *   0x08245eba  movs r0, #1
 *   0x08245ebc  bl #0x824529e
 *   0x08245ec0  add sp, #0x20
 *   0x08245ec2  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08245ec6  cmp r0, #0x27
 *   0x08245ec8  bne #0x8245ec0
 *   0x08245eca  ldrb.w r4, [r8, #0x11]
 *   0x08245ece  and r0, r4, #0xdf
 *   0x08245ed2  cmp r0, #0x10
 *   0x08245ed4  bne #0x8245ec0
 *   0x08245ed6  ldr r0, [pc, #0x74]
 *   0x08245ed8  movs r5, #0
 *   0x08245eda  b #0x8245c56
 *   0x08245edc  str r5, [r4, #0x10]
 *   0x08245ede  strh r5, [r4, #0x14]
 *   0x08245ee0  b #0x8245cb6
 *   0x08245ee2  mov r0, r1
 *   0x08245ee4  bl #0x82451ba
 *   0x08245ee8  b #0x8245d24
 *   0x08245eea  cmp r0, #0xa
 *   0x08245eec  bne.w #0x8245d9c
 *   0x08245ef0  b #0x8245d98
 *   0x08245ef2  cmp r2, #0xa
 *   0x08245ef4  bne.w #0x8245dc8
 *   0x08245ef8  b #0x8245dc4
 *   0x08245efa  cmp r3, #1
 *   0x08245efc  bne.w #0x8245dde
 *   0x08245f00  ldr r3, [r4]
 *   0x08245f02  subs r3, #7
 *   0x08245f04  cmp r3, #1
 *   0x08245f06  bls.w #0x8245dde
 *   0x08245f0a  ldrb.w r3, [r5, #0x9e]
 *   0x08245f0e  cmp r3, #1
 *   0x08245f10  bne #0x8245f20
 *   0x08245f12  movs r1, #0
 *   0x08245f14  mov r0, r1
 *   0x08245f16  bl #0x8244bec
 *   0x08245f1a  movs r3, #0
 *   0x08245f1c  strb.w r3, [r5, #0x9e]
 *   0x08245f20  ldrb.w r0, [r5, #0x22a]
 *   0x08245f24  cmp r0, #1
 *   0x08245f26  bne #0x8245f34
 *   0x08245f28  movs r1, #0
 *   0x08245f2a  bl #0x8244bec
 *   0x08245f2e  movs r3, #0
 *   0x08245f30  strb.w r3, [r5, #0x22a]
 *   0x08245f34  ldrb r1, [r5, #1]
 *   0x08245f36  ldrb r0, [r5]
 *   0x08245f38  bl #0x8244d64
 *   0x08245f3c  b #0x8245dde
 *   0x08245f3e  cmp r2, #0x30
 *   0x08245f40  bne.w #0x8245e22
 *   0x08245f44  ldr r2, [pc, #0x24]
 *   0x08245f46  movs r1, #0xff
 *   0x08245f48  b #0x8245e1c
 *   0x08245f84  ldrb.w r2, [r6, #0x36]
 *   0x08245f88  cbnz r2, #0x8245faa
 *   0x08245f8a  ldr r3, [pc, #0x24]
 *   0x08245f8c  ldr r0, [pc, #0x24]
 *   0x08245f8e  ldrb r3, [r3]
 *   0x08245f90  strb r3, [r0]
 *   0x08245f92  ldr r0, [pc, #0x24]
 *   0x08245f94  ldr r7, [pc, #0x24]
 *   0x08245f96  ldrb r0, [r0]
 *   0x08245f98  strb.w r2, [r6, #0x38]
 *   0x08245f9c  add r3, r0
 *   0x08245f9e  lsrs r3, r3, #1
 *   0x08245fa0  strb r3, [r7]
 *   0x08245fa2  ldr r7, [pc, #0x1c]
 *   0x08245fa4  strb.w r3, [r6, #0x36]
 *   0x08245fa8  strb r0, [r7]
 *   0x08245faa  ldrb.w r0, [r6, #0x36]
 *   0x08245fae  b #0x8245e56
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082445b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244bec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244d64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244de4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245044(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245082(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082451ba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082451ee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824521a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245278(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245292(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824529e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08246f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08246fb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824701c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_08245c34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08245c34;
L08245c34:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    { int64_t _d = (int64_t)(r0) - (0x00000025u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000025u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245ec6;
L08245c44:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17));
    r0 = (r4 & 0x000000DFu);
    { int64_t _d = (int64_t)(r0) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000010u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245ec0;
L08245c52:
    r0 = 0x1423A6B0u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08245c56:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r4;
    r4 = 0x1423A680u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 1024));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r3;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = *(volatile uint8_t *)((_frame + 1028));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r2;
    if (r5 != 0) goto L08245cba;
L08245c78:
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + r1;
    r0 = ext_08246f7c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r3) - (0x000000AAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000AAu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245edc;
L08245c8c:
    r3 = *(volatile uint8_t *)((_frame + 969));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 970));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 972));
    r2 = *(volatile uint8_t *)((_frame + 971));
    r3 = sh_lsl(r3, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 + sh_lsl(r2, 24u);
    r2 = *(volatile uint8_t *)((_frame + 973));
    r3 = r3 + sh_lsl(r2, 8u);
    r2 = *(volatile uint8_t *)((_frame + 974));
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
L08245cb6:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint8_t)r3;
L08245cba:
    r6 = 0x1423A644u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    if (r3 != 0) goto L08245cd2;
L08245cc2:
    r0 = r6 + 0x00000036u;
    r0 = ext_08246fb4(r0, r1, r2, r3);
    if (r0 != 0) goto L08245cd2;
L08245ccc:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint8_t)r3;
L08245cd2:
    r5 = 0x1423A6B0u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824529e(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824529e(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082445b8(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824529e(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint8_t)r3;
    r0 = r5;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r3;
    r0 = ext_08245278(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08245044(r0, r1, r2, r3);
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08245292(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = 0x0101u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint8_t)r2;
    if (fZ) goto L08245ee2;
L08245d20:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint16_t)r3;
L08245d24:
    r7 = 0x1423ABF4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08245ec0;
L08245d2e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L08245d34;
L08245d32:
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L08245d34:
    r9 = 0x00000000u;
    r3 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000006u;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000005u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000007u;
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r9;
    *(volatile uint8_t *)((_frame + 966)) = (uint8_t)r9;
    *(volatile uint8_t *)((_frame + 967)) = (uint8_t)r9;
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r9;
    r0 = ext_08244de4(r0, r1, r2, r3);
    r3 = 0x1423A576u;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = *(volatile uint8_t *)((_frame + 965));
    r2 = *(volatile uint8_t *)((_frame + 967));
    r10 = *(volatile uint8_t *)((_frame + 966));
    lr_ = *(volatile uint8_t *)((_frame + 968));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)lr_;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint16_t)r9;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint16_t)r0;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08245d9c;
L08245d8e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245eea;
L08245d98:
    r0 = 0x00000050u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r0;
L08245d9c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint16_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15)) = (uint8_t)lr_;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint16_t)r2;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08245dc8;
L08245dba:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245ef2;
L08245dc4:
    r2 = 0x00000050u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
L08245dc8:
    r7 = 0x1423ABFCu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 22)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245efa;
L08245ddc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3)) = (uint8_t)r2;
L08245dde:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 22)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r3;
    r3 = 0x0301u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7)) = (uint16_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r2 = 0x1423A594u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000002u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2)) + 4) = r3;
    r2 = 0x1423A59Cu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 52)) = (uint16_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2)) + 4) = r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 48)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 55)) = (uint8_t)r3;
    if (!fZ) goto L08245f3e;
L08245e18:
    r2 = 0x142077E0u;
    r1 = 0x0000007Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08245e1c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r1;
    r2 = 0x1423A6A7u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
L08245e22:
    r2 = 0x142077DEu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245f84;
L08245e2e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245f84;
L08245e38:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x142077E0u;
    r7 = 0x142077E1u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 = 0x142077DFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r0;
    r2 = 0x1423A6A7u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = r0 + r2;
    r0 = sh_lsr(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r0;
    r7 = 0x1423A6A6u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r2;
L08245e56:
    r0 = ext_082451ee(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Au;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23)) = (uint8_t)r3;
    r2 = 0x00000014u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000009u;
    }
    if (!fZ) {
        r3 = 0x00000006u;
    }
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r6;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + r2;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824701c(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = 0x00000048u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824701c(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = 0x00000050u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824701c(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23));
    r0 = ext_08245082(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00003000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00003000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245eba;
L08245eb0:
    r0 = 0x1423A6B0u;
    r2 = r6;
    r1 = r6;
    r0 = ext_0824521a(r0, r1, r2, r3);
L08245eba:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824529e(r0, r1, r2, r3);
L08245ec0:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08245ec6:
    { int64_t _d = (int64_t)(r0) - (0x00000027u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000027u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245ec0;
L08245eca:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17));
    r0 = (r4 & 0x000000DFu);
    { int64_t _d = (int64_t)(r0) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000010u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245ec0;
L08245ed6:
    r0 = 0x1423A6B0u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08245c56;
L08245edc:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r5;
    goto L08245cb6;
L08245ee2:
    r0 = r1;
    r0 = ext_082451ba(r0, r1, r2, r3);
    goto L08245d24;
L08245eea:
    { int64_t _d = (int64_t)(r0) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Au)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245d9c;
L08245ef0:
    goto L08245d98;
L08245ef2:
    { int64_t _d = (int64_t)(r2) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Au)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245dc8;
L08245ef8:
    goto L08245dc4;
L08245efa:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245dde;
L08245f00:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08245dde;
L08245f0a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 158));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245f20;
L08245f12:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_08244bec(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 158)) = (uint8_t)r3;
L08245f20:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 554));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245f34;
L08245f28:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08244bec(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 554)) = (uint8_t)r3;
L08245f34:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08244d64(r0, r1, r2, r3);
    goto L08245dde;
L08245f3e:
    { int64_t _d = (int64_t)(r2) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000030u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245e22;
L08245f44:
    r2 = 0x142077E0u;
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08245e1c;
L08245f84:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 54));
    if (r2 != 0) goto L08245faa;
L08245f8a:
    r3 = 0x142077E0u;
    r0 = 0x142077DFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 = 0x1423A6A7u;
    r7 = 0x142077E1u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint8_t)r2;
    r3 = r3 + r0;
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    r7 = 0x1423A6A6u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 54)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r0;
L08245faa:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 54));
    goto L08245e56;
    return r0;
}
