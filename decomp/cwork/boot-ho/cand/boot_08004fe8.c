/*
 * boot_08004fe8 — boot region, flash 0x08004FE8, entry of shared-body
 * unit span [0x08004FE8, 0x08005118).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08004fe8  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08004fec  sub sp, #0x150
 *   0x08004fee  mov r6, r0
 *   0x08004ff0  mov r7, r1
 *   0x08004ff2  mov r5, r2
 *   0x08004ff4  movs r1, #0
 *   0x08004ff6  movs r2, #0x7c
 *   0x08004ff8  add r0, sp, #8
 *   0x08004ffa  str r1, [sp, #4]
 *   0x08004ffc  bl #0x8008b38
 *   0x08005000  cmp r6, #0
 *   0x08005002  beq.w #0x800510c
 *   0x08005006  movs r1, #0
 *   0x08005008  movs r2, #0x20
 *   0x0800500a  mov r0, r6
 *   0x0800500c  bl #0x8008b38
 *   0x08005010  movs r1, #0
 *   0x08005012  cbnz r5, #0x800501c
 *   0x08005014  movs r0, #0
 *   0x08005016  add sp, #0x150
 *   0x08005018  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x0800501c  movs r2, #0xcc
 *   0x0800501e  add r0, sp, #0x84
 *   0x08005020  bl #0x8008b38
 *   0x08005024  ldr.w r8, [pc, #0xec]
 *   0x08005028  bl #0x800406c
 *   0x0800502c  adds r0, #0x64
 *   0x0800502e  beq #0x8005050
 *   0x08005030  movs r0, #0x92
 *   0x08005032  bl #0x800b84c
 *   0x08005036  movs r1, #2
 *   0x08005038  add r0, sp, #0x84
 *   0x0800503a  bl #0x8008658
 *   0x0800503e  mov r4, r0
 *   0x08005040  movs r0, #0x92
 *   0x08005042  bl #0x800ba4c
 *   0x08005046  movs r3, #0
 *   0x08005048  adds r4, #0x64
 *   0x0800504a  strb.w r3, [r8, #0x19e]
 *   0x0800504e  bne #0x8005058
 *   0x08005050  movs r0, #1
 *   0x08005052  bl #0x800c008
 *   0x08005056  b #0x8005028
 *   0x08005058  ldr.w r8, [pc, #0xb8]
 *   0x0800505c  movs r4, #0x80
 *   0x0800505e  cbnz r5, #0x8005094
 *   0x08005060  ldr r5, [pc, #0xb0]
 *   0x08005062  bl #0x800406c
 *   0x08005066  adds r0, #0x64
 *   0x08005068  beq #0x800508c
 *   0x0800506a  movs r0, #0x92
 *   0x0800506c  bl #0x800b84c
 *   0x08005070  movs r2, #2
 *   0x08005072  mov r1, r6
 *   0x08005074  add r0, sp, #0x84
 *   0x08005076  bl #0x8008880
 *   0x0800507a  mov r4, r0
 *   0x0800507c  movs r0, #0x92
 *   0x0800507e  bl #0x800ba4c
 *   0x08005082  movs r3, #0
 *   0x08005084  adds r4, #0x64
 *   0x08005086  strb.w r3, [r5, #0x19e]
 *   0x0800508a  bne #0x8005014
 *   0x0800508c  movs r0, #1
 *   0x0800508e  bl #0x800c008
 *   0x08005092  b #0x8005062
 *   0x08005094  cmp r5, #0x7f
 *   0x08005096  it ls
 *   0x08005098  mov r4, r5
 *   0x0800509a  mov r2, r4
 *   0x0800509c  add r1, sp, #4
 *   0x0800509e  mov r0, r7
 *   0x080050a0  bl #0x8004104
 *   0x080050a4  cbnz r0, #0x8005110
 *   0x080050a6  bl #0x800406c
 *   0x080050aa  adds r0, #0x64
 *   0x080050ac  bne #0x80050b6
 *   0x080050ae  movs r0, #1
 *   0x080050b0  bl #0x800c008
 *   0x080050b4  b #0x80050a6
 *   0x080050b6  movs r0, #0x92
 *   0x080050b8  bl #0x800b84c
 *   0x080050bc  mov sb, r4
 *   0x080050be  add.w sl, sp, #4
 *   0x080050c2  cmp.w sb, #0xff
 *   0x080050c6  bls #0x80050e0
 *   0x080050c8  mov r1, sl
 *   0x080050ca  movs r3, #2
 *   0x080050cc  mov.w r2, #0x100
 *   0x080050d0  add r0, sp, #0x84
 *   0x080050d2  bl #0x80087e0
 *   0x080050d6  add.w sl, sl, #0x100
 *   0x080050da  sub.w sb, sb, #0x100
 *   0x080050de  b #0x80050c2
 *   0x080050e0  mvn r0, #0xff
 *   0x080050e4  lsrs r2, r4, #8
 *   0x080050e6  mla r2, r0, r2, r4
 *   0x080050ea  bic r1, r4, #0xff
 *   0x080050ee  add r0, sp, #4
 *   0x080050f0  movs r3, #2
 *   0x080050f2  add r1, r0
 *   0x080050f4  add r0, sp, #0x84
 *   0x080050f6  bl #0x80087e0
 *   0x080050fa  movs r0, #0x92
 *   0x080050fc  bl #0x800ba4c
 *   0x08005100  movs r3, #0
 *   0x08005102  strb.w r3, [r8, #0x19e]
 *   0x08005106  add r7, r4
 *   0x08005108  subs r5, r5, r4
 *   0x0800510a  b #0x800505e
 *   0x0800510c  movs r0, #0xff
 *   0x0800510e  b #0x8005016
 *   0x08005110  movs r0, #1
 *   0x08005112  b #0x8005016
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800406c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008658(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080087e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008880(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b84c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800ba4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c008(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08004fe8"), used))
uint32_t boot_08004fe8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004fe8;
L08004fe8:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r7 = r1;
    r5 = r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000007Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 656) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 660)) = (uint32_t)r1;
    r0 = ext_08008b38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800510c;
L08005006:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r5 != 0) goto L0800501c;
L08005014:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08005016:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800501c:
    r2 = 0x000000CCu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 656) + 0x00000084u;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r8 = 0x04015000u;
L08005028:
    r0 = ext_0800406c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000064u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000064u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L08005050;
L08005030:
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 656) + 0x00000084u;
    r0 = ext_08008658(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800ba4c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000064u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000064u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 414)) = (uint8_t)r3;
    if (!fZ) goto L08005058;
L08005050:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c008(r0, r1, r2, r3);
    goto L08005028;
L08005058:
    r8 = 0x04015000u;
    r4 = 0x00000080u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800505e:
    if (r5 != 0) goto L08005094;
L08005060:
    r5 = 0x04015000u;
L08005062:
    r0 = ext_0800406c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000064u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000064u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0800508c;
L0800506a:
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 656) + 0x00000084u;
    r0 = ext_08008880(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800ba4c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000064u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000064u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 414)) = (uint8_t)r3;
    if (!fZ) goto L08005014;
L0800508c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c008(r0, r1, r2, r3);
    goto L08005062;
L08005094:
    { int64_t _d = (int64_t)(r5) - (0x0000007Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000007Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r4 = r5;
    }
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 656) + 0x00000004u;
    r0 = r7;
    r0 = ext_08004104(r0, r1, r2, r3);
    if (r0 != 0) goto L08005110;
L080050a6:
    r0 = ext_0800406c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000064u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000064u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (!fZ) goto L080050b6;
L080050ae:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c008(r0, r1, r2, r3);
    goto L080050a6;
L080050b6:
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r9 = r4;
    r10 = (uint32_t)(uintptr_t)(_frame + 656) + 0x00000004u;
L080050c2:
    { int64_t _d = (int64_t)(r9) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x000000FFu)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080050e0;
L080050c8:
    r1 = r10;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 656) + 0x00000084u;
    r0 = ext_080087e0(r0, r1, r2, r3);
    r10 = r10 + 0x00000100u;
    r9 = r9 - 0x00000100u;
    goto L080050c2;
L080050e0:
    r0 = ~0x000000FFu;
    r2 = sh_lsr(r4, 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r0 * r2 + r4;
    r1 = (r4 & ~0x000000FFu);
    r0 = (uint32_t)(uintptr_t)(_frame + 656) + 0x00000004u;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 656) + 0x00000084u;
    r0 = ext_080087e0(r0, r1, r2, r3);
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800ba4c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 414)) = (uint8_t)r3;
    r7 = r7 + r4;
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0800505e;
L0800510c:
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08005016;
L08005110:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08005016;
    return r0;
}
