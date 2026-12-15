/*
 * func_0827928c — S865 CM4 image, flash 0x0827928C, 448 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827928c  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08279290  sub sp, #0x28
 *   0x08279292  ldrb r3, [r1]
 *   0x08279294  str r3, [sp, #0x14]
 *   0x08279296  ldrb r3, [r1, #1]
 *   0x08279298  str r3, [sp, #0x10]
 *   0x0827929a  ldrb r3, [r1, #2]
 *   0x0827929c  str r3, [sp, #0xc]
 *   0x0827929e  ldrb r3, [r1, #3]
 *   0x082792a0  str r3, [sp, #8]
 *   0x082792a2  ldrb r3, [r1, #4]
 *   0x082792a4  str r3, [sp, #4]
 *   0x082792a6  ldrb r3, [r1, #5]
 *   0x082792a8  str r3, [sp]
 *   0x082792aa  mov r5, r0
 *   0x082792ac  mov r3, r0
 *   0x082792ae  ldr r1, [pc, #0x19c]
 *   0x082792b0  ldr r0, [pc, #0x19c]
 *   0x082792b2  mov r4, r2
 *   0x082792b4  movs r2, #7
 *   0x082792b6  bl #0x81fc2e4
 *   0x082792ba  cmp r5, #0x20
 *   0x082792bc  bne.w #0x827940a
 *   0x082792c0  cmp r4, #0
 *   0x082792c2  beq.w #0x8279448
 *   0x082792c6  ldr r6, [pc, #0x18c]
 *   0x082792c8  ldrb r3, [r4], #1
 *   0x082792cc  ldr.w r8, [pc, #0x18c]
 *   0x082792d0  ldr.w sb, [pc, #0x194]
 *   0x082792d4  ldr.w sl, [pc, #0x178]
 *   0x082792d8  strb r3, [r6, #1]
 *   0x082792da  movs r7, #0
 *   0x082792dc  ldrb r3, [r6, #1]
 *   0x082792de  cmp r3, r7
 *   0x082792e0  bhi #0x8279316
 *   0x082792e2  strb.w r3, [sp, #0x1c]
 *   0x082792e6  ldr r3, [r6, #4]
 *   0x082792e8  str r3, [sp, #0x20]
 *   0x082792ea  movs r1, #0
 *   0x082792ec  ldr r3, [r6, #8]
 *   0x082792ee  ldr r0, [pc, #0x168]
 *   0x082792f0  str r3, [sp, #0x24]
 *   0x082792f2  add r2, sp, #0x1c
 *   0x082792f4  bl #0x8272104
 *   0x082792f8  ldr r1, [r6, #4]
 *   0x082792fa  cbz r1, #0x827930e
 *   0x082792fc  movw r3, #0x125
 *   0x08279300  ldr r2, [pc, #0x158]
 *   0x08279302  movs r0, #0
 *   0x08279304  bl #0x82824b0
 *   0x08279308  movs r3, #0
 *   0x0827930a  strd r3, r3, [r6, #4]
 *   0x0827930e  ldrb r0, [r6, #1]
 *   0x08279310  add sp, #0x28
 *   0x08279312  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08279316  mov.w r2, #0x114
 *   0x0827931a  mov r1, r8
 *   0x0827931c  movs r0, #1
 *   0x0827931e  bl #0x82828f4
 *   0x08279322  mov r5, r0
 *   0x08279324  cmp r0, #0
 *   0x08279326  beq.w #0x8279448
 *   0x0827932a  movs r2, #0x7c
 *   0x0827932c  movs r1, #0
 *   0x0827932e  bl #0x828380c
 *   0x08279332  ldrb r3, [r4, #0xc]
 *   0x08279334  str r3, [sp, #0x10]
 *   0x08279336  ldrb r3, [r4, #0xd]
 *   0x08279338  str r3, [sp, #0xc]
 *   0x0827933a  ldrb r3, [r4, #0xe]
 *   0x0827933c  str r3, [sp, #8]
 *   0x0827933e  ldrb r3, [r4, #0xf]
 *   0x08279340  str r3, [sp, #4]
 *   0x08279342  ldrb r3, [r4, #0x10]
 *   0x08279344  str r3, [sp]
 *   0x08279346  ldrb r3, [r4, #0x11]
 *   0x08279348  movs r2, #6
 *   0x0827934a  mov r1, sb
 *   0x0827934c  mov r0, sl
 *   0x0827934e  bl #0x81fc2e4
 *   0x08279352  ldrb r2, [r6, #1]
 *   0x08279354  movs r3, #0
 *   0x08279356  cmp r3, r2
 *   0x08279358  blo #0x82793f2
 *   0x0827935a  ldrh r0, [r5, #4]
 *   0x0827935c  cbnz r0, #0x827936a
 *   0x0827935e  ldr r2, [pc, #0x100]
 *   0x08279360  movs r3, #0xe1
 *   0x08279362  add.w r1, r2, #0x4d
 *   0x08279366  bl #0x81fc7fc
 *   0x0827936a  ldrb r3, [r4, #2]
 *   0x0827936c  strb r3, [r5, #0x18]
 *   0x0827936e  ldrb r3, [r4, #3]
 *   0x08279370  strb r3, [r5, #0x19]
 *   0x08279372  ldrb.w r3, [r4, #0x20]
 *   0x08279376  strb.w r3, [r5, #0x37]
 *   0x0827937a  ldrh.w r3, [r4, #0x21]
 *   0x0827937e  strh.w r3, [r5, #0x3d]
 *   0x08279382  ldrh.w r3, [r4, #0x23]
 *   0x08279386  strh.w r3, [r5, #0x3f]
 *   0x0827938a  add.w r1, r4, #0x25
 *   0x0827938e  movs r2, #8
 *   0x08279390  add.w r0, r5, #0x6c
 *   0x08279394  bl #0x8283798
 *   0x08279398  adds r1, r4, #4
 *   0x0827939a  movs r2, #7
 *   0x0827939c  add.w r0, r5, #0x1b
 *   0x082793a0  bl #0x8283798
 *   0x082793a4  add.w r1, r4, #0xb
 *   0x082793a8  movs r2, #7
 *   0x082793aa  add.w r0, r5, #0x22
 *   0x082793ae  bl #0x8283798
 *   0x082793b2  add.w r1, r4, #0x12
 *   0x082793b6  movs r2, #7
 *   0x082793b8  add.w r0, r5, #0x29
 *   0x082793bc  bl #0x8283798
 *   0x082793c0  movs r2, #7
 *   0x082793c2  add.w r1, r4, #0x19
 *   0x082793c6  add.w r0, r5, #0x30
 *   0x082793ca  bl #0x8283798
 *   0x082793ce  ldrb r1, [r4, #0x10]
 *   0x082793d0  ldrb r3, [r4, #0xf]
 *   0x082793d2  ldr.w r0, [r4, #0xb]
 *   0x082793d6  orr.w r3, r3, r1, lsl #8
 *   0x082793da  ldrb r1, [r4, #0x11]
 *   0x082793dc  orr.w r1, r3, r1, lsl #16
 *   0x082793e0  bl #0x81fd6ec
 *   0x082793e4  str r0, [r5, #8]
 *   0x082793e6  mov r0, r5
 *   0x082793e8  bl #0x826bbec
 *   0x082793ec  adds r4, #0x2d
 *   0x082793ee  adds r7, #1
 *   0x082793f0  b #0x82792dc
 *   0x082793f2  ldr r1, [r6, #4]
 *   0x082793f4  ldrh.w r0, [r1, r3, lsl #1]
 *   0x082793f8  ldrh r1, [r4]
 *   0x082793fa  cmp r0, r1
 *   0x082793fc  ittt eq
 *   0x082793fe  ldr r1, [r6, #8]
 *   0x08279400  ldrh.w r1, [r1, r3, lsl #1]
 *   0x08279404  strh r1, [r5, #4]
 *   0x08279406  adds r3, #1
 *   0x08279408  b #0x8279356
 *   0x0827940a  cmp r5, #0x40
 *   0x0827940c  bne #0x8279448
 *   0x0827940e  ldr r4, [pc, #0x54]
 *   0x08279410  ldr r0, [r4, #0x30]!
 *   0x08279414  movs r6, #0
 *   0x08279416  cbz r0, #0x8279438
 *   0x08279418  ldrb.w r3, [r0, #0x76]
 *   0x0827941c  ldr r5, [r0]
 *   0x0827941e  cbz r3, #0x8279442
 *   0x08279420  str r5, [r4]
 *   0x08279422  strb r6, [r0]
 *   0x08279424  strb r6, [r0, #1]
 *   0x08279426  strb r6, [r0, #2]
 *   0x08279428  strb r6, [r0, #3]
 *   0x0827942a  bl #0x827161c
 *   0x0827942e  cbnz r5, #0x8279440
 *   0x08279430  strb r5, [r4]
 *   0x08279432  strb r5, [r4, #1]
 *   0x08279434  strb r5, [r4, #2]
 *   0x08279436  strb r5, [r4, #3]
 *   0x08279438  ldr r3, [pc, #0x18]
 *   0x0827943a  movs r0, #0
 *   0x0827943c  strb r0, [r3, #1]
 *   0x0827943e  b #0x8279310
 *   0x08279440  mov r0, r4
 *   0x08279442  mov r4, r0
 *   0x08279444  mov r0, r5
 *   0x08279446  b #0x8279416
 *   0x08279448  movs r0, #0
 *   0x0827944a  b #0x8279310
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd6ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bbec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827161c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0827928c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827928c;
L0827928c:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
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
    r5 = r0;
    r3 = r0;
    r1 = 0x060464A2u;
    r0 = 0x0830F803u;
    r4 = r2;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827940a;
L082792c0:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08279448;
L082792c6:
    r6 = 0x142086D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 1;
    r8 = 0x0832C789u;
    r9 = 0x06046334u;
    r10 = 0x0830F803u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1)) = (uint8_t)r3;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082792dc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08279316;
L082792e2:
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = 0x10000039u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = ext_08272104(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    if (r1 == 0) goto L0827930e;
L082792fc:
    r3 = 0x0125u;
    r2 = 0x0832C789u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4)) + 4) = r3;
L0827930e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
L08279310:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08279316:
    r2 = 0x00000114u;
    r1 = r8;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08279448;
L0827932a:
    r2 = 0x0000007Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = r10;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08279356:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082793f2;
L0827935a:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r0 != 0) goto L0827936a;
L0827935e:
    r2 = 0x060D8F90u;
    r3 = 0x000000E1u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Du;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827936a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 55)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 61)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 35));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 63)) = (uint16_t)r3;
    r1 = r4 + 0x00000025u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000006Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000001Bu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = r4 + 0x0000000Bu;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000022u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = r4 + 0x00000012u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000029u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000019u;
    r0 = r5 + 0x00000030u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r3 = (r3 | sh_lsl(r1, 8u));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r1 = (r3 | sh_lsl(r1, 16u));
    r0 = ext_081fd6ec(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r0;
    r0 = r5;
    r0 = ext_0826bbec(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x0000002Du);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000002Du) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082792dc;
L082793f2:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1)));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    }
    if (fZ) {
        r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1)));
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r1;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08279356;
L0827940a:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08279448;
L0827940e:
    r4 = 0x14241518u;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08279416:
    if (r0 == 0) goto L08279438;
L08279418:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 118));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 == 0) goto L08279442;
L08279420:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r6;
    r0 = ext_0827161c(r0, r1, r2, r3);
    if (r5 != 0) goto L08279440;
L08279430:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r5;
L08279438:
    r3 = 0x142086D0u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r0;
    goto L08279310;
L08279440:
    r0 = r4;
L08279442:
    r4 = r0;
    r0 = r5;
    goto L08279416;
L08279448:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08279310;
    return r0;
}
