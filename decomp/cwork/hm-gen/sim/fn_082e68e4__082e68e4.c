/*
 * fn_082e68e4 — S865 CM4 image, flash 0x082E68E4, 176 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082e68e4  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082e68e8  mov r4, r0
 *   0x082e68ea  sub sp, #0x14
 *   0x082e68ec  movs r6, #0
 *   0x082e68ee  ldrd r3, sl, [r4, #0xc]
 *   0x082e68f2  strd r6, r6, [sp, #8]
 *   0x082e68f6  ldrd r1, r0, [r0, #4]
 *   0x082e68fa  ldr r2, [r3]
 *   0x082e68fc  ldr r7, [r4, #0x14]
 *   0x082e68fe  movw r3, #0x4e2
 *   0x082e6902  umull r2, r3, r2, r3
 *   0x082e6906  lsr.w fp, r2, #2
 *   0x082e690a  subs r0, r0, r1
 *   0x082e690c  orr.w fp, fp, r3, lsl #30
 *   0x082e6910  lsrs r5, r3, #2
 *   0x082e6912  bl #0x81ca424
 *   0x082e6916  ldr r3, [pc, #0x7c]
 *   0x082e6918  movs r2, #0
 *   0x082e691a  bl #0x81ca518
 *   0x082e691e  ldr r3, [pc, #0x74]
 *   0x082e6920  movs r2, #0
 *   0x082e6922  bl #0x81ca518
 *   0x082e6926  mov r8, r0
 *   0x082e6928  ldr r0, [r4]
 *   0x082e692a  mov sb, r1
 *   0x082e692c  bl #0x81ca424
 *   0x082e6930  mov r2, r0
 *   0x082e6932  mov r3, r1
 *   0x082e6934  mov r0, r8
 *   0x082e6936  mov r1, sb
 *   0x082e6938  bl #0x81ca76c
 *   0x082e693c  bl #0x81caadc
 *   0x082e6940  bl #0x81cae68
 *   0x082e6944  subs.w fp, fp, r0
 *   0x082e6948  sbc.w r5, r5, r1
 *   0x082e694c  movw r2, #0x4e2
 *   0x082e6950  movs r3, #0
 *   0x082e6952  mov r0, fp
 *   0x082e6954  mov r1, r5
 *   0x082e6956  bl #0x81cae38
 *   0x082e695a  lsls r0, r0, #2
 *   0x082e695c  str r0, [sp, #8]
 *   0x082e695e  movw r2, #0x4e2
 *   0x082e6962  movs r3, #0
 *   0x082e6964  mov r0, fp
 *   0x082e6966  mov r1, r5
 *   0x082e6968  bl #0x81cae38
 *   0x082e696c  mov r3, r6
 *   0x082e696e  strh.w r2, [sp, #0xc]
 *   0x082e6972  mov r1, sl
 *   0x082e6974  add r2, sp, #8
 *   0x082e6976  mov r0, sp
 *   0x082e6978  bl #0x82e6876
 *   0x082e697c  ldr r2, [r7]
 *   0x082e697e  ldr r3, [sp]
 *   0x082e6980  cmp r2, r3
 *   0x082e6982  bls #0x82e698e
 *   0x082e6984  movs r2, #8
 *   0x082e6986  mov r1, sp
 *   0x082e6988  mov r0, r7
 *   0x082e698a  bl #0x820e4aa
 *   0x082e698e  add sp, #0x14
 *   0x082e6990  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ca424(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ca518(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ca76c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081caadc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cae38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cae68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6876(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082e68e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e68e4;
L082e68e4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r10 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) + 4);
    *(volatile uint32_t *)((_frame + 976)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r6;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) + 4);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = 0x04E2u;
    { uint64_t _p = (uint64_t)r2 * (uint64_t)r3; r2 = (uint32_t)_p; r3 = (uint32_t)(_p >> 32); }
    r11 = r2 >> (0x00000002u & 0xFFu);
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r11 = (r11 | sh_lsl(r3, 30u));
    r5 = sh_lsr(r3, 0x00000002u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081ca424(r0, r1, r2, r3);
    r3 = 0x408F4000u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ca518(r0, r1, r2, r3);
    r3 = 0x408F4000u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ca518(r0, r1, r2, r3);
    r8 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r9 = r1;
    r0 = ext_081ca424(r0, r1, r2, r3);
    r2 = r0;
    r3 = r1;
    r0 = r8;
    r1 = r9;
    r0 = ext_081ca76c(r0, r1, r2, r3);
    r0 = ext_081caadc(r0, r1, r2, r3);
    r0 = ext_081cae68(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r11) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r0)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = _res;
    { int64_t _d = (int64_t)(r5) - (r1) - (1 - fC);
      _res = (uint32_t)_d; }
    r5 = _res;
    r2 = 0x04E2u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r1 = r5;
    r0 = ext_081cae38(r0, r1, r2, r3);
    r0 = sh_lsl(r0, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r2 = 0x04E2u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r1 = r5;
    r0 = ext_081cae38(r0, r1, r2, r3);
    r3 = r6;
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r2;
    r1 = r10;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 968);
    r0 = ext_082e6876(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = *(volatile uint32_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082e698e;
L082e6984:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968);
    r0 = r7;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
L082e698e:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
