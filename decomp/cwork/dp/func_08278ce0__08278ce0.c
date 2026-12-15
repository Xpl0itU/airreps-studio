/*
 * func_08278ce0 — S865 CM4 image, flash 0x08278CE0, 712 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08278ce0  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08278ce4  sub sp, #0x24
 *   0x08278ce6  ldrb r3, [r1]
 *   0x08278ce8  str r3, [sp, #0x14]
 *   0x08278cea  ldrb r3, [r1, #1]
 *   0x08278cec  str r3, [sp, #0x10]
 *   0x08278cee  ldrb r3, [r1, #2]
 *   0x08278cf0  str r3, [sp, #0xc]
 *   0x08278cf2  ldrb r3, [r1, #3]
 *   0x08278cf4  str r3, [sp, #8]
 *   0x08278cf6  ldrb r3, [r1, #4]
 *   0x08278cf8  str r3, [sp, #4]
 *   0x08278cfa  ldrb r3, [r1, #5]
 *   0x08278cfc  str r3, [sp]
 *   0x08278cfe  mov r6, r0
 *   0x08278d00  mov r3, r0
 *   0x08278d02  mov r4, r1
 *   0x08278d04  ldr r0, [pc, #0x2a0]
 *   0x08278d06  ldr r1, [pc, #0x2a4]
 *   0x08278d08  mov r5, r2
 *   0x08278d0a  movs r2, #7
 *   0x08278d0c  bl #0x81fc2e4
 *   0x08278d10  bl #0x82716fc
 *   0x08278d14  cmp r6, #0x40
 *   0x08278d16  bne #0x8278dfe
 *   0x08278d18  mov r0, r4
 *   0x08278d1a  bl #0x82752bc
 *   0x08278d1e  mov r6, r0
 *   0x08278d20  cmp r0, #0
 *   0x08278d22  beq #0x8278db4
 *   0x08278d24  ldr r5, [pc, #0x288]
 *   0x08278d26  ldr r3, [r5, #4]
 *   0x08278d28  cmp r3, #0
 *   0x08278d2a  bne #0x8278dba
 *   0x08278d2c  bl #0x8295e68
 *   0x08278d30  mov r6, r0
 *   0x08278d32  ldr r0, [pc, #0x280]
 *   0x08278d34  bl #0x82752bc
 *   0x08278d38  mov r7, r0
 *   0x08278d3a  cbnz r0, #0x8278d54
 *   0x08278d3c  ldr r2, [pc, #0x278]
 *   0x08278d3e  mov.w r3, #0x186
 *   0x08278d42  add.w r1, r2, #0x4a
 *   0x08278d46  bl #0x81fc7fc
 *   0x08278d4a  ldr r6, [pc, #0x270]
 *   0x08278d4c  mov r0, r6
 *   0x08278d4e  add sp, #0x24
 *   0x08278d50  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08278d54  cbz r6, #0x8278d64
 *   0x08278d56  movs r2, #6
 *   0x08278d58  mov r1, r6
 *   0x08278d5a  adds r0, #0x23
 *   0x08278d5c  bl #0x8283798
 *   0x08278d60  movs r3, #0x31
 *   0x08278d62  strb r3, [r7, #0x18]
 *   0x08278d64  mov r0, r4
 *   0x08278d66  bl #0x82752bc
 *   0x08278d6a  mov r4, r0
 *   0x08278d6c  cbnz r0, #0x8278d76
 *   0x08278d6e  ldr r2, [pc, #0x250]
 *   0x08278d70  movw r3, #0x191
 *   0x08278d74  b #0x8278d42
 *   0x08278d76  ldr r3, [pc, #0x24c]
 *   0x08278d78  movw r2, #0x1388
 *   0x08278d7c  str r2, [r3]
 *   0x08278d7e  mov.w r3, #0xa000
 *   0x08278d82  strh r3, [r0, #0x14]
 *   0x08278d84  mov.w r3, #0x1000000
 *   0x08278d88  str r3, [r0, #0x1c]
 *   0x08278d8a  movs r3, #0xff
 *   0x08278d8c  strb.w r3, [r0, #0x22]
 *   0x08278d90  movs r0, #0x30
 *   0x08278d92  bl #0x8277480
 *   0x08278d96  movs r3, #0x30
 *   0x08278d98  strb r3, [r4, #0x18]
 *   0x08278d9a  ldr r1, [pc, #0x218]
 *   0x08278d9c  movs r2, #6
 *   0x08278d9e  add.w r0, r4, #0x23
 *   0x08278da2  bl #0x8283798
 *   0x08278da6  mov r0, r6
 *   0x08278da8  bl #0x8277980
 *   0x08278dac  ldr r3, [r5, #4]
 *   0x08278dae  adds r3, #1
 *   0x08278db0  str r3, [r5, #4]
 *   0x08278db2  movs r6, #0
 *   0x08278db4  bl #0x82716fc
 *   0x08278db8  b #0x8278d4c
 *   0x08278dba  bl #0x82757dc
 *   0x08278dbe  cbz r0, #0x8278dce
 *   0x08278dc0  ldrb r3, [r0, #8]
 *   0x08278dc2  cmp r3, #1
 *   0x08278dc4  beq #0x8278dce
 *   0x08278dc6  movs r2, #0xc
 *   0x08278dc8  movs r1, #0
 *   0x08278dca  bl #0x828380c
 *   0x08278dce  ldr r3, [pc, #0x1f8]
 *   0x08278dd0  mov r1, r6
 *   0x08278dd2  ldr.w r0, [r3, #0x170]
 *   0x08278dd6  bl #0x8281a08
 *   0x08278dda  movs r1, #2
 *   0x08278ddc  add.w r0, r6, #8
 *   0x08278de0  bl #0x826bd08
 *   0x08278de4  ldrh r0, [r6, #0x16]
 *   0x08278de6  movs r4, #0
 *   0x08278de8  orr r0, r0, #0x10000000
 *   0x08278dec  strh r4, [r6, #0x14]
 *   0x08278dee  orr r0, r0, #0xf0000
 *   0x08278df2  bl #0x8282b50
 *   0x08278df6  mov r0, r6
 *   0x08278df8  bl #0x827502c
 *   0x08278dfc  b #0x8278db2
 *   0x08278dfe  mov r7, r5
 *   0x08278e00  mov r0, r4
 *   0x08278e02  ldrb fp, [r7], #1
 *   0x08278e06  bl #0x82752bc
 *   0x08278e0a  mov r4, r0
 *   0x08278e0c  cbnz r0, #0x8278e20
 *   0x08278e0e  ldr r2, [pc, #0x1bc]
 *   0x08278e10  mov.w r3, #0x144
 *   0x08278e14  add.w r1, r2, #0x4a
 *   0x08278e18  bl #0x81fc7fc
 *   0x08278e1c  mov r6, r4
 *   0x08278e1e  b #0x8278d4c
 *   0x08278e20  mov r6, r0
 *   0x08278e22  cbnz r7, #0x8278e34
 *   0x08278e24  ldr r2, [pc, #0x1a8]
 *   0x08278e26  movw r3, #0x149
 *   0x08278e2a  add.w r1, r2, #0x4a
 *   0x08278e2e  mov r0, r7
 *   0x08278e30  bl #0x81fc7fc
 *   0x08278e34  ldrh.w r3, [r5, #1]
 *   0x08278e38  strh r3, [r4, #0x14]
 *   0x08278e3a  ldrh.w r3, [r5, #3]
 *   0x08278e3e  strh r3, [r4, #0x1c]
 *   0x08278e40  ldrb r3, [r5, #5]
 *   0x08278e42  strb r3, [r4, #0x1e]
 *   0x08278e44  ldrb r3, [r5, #6]
 *   0x08278e46  strb.w r3, [r4, #0x22]
 *   0x08278e4a  ldrb r3, [r5, #0x11]
 *   0x08278e4c  strb r3, [r4, #0x1f]
 *   0x08278e4e  ldr r3, [pc, #0x174]
 *   0x08278e50  ldr.w r2, [r5, #0xd]
 *   0x08278e54  str r2, [r3]
 *   0x08278e56  ldrb r3, [r5, #0x12]
 *   0x08278e58  strb.w r3, [r4, #0x42]
 *   0x08278e5c  ldrb r3, [r5, #0x13]
 *   0x08278e5e  strb.w r3, [r4, #0x20]
 *   0x08278e62  ldrb r3, [r5, #0x14]
 *   0x08278e64  strb.w r3, [r4, #0x6e]
 *   0x08278e68  add.w sl, r4, #0x23
 *   0x08278e6c  movs r2, #6
 *   0x08278e6e  adds r1, r5, #7
 *   0x08278e70  mov r0, sl
 *   0x08278e72  bl #0x8283798
 *   0x08278e76  ldrb.w r2, [r4, #0x42]
 *   0x08278e7a  ldrb.w r3, [r4, #0x22]
 *   0x08278e7e  str r2, [sp, #0x10]
 *   0x08278e80  ldrb r2, [r4, #0x1f]
 *   0x08278e82  str r2, [sp, #0xc]
 *   0x08278e84  ldrh r2, [r4, #0x14]
 *   0x08278e86  str r2, [sp, #8]
 *   0x08278e88  ldrb r2, [r4, #0x1e]
 *   0x08278e8a  str r2, [sp, #4]
 *   0x08278e8c  ldrh r2, [r4, #0x1c]
 *   0x08278e8e  ldr r1, [pc, #0x144]
 *   0x08278e90  ldr r0, [pc, #0x114]
 *   0x08278e92  str r2, [sp]
 *   0x08278e94  movs r2, #6
 *   0x08278e96  bl #0x81fc2e4
 *   0x08278e9a  movs r0, #0x40
 *   0x08278e9c  bl #0x8277480
 *   0x08278ea0  movs r7, #0
 *   0x08278ea2  movs r3, #0x61
 *   0x08278ea4  ldr.w sb, [pc, #0x108]
 *   0x08278ea8  strb r3, [r4, #0x18]
 *   0x08278eaa  mov r8, r7
 *   0x08278eac  ldr.w r3, [sb]
 *   0x08278eb0  cmp r8, r3
 *   0x08278eb2  blo #0x8278f62
 *   0x08278eb4  ldr.w sb, [pc, #0x13c]
 *   0x08278eb8  ldr r1, [pc, #0x11c]
 *   0x08278eba  mov r0, sb
 *   0x08278ebc  bl #0x8282d38
 *   0x08278ec0  mov r8, r0
 *   0x08278ec2  cbz r0, #0x8278ee8
 *   0x08278ec4  str r4, [sp, #8]
 *   0x08278ec6  ldrh r3, [r4, #0x16]
 *   0x08278ec8  ldr r1, [pc, #0x110]
 *   0x08278eca  orr.w r3, r3, sb
 *   0x08278ece  str r3, [sp, #4]
 *   0x08278ed0  ldr r3, [r0, #8]
 *   0x08278ed2  str r3, [sp]
 *   0x08278ed4  ldr r3, [r0, #4]
 *   0x08278ed6  ldr r0, [pc, #0xd0]
 *   0x08278ed8  movs r2, #4
 *   0x08278eda  bl #0x81fc2e4
 *   0x08278ede  ldrh r0, [r4, #0x16]
 *   0x08278ee0  orr.w r0, r0, sb
 *   0x08278ee4  strd r0, r4, [r8, #4]
 *   0x08278ee8  cmp.w fp, #0x15
 *   0x08278eec  bls #0x8278f2a
 *   0x08278eee  movs r0, #0
 *   0x08278ef0  bl #0x82757dc
 *   0x08278ef4  mov r8, r0
 *   0x08278ef6  cbnz r0, #0x8278f06
 *   0x08278ef8  ldr r2, [pc, #0xe4]
 *   0x08278efa  mov.w r3, #0x168
 *   0x08278efe  add.w r1, r2, #0x4a
 *   0x08278f02  bl #0x81fc7fc
 *   0x08278f06  str.w r4, [r8]
 *   0x08278f0a  ldrh.w r3, [r5, #0x15]
 *   0x08278f0e  strh.w r3, [r8, #4]
 *   0x08278f12  ldrb r3, [r5, #0x17]
 *   0x08278f14  strb.w r3, [r8, #6]
 *   0x08278f18  ldrb r3, [r5, #0x18]
 *   0x08278f1a  strb.w r3, [r8, #7]
 *   0x08278f1e  ldrb r3, [r5, #0x19]
 *   0x08278f20  strb.w r3, [r8, #8]
 *   0x08278f24  ldrb r3, [r5, #0x1a]
 *   0x08278f26  strb.w r3, [r8, #9]
 *   0x08278f2a  ldr r3, [pc, #0x84]
 *   0x08278f2c  ldr r3, [r3]
 *   0x08278f2e  cmp r7, r3
 *   0x08278f30  bne.w #0x8278d4c
 *   0x08278f34  ldr r0, [pc, #0x7c]
 *   0x08278f36  bl #0x82752bc
 *   0x08278f3a  mov r4, r0
 *   0x08278f3c  cbnz r0, #0x8278f98
 *   0x08278f3e  ldr r2, [pc, #0xa4]
 *   0x08278f40  mov.w r3, #0x1b8
 *   0x08278f44  add.w r1, r2, #0x4a
 *   0x08278f48  bl #0x81fc7fc
 *   0x08278f4c  ldr r0, [pc, #0x98]
 *   0x08278f4e  bl #0x8277980
 *   0x08278f52  ldr r3, [pc, #0x98]
 *   0x08278f54  ldr r0, [pc, #0x98]
 *   0x08278f56  movw r2, #0x1388
 *   0x08278f5a  movs r1, #0
 *   0x08278f5c  bl #0x8282cb4
 *   0x08278f60  b #0x8278db4
 *   0x08278f62  ldr.w r1, [sb, #0x10]
 *   0x08278f66  lsl.w r3, r8, #3
 *   0x08278f6a  movs r2, #6
 *   0x08278f6c  add.w r1, r1, r8, lsl #3
 *   0x08278f70  mov r0, sl
 *   0x08278f72  str r3, [sp, #0x1c]
 *   0x08278f74  bl #0x8283808
 *   0x08278f78  ldr r3, [sp, #0x1c]
 *   0x08278f7a  ldr.w r2, [sb, #0x10]
 *   0x08278f7e  add r3, r2
 *   0x08278f80  cbnz r0, #0x8278f8c
 *   0x08278f82  ldrh r2, [r3, #6]
 *   0x08278f84  strh r2, [r4, #0x16]
 *   0x08278f86  strh r0, [r3, #6]
 *   0x08278f88  adds r7, #1
 *   0x08278f8a  b #0x8278f92
 *   0x08278f8c  ldrh r3, [r3, #6]
 *   0x08278f8e  cmp r3, #0
 *   0x08278f90  beq #0x8278f88
 *   0x08278f92  add.w r8, r8, #1
 *   0x08278f96  b #0x8278eac
 *   0x08278f98  ldr r1, [pc, #0x4c]
 *   0x08278f9a  movs r2, #6
 *   0x08278f9c  adds r0, #0x23
 *   0x08278f9e  bl #0x8283798
 *   0x08278fa2  movs r3, #0x41
 *   0x08278fa4  strb r3, [r4, #0x18]
 *   0x08278fa6  b #0x8278f4c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bd08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082716fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827502c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277480(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277980(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e68(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08278ce0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08278ce0;
L08278ce0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r6 = r0;
    r3 = r0;
    r4 = r1;
    r0 = 0x0830F803u;
    r1 = 0x06046950u;
    r5 = r2;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = ext_082716fc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000040u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278dfe;
L08278d18:
    r0 = r4;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08278db4;
L08278d24:
    r5 = 0x1424144Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278dba;
L08278d2c:
    r0 = ext_08295e68(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x1424152Cu;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L08278d54;
L08278d3c:
    r2 = 0x060D8C8Bu;
    r3 = 0x00000186u;
L08278d42:
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r6 = 0x03FFFFF1u;
L08278d4c:
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08278d54:
    if (r6 == 0) goto L08278d64;
L08278d56:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    { uint64_t _s = (uint64_t)(r0) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x00000031u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint8_t)r3;
L08278d64:
    r0 = r4;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08278d76;
L08278d6e:
    r2 = 0x060D8CF2u;
    r3 = 0x0191u;
    goto L08278d42;
L08278d76:
    r3 = 0x142086B0u;
    r2 = 0x1388u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x0000A000u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint16_t)r3;
    r3 = 0x01000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28)) = (uint32_t)r3;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 34)) = (uint8_t)r3;
    r0 = 0x00000030u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08277480(r0, r1, r2, r3);
    r3 = 0x00000030u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r3;
    r1 = 0x1424152Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000023u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08277980(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
L08278db2:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08278db4:
    r0 = ext_082716fc(r0, r1, r2, r3);
    goto L08278d4c;
L08278dba:
    r0 = ext_082757dc(r0, r1, r2, r3);
    if (r0 == 0) goto L08278dce;
L08278dc0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08278dce;
L08278dc6:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
L08278dce:
    r3 = 0x14241518u;
    r1 = r6;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 368));
    r0 = ext_08281a08(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6 + 0x00000008u;
    r0 = ext_0826bd08(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 22));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | 0x10000000u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint16_t)r4;
    r0 = (r0 | 0x000F0000u);
    r0 = ext_08282b50(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_0827502c(r0, r1, r2, r3);
    goto L08278db2;
L08278dfe:
    r7 = r5;
    r0 = r4;
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 1;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08278e20;
L08278e0e:
    r2 = 0x060D8D54u;
    r3 = 0x00000144u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r6 = r4;
    goto L08278d4c;
L08278e20:
    r6 = r0;
    if (r7 != 0) goto L08278e34;
L08278e24:
    r2 = 0x060D8DE0u;
    r3 = 0x0149u;
    r1 = r2 + 0x0000004Au;
    r0 = r7;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08278e34:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    r3 = 0x142086B0u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 110)) = (uint8_t)r3;
    r10 = r4 + 0x00000023u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r10;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r1 = 0x06046B2Au;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08277480(r0, r1, r2, r3);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000061u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x1424144Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r3;
    r8 = r7;
L08278eac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08278f62;
L08278eb4:
    r9 = 0x100F0000u;
    r1 = 0x0827898Du;
    r0 = r9;
    r0 = ext_08282d38(r0, r1, r2, r3);
    r8 = r0;
    if (r0 == 0) goto L08278ee8;
L08278ec4:
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r1 = 0x060468CCu;
    r3 = (r3 | r9);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = 0x0830F803u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = (r0 | r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 4)) + 4) = r4;
L08278ee8:
    { int64_t _d = (int64_t)(r11) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000015u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08278f2a;
L08278eee:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082757dc(r0, r1, r2, r3);
    r8 = r0;
    if (r0 != 0) goto L08278f06;
L08278ef8:
    r2 = 0x060D8E33u;
    r3 = 0x00000168u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08278f06:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r4;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 21));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 23));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 7)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 9)) = (uint8_t)r3;
L08278f2a:
    r3 = 0x1424144Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278d4c;
L08278f34:
    r0 = 0x1424152Cu;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08278f98;
L08278f3e:
    r2 = 0x060D8EAFu;
    r3 = 0x000001B8u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08278f4c:
    r0 = 0x14241460u;
    r0 = ext_08277980(r0, r1, r2, r3);
    r3 = 0x08274F8Du;
    r0 = 0x1000FFFFu;
    r2 = 0x1388u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282cb4(r0, r1, r2, r3);
    goto L08278db4;
L08278f62:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 16));
    r3 = r8 << (0x00000003u & 0xFFu);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + sh_lsl(r8, 3u);
    r0 = r10;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_08283808(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 16));
    r3 = r3 + r2;
    if (r0 != 0) goto L08278f8c;
L08278f82:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r0;
L08278f88:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08278f92;
L08278f8c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08278f88;
L08278f92:
    r8 = r8 + 0x00000001u;
    goto L08278eac;
L08278f98:
    r1 = 0x14241460u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x00000041u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r3;
    goto L08278f4c;
    return r0;
}
