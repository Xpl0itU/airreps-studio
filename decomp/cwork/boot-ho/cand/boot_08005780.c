/*
 * boot_08005780 — boot region, flash 0x08005780, entry of shared-body
 * unit span [0x08005780, 0x08005984).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08005780  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08005784  sub sp, #0x4c
 *   0x08005786  movs r1, #0
 *   0x08005788  mov r4, r0
 *   0x0800578a  movs r2, #0x18
 *   0x0800578c  add r0, sp, #0x10
 *   0x0800578e  strh.w r1, [sp, #6]
 *   0x08005792  str r1, [sp, #0xc]
 *   0x08005794  bl #0x8008b38
 *   0x08005798  lsls r2, r4, #0x1f
 *   0x0800579a  bpl #0x80057d2
 *   0x0800579c  movs r7, #0
 *   0x0800579e  lsls r3, r4, #0x1e
 *   0x080057a0  bmi #0x80057f2
 *   0x080057a2  bl #0x8004c54
 *   0x080057a6  mov.w r8, #1
 *   0x080057aa  mov r6, r0
 *   0x080057ac  ands r1, r4, #8
 *   0x080057b0  bne #0x80057ce
 *   0x080057b2  movs r2, #0x1c
 *   0x080057b4  add r0, sp, #0x2c
 *   0x080057b6  str r1, [sp, #0x28]
 *   0x080057b8  bl #0x8008b38
 *   0x080057bc  movs r2, #0x20
 *   0x080057be  add r1, sp, #0x28
 *   0x080057c0  movs r0, #8
 *   0x080057c2  bl #0x8004a9c
 *   0x080057c6  ldrb.w r3, [sp, #0x28]
 *   0x080057ca  cmp r3, #0xff
 *   0x080057cc  bne #0x80057fa
 *   0x080057ce  movs r5, #0
 *   0x080057d0  b #0x800584e
 *   0x080057d2  movs r2, #2
 *   0x080057d4  add.w r1, sp, #6
 *   0x080057d8  movs r0, #1
 *   0x080057da  bl #0x8004a9c
 *   0x080057de  cmp r0, #0
 *   0x080057e0  bne #0x800579c
 *   0x080057e2  ldrh.w r7, [sp, #6]
 *   0x080057e6  movw r3, #0xffff
 *   0x080057ea  subs r7, r7, r3
 *   0x080057ec  it ne
 *   0x080057ee  movs r7, #1
 *   0x080057f0  b #0x800579e
 *   0x080057f2  mov.w r8, #0
 *   0x080057f6  mov r6, r8
 *   0x080057f8  b #0x80057ac
 *   0x080057fa  ldrb.w r3, [sp, #0x43]
 *   0x080057fe  orrs r0, r3
 *   0x08005800  ands sb, r0, #0xff
 *   0x08005804  bne #0x80057ce
 *   0x08005806  add r0, sp, #0x28
 *   0x08005808  bl #0x8005e48
 *   0x0800580c  uxtb r5, r0
 *   0x0800580e  cmp r5, #0x1b
 *   0x08005810  bhi #0x80057ce
 *   0x08005812  mov.w r3, #-1
 *   0x08005816  str r3, [sp, #8]
 *   0x08005818  cmp r5, #0
 *   0x0800581a  beq #0x80057ce
 *   0x0800581c  mvn r2, #0xff
 *   0x08005820  mov r1, r5
 *   0x08005822  add r0, sp, #0x28
 *   0x08005824  bl #0x80032d4
 *   0x08005828  movs r2, #4
 *   0x0800582a  mov sl, r0
 *   0x0800582c  add r1, sp, #0x44
 *   0x0800582e  add r0, sp, #8
 *   0x08005830  bl #0x8008b1c
 *   0x08005834  ldr r3, [sp, #8]
 *   0x08005836  cmp sl, r3
 *   0x08005838  bne #0x80057ce
 *   0x0800583a  mov r2, r5
 *   0x0800583c  add r1, sp, #0x28
 *   0x0800583e  add r0, sp, #0xc
 *   0x08005840  bl #0x8008b1c
 *   0x08005844  add r3, sp, #0x48
 *   0x08005846  add r5, r3
 *   0x08005848  strb sb, [r5, #-0x3c]
 *   0x0800584c  movs r5, #1
 *   0x0800584e  ands r4, r4, #0x10
 *   0x08005852  bne #0x80058d6
 *   0x08005854  movs r2, #2
 *   0x08005856  add r1, sp, #0x28
 *   0x08005858  movs r0, #0x10
 *   0x0800585a  strh.w r4, [sp, #0x28]
 *   0x0800585e  bl #0x8004a9c
 *   0x08005862  cbnz r0, #0x800586c
 *   0x08005864  ldrb.w r3, [sp, #0x28]
 *   0x08005868  cmp r3, #0x2f
 *   0x0800586a  beq #0x80058be
 *   0x0800586c  mov.w sb, #1
 *   0x08005870  mov.w sl, #0
 *   0x08005874  ldr r3, [pc, #0xc8]
 *   0x08005876  ldr.w r0, [r3, #0x16c]
 *   0x0800587a  cbz r0, #0x8005884
 *   0x0800587c  movs r2, #0x28
 *   0x0800587e  movs r1, #0
 *   0x08005880  bl #0x8008b38
 *   0x08005884  movs r3, #0
 *   0x08005886  add r1, sp, #8
 *   0x08005888  add r0, sp, #0x28
 *   0x0800588a  str r3, [sp, #0x28]
 *   0x0800588c  strb.w r3, [sp, #8]
 *   0x08005890  bl #0x8004930
 *   0x08005894  mov r4, r0
 *   0x08005896  cbnz r0, #0x80058ac
 *   0x08005898  ldr r2, [sp, #0x28]
 *   0x0800589a  ldr r1, [pc, #0xa8]
 *   0x0800589c  bl #0x80045e0
 *   0x080058a0  ldrb.w fp, [sp, #8]
 *   0x080058a4  cmp.w fp, #0
 *   0x080058a8  beq #0x80058de
 *   0x080058aa  movs r4, #0xfe
 *   0x080058ac  ldr r1, [pc, #0x98]
 *   0x080058ae  mov r2, r4
 *   0x080058b0  movs r0, #0
 *   0x080058b2  bl #0x80045e0
 *   0x080058b6  mov r0, r4
 *   0x080058b8  add sp, #0x4c
 *   0x080058ba  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x080058be  ldrb.w r3, [sp, #0x29]
 *   0x080058c2  cmp r3, #1
 *   0x080058c4  bhi #0x800586c
 *   0x080058c6  ite eq
 *   0x080058c8  mov.w sl, #1
 *   0x080058cc  mov.w sl, #0
 *   0x080058d0  mov.w sb, #1
 *   0x080058d4  b #0x8005874
 *   0x080058d6  mov.w sb, #0
 *   0x080058da  mov sl, sb
 *   0x080058dc  b #0x8005874
 *   0x080058de  mov r1, fp
 *   0x080058e0  ldr r0, [sp, #0x28]
 *   0x080058e2  bl #0x8005658
 *   0x080058e6  ldr r1, [pc, #0x64]
 *   0x080058e8  mov r4, r0
 *   0x080058ea  mov r2, r0
 *   0x080058ec  mov r0, fp
 *   0x080058ee  bl #0x80045e0
 *   0x080058f2  cbnz r4, #0x8005938
 *   0x080058f4  cbz r7, #0x80058fe
 *   0x080058f6  ldrh.w r0, [sp, #6]
 *   0x080058fa  bl #0x8005d96
 *   0x080058fe  cmp.w r8, #0
 *   0x08005902  beq #0x8005914
 *   0x08005904  cbz r6, #0x8005914
 *   0x08005906  movs r0, #0
 *   0x08005908  ldr r1, [pc, #0x44]
 *   0x0800590a  bl #0x80045e0
 *   0x0800590e  movs r0, #1
 *   0x08005910  bl #0x8005d64
 *   0x08005914  cbz r5, #0x8005924
 *   0x08005916  add r0, sp, #0xc
 *   0x08005918  bl #0x8005e48
 *   0x0800591c  uxtb r1, r0
 *   0x0800591e  add r0, sp, #0xc
 *   0x08005920  bl #0x8005ce8
 *   0x08005924  cmp.w sb, #0
 *   0x08005928  beq #0x8005934
 *   0x0800592a  cmp.w sl, #0
 *   0x0800592e  beq #0x800593c
 *   0x08005930  bl #0x8005954
 *   0x08005934  movs r4, #0
 *   0x08005936  b #0x80058b6
 *   0x08005938  movs r4, #0xff
 *   0x0800593a  b #0x80058ac
 *   0x0800593c  mov r4, sl
 *   0x0800593e  b #0x80058b6
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080032d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004930(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004a9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004c54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005658(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005954(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005ce8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005d64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005d96(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005e48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08005780"), used))
uint32_t boot_08005780(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08005780;
L08005780:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000010u;
    *(volatile uint16_t *)((_frame + 918)) = (uint16_t)r1;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r1;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r2 = sh_lsl(r4, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L080057d2;
L0800579c:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800579e:
    r3 = sh_lsl(r4, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L080057f2;
L080057a2:
    r0 = ext_08004c54(r0, r1, r2, r3);
    r8 = 0x00000001u;
    r6 = r0;
L080057ac:
    r1 = (r4 & 0x00000008u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080057ce;
L080057b2:
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r1;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004a9c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 952));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080057fa;
L080057ce:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800584e;
L080057d2:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000006u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004a9c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800579c;
L080057e2:
    r7 = *(volatile uint16_t *)((_frame + 918));
    r3 = 0xFFFFu;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = 0x00000001u;
    }
    goto L0800579e;
L080057f2:
    r8 = 0x00000000u;
    r6 = r8;
    goto L080057ac;
L080057fa:
    r3 = *(volatile uint8_t *)((_frame + 979));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = (r0 & 0x000000FFu);
    _res = r9;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080057ce;
L08005806:
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = ext_08005e48(r0, r1, r2, r3);
    r5 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r5) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Bu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L080057ce;
L08005812:
    r3 = 0xFFFFFFFFu;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080057ce;
L0800581c:
    r2 = ~0x000000FFu;
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = ext_080032d4(r0, r1, r2, r3);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000044u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000008u;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 920));
    { int64_t _d = (int64_t)(r10) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r3)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080057ce;
L0800583a:
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000000Cu;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000048u;
    r5 = r5 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -60)) = (uint8_t)r9;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800584e:
    r4 = (r4 & 0x00000010u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080058d6;
L08005854:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 952)) = (uint16_t)r4;
    r0 = ext_08004a9c(r0, r1, r2, r3);
    if (r0 != 0) goto L0800586c;
L08005864:
    r3 = *(volatile uint8_t *)((_frame + 952));
    { int64_t _d = (int64_t)(r3) - (0x0000002Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080058be;
L0800586c:
    r9 = 0x00000001u;
    r10 = 0x00000000u;
L08005874:
    r3 = 0x04015000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 364));
    if (r0 == 0) goto L08005884;
L0800587c:
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08008b38(r0, r1, r2, r3);
L08005884:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 920)) = (uint8_t)r3;
    r0 = ext_08004930(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L080058ac;
L08005898:
    r2 = *(volatile uint32_t *)((_frame + 952));
    r1 = 0x0400632Du;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r11 = *(volatile uint8_t *)((_frame + 920));
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080058de;
L080058aa:
    r4 = 0x000000FEu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080058ac:
    r1 = 0x04006363u;
    r2 = r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L080058b6:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L080058be:
    r3 = *(volatile uint8_t *)((_frame + 953));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800586c;
L080058c6:
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r10 = 0x00000001u;
    }
    if (!fZ) {
        r10 = 0x00000000u;
    }
    r9 = 0x00000001u;
    goto L08005874;
L080058d6:
    r9 = 0x00000000u;
    r10 = r9;
    goto L08005874;
L080058de:
    r1 = r11;
    r0 = *(volatile uint32_t *)((_frame + 952));
    r0 = ext_08005658(r0, r1, r2, r3);
    r1 = 0x0400634Au;
    r4 = r0;
    r2 = r0;
    r0 = r11;
    r0 = ext_080045e0(r0, r1, r2, r3);
    if (r4 != 0) goto L08005938;
L080058f4:
    if (r7 == 0) goto L080058fe;
L080058f6:
    r0 = *(volatile uint16_t *)((_frame + 918));
    r0 = ext_08005d96(r0, r1, r2, r3);
L080058fe:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005914;
L08005904:
    if (r6 == 0) goto L08005914;
L08005906:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0400638Au;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005d64(r0, r1, r2, r3);
L08005914:
    if (r5 == 0) goto L08005924;
L08005916:
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000000Cu;
    r0 = ext_08005e48(r0, r1, r2, r3);
    r1 = r0 & 0xFFu;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000000Cu;
    r0 = ext_08005ce8(r0, r1, r2, r3);
L08005924:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005934;
L0800592a:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800593c;
L08005930:
    r0 = ext_08005954(r0, r1, r2, r3);
L08005934:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080058b6;
L08005938:
    r4 = 0x000000FFu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080058ac;
L0800593c:
    r4 = r10;
    goto L080058b6;
    return r0;
}
