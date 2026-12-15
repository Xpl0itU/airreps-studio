/*
 * func_081fe89c — S865 CM4 image, flash 0x081FE89C, 362 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fe89c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081fe8a0  sub sp, #0x24
 *   0x081fe8a2  mov sl, r2
 *   0x081fe8a4  mov r4, r1
 *   0x081fe8a6  mov r7, r0
 *   0x081fe8a8  bl #0x8221b84
 *   0x081fe8ac  mov fp, r0
 *   0x081fe8ae  bl #0x82219fc
 *   0x081fe8b2  mov sb, r0
 *   0x081fe8b4  bl #0x8221a30
 *   0x081fe8b8  mov r1, r0
 *   0x081fe8ba  mov r8, r0
 *   0x081fe8bc  movs r0, #0
 *   0x081fe8be  bl #0x81fdff0
 *   0x081fe8c2  movs r1, #3
 *   0x081fe8c4  mov r6, r0
 *   0x081fe8c6  movs r0, #2
 *   0x081fe8c8  bl #0x81fdff0
 *   0x081fe8cc  mov r5, r0
 *   0x081fe8ce  cbz r4, #0x81fe90a
 *   0x081fe8d0  cbz r6, #0x81fe8d4
 *   0x081fe8d2  cbnz r0, #0x81fe8e2
 *   0x081fe8d4  ldr r1, [pc, #0x130]
 *   0x081fe8d6  movw r2, #0x386
 *   0x081fe8da  add.w r0, r1, #0x5b
 *   0x081fe8de  bl #0x8267e20
 *   0x081fe8e2  ldr r3, [r7]
 *   0x081fe8e4  str r3, [sp, #8]
 *   0x081fe8e6  ldrb r3, [r6, #0xd]
 *   0x081fe8e8  str r3, [sp, #4]
 *   0x081fe8ea  ldrb r3, [r6, #0xc]
 *   0x081fe8ec  ldr r1, [pc, #0x11c]
 *   0x081fe8ee  ldr r0, [pc, #0x120]
 *   0x081fe8f0  str r3, [sp]
 *   0x081fe8f2  movs r2, #4
 *   0x081fe8f4  mov r3, fp
 *   0x081fe8f6  bl #0x8309260
 *   0x081fe8fa  ldrb r2, [r5, #0xd]
 *   0x081fe8fc  ldrb r3, [r5, #0xc]
 *   0x081fe8fe  ldr r1, [pc, #0x114]
 *   0x081fe900  str r2, [sp]
 *   0x081fe902  ldr r0, [pc, #0x10c]
 *   0x081fe904  movs r2, #2
 *   0x081fe906  bl #0x8309260
 *   0x081fe90a  cmp.w fp, #0x40
 *   0x081fe90e  bne #0x81fe982
 *   0x081fe910  cbz r4, #0x81fe93c
 *   0x081fe912  movs r2, #6
 *   0x081fe914  mov r1, sb
 *   0x081fe916  mov r0, r6
 *   0x081fe918  bl #0x820c1e6
 *   0x081fe91c  movs r4, #1
 *   0x081fe91e  movs r3, #0
 *   0x081fe920  strh r3, [r6, #0xc]
 *   0x081fe922  strb r4, [r6, #0xe]
 *   0x081fe924  movs r2, #6
 *   0x081fe926  mov r1, r7
 *   0x081fe928  mov r0, r5
 *   0x081fe92a  bl #0x820c1e6
 *   0x081fe92e  movw r3, #0x303
 *   0x081fe932  strh r3, [r5, #0xc]
 *   0x081fe934  strb r4, [r5, #0xe]
 *   0x081fe936  add sp, #0x24
 *   0x081fe938  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x081fe93c  mov r1, r7
 *   0x081fe93e  mov.w r0, #0x50000000
 *   0x081fe942  str r4, [sp, #0x18]
 *   0x081fe944  strh.w r4, [sp, #0x1c]
 *   0x081fe948  bl #0x8296754
 *   0x081fe94c  mov r5, r0
 *   0x081fe94e  mov r1, r0
 *   0x081fe950  movs r0, #1
 *   0x081fe952  bl #0x81fdff0
 *   0x081fe956  cbz r0, #0x81fe960
 *   0x081fe958  movs r2, #0x10
 *   0x081fe95a  mov r1, r4
 *   0x081fe95c  bl #0x820c1fc
 *   0x081fe960  add r1, sp, #0x18
 *   0x081fe962  movs r0, #0
 *   0x081fe964  bl #0x81fdff0
 *   0x081fe968  mov r4, r0
 *   0x081fe96a  cmp r0, #0
 *   0x081fe96c  beq #0x81fe936
 *   0x081fe96e  movs r2, #6
 *   0x081fe970  mov r1, r7
 *   0x081fe972  bl #0x820c1e6
 *   0x081fe976  movs r3, #0
 *   0x081fe978  str r5, [r4, #8]
 *   0x081fe97a  strh r3, [r4, #0xc]
 *   0x081fe97c  strb.w sl, [r4, #0xe]
 *   0x081fe980  b #0x81fe936
 *   0x081fe982  tst.w fp, #0x30
 *   0x081fe986  beq #0x81fe936
 *   0x081fe988  ldr.w fp, [pc, #0x8c]
 *   0x081fe98c  movs r4, #0
 *   0x081fe98e  cmp r4, #5
 *   0x081fe990  beq #0x81fe9de
 *   0x081fe992  add.w sl, fp, #8
 *   0x081fe996  movs r2, #6
 *   0x081fe998  mov r1, sl
 *   0x081fe99a  mov r0, r8
 *   0x081fe99c  bl #0x820c214
 *   0x081fe9a0  cbz r0, #0x81fe9fe
 *   0x081fe9a2  movs r2, #6
 *   0x081fe9a4  mov r1, sl
 *   0x081fe9a6  mov r0, r7
 *   0x081fe9a8  bl #0x820c214
 *   0x081fe9ac  cbz r0, #0x81fe9fe
 *   0x081fe9ae  ldr r3, [pc, #0x68]
 *   0x081fe9b0  ldr r1, [pc, #0x68]
 *   0x081fe9b2  ldr r0, [pc, #0x5c]
 *   0x081fe9b4  add.w r3, r3, r4, lsl #4
 *   0x081fe9b8  ldrb r2, [r3, #8]
 *   0x081fe9ba  str r2, [sp, #0x10]
 *   0x081fe9bc  ldrb r2, [r3, #9]
 *   0x081fe9be  str r2, [sp, #0xc]
 *   0x081fe9c0  ldrb r2, [r3, #0xa]
 *   0x081fe9c2  str r2, [sp, #8]
 *   0x081fe9c4  ldrb r2, [r3, #0xb]
 *   0x081fe9c6  str r2, [sp, #4]
 *   0x081fe9c8  ldrb r2, [r3, #0xc]
 *   0x081fe9ca  str r2, [sp]
 *   0x081fe9cc  ldrb r3, [r3, #0xd]
 *   0x081fe9ce  movs r2, #6
 *   0x081fe9d0  bl #0x8309260
 *   0x081fe9d4  movs r2, #0x10
 *   0x081fe9d6  movs r1, #0
 *   0x081fe9d8  mov r0, sl
 *   0x081fe9da  bl #0x820c1fc
 *   0x081fe9de  movs r2, #6
 *   0x081fe9e0  mov r1, sb
 *   0x081fe9e2  mov r0, r6
 *   0x081fe9e4  bl #0x820c1e6
 *   0x081fe9e8  movs r3, #0
 *   0x081fe9ea  strh r3, [r6, #0xc]
 *   0x081fe9ec  movs r2, #6
 *   0x081fe9ee  mov r1, r8
 *   0x081fe9f0  mov r0, r5
 *   0x081fe9f2  bl #0x820c1e6
 *   0x081fe9f6  movw r3, #0x303
 *   0x081fe9fa  strh r3, [r5, #0xc]
 *   0x081fe9fc  b #0x81fe936
 *   0x081fe9fe  adds r4, #1
 *   0x081fea00  add.w fp, fp, #0x10
 *   0x081fea04  b #0x81fe98e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082219fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296754(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_081fe89c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fe89c;
L081fe89c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r10 = r2;
    r4 = r1;
    r7 = r0;
    r0 = ext_08221b84(r0, r1, r2, r3);
    r11 = r0;
    r0 = ext_082219fc(r0, r1, r2, r3);
    r9 = r0;
    r0 = ext_08221a30(r0, r1, r2, r3);
    r1 = r0;
    r8 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fdff0(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fdff0(r0, r1, r2, r3);
    r5 = r0;
    if (r4 == 0) goto L081fe90a;
L081fe8d0:
    if (r6 == 0) goto L081fe8d4;
L081fe8d2:
    if (r0 != 0) goto L081fe8e2;
L081fe8d4:
    r1 = 0x0605EAEEu;
    r2 = 0x0386u;
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081fe8e2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 13));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r1 = 0x0605EB81u;
    r0 = 0x08338C50u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r11;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r1 = 0x0605EC03u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r0 = 0x08338C50u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081fe90a:
    { int64_t _d = (int64_t)(r11) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000040u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fe982;
L081fe910:
    if (r4 == 0) goto L081fe93c;
L081fe912:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = r6;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r4;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r5;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x0303u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r4;
L081fe936:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fe93c:
    r1 = r7;
    r0 = 0x50000000u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r4;
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r4;
    r0 = ext_08296754(r0, r1, r2, r3);
    r5 = r0;
    r1 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fdff0(r0, r1, r2, r3);
    if (r0 == 0) goto L081fe960;
L081fe958:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
L081fe960:
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fdff0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fe936;
L081fe96e:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r10;
    goto L081fe936;
L081fe982:
    _res = (r11 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fe936;
L081fe988:
    r11 = 0x14231EE8u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081fe98e:
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fe9de;
L081fe992:
    r10 = r11 + 0x00000008u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = r8;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L081fe9fe;
L081fe9a2:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = r7;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L081fe9fe;
L081fe9ae:
    r3 = 0x14231EE8u;
    r1 = 0x0605EC68u;
    r0 = 0x08338C50u;
    r3 = r3 + sh_lsl(r4, 4u);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
L081fe9de:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = r6;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint16_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r5;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x0303u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint16_t)r3;
    goto L081fe936;
L081fe9fe:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r11 = r11 + 0x00000010u;
    goto L081fe98e;
    return r0;
}
