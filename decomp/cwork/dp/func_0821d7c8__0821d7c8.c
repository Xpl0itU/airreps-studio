/*
 * func_0821d7c8 — S865 CM4 image, flash 0x0821D7C8, 392 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821d7c8  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0821d7cc  sub sp, #0x24
 *   0x0821d7ce  strd r2, r3, [sp]
 *   0x0821d7d2  ldr r0, [pc, #0x17c]
 *   0x0821d7d4  mov r4, r2
 *   0x0821d7d6  mov r5, r1
 *   0x0821d7d8  movs r2, #3
 *   0x0821d7da  mov r6, r3
 *   0x0821d7dc  mov r3, r1
 *   0x0821d7de  ldr r1, [pc, #0x174]
 *   0x0821d7e0  bl #0x8309260
 *   0x0821d7e4  bl #0x82186b0
 *   0x0821d7e8  cmp r4, #1
 *   0x0821d7ea  beq #0x821d7fc
 *   0x0821d7ec  cmp r4, #2
 *   0x0821d7ee  beq #0x821d828
 *   0x0821d7f0  cbnz r4, #0x821d7f6
 *   0x0821d7f2  movs r3, #1
 *   0x0821d7f4  strb r3, [r0, #0xc]
 *   0x0821d7f6  add sp, #0x24
 *   0x0821d7f8  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0821d7fc  bl #0x821d780
 *   0x0821d800  lsls r3, r0, #0x1e
 *   0x0821d802  mov r4, r0
 *   0x0821d804  bpl #0x821d810
 *   0x0821d806  ldr r0, [pc, #0x150]
 *   0x0821d808  bl #0x81fce0c
 *   0x0821d80c  bic r4, r4, #2
 *   0x0821d810  cbz r4, #0x821d820
 *   0x0821d812  ldr r3, [pc, #0x148]
 *   0x0821d814  ldr r0, [pc, #0x148]
 *   0x0821d816  movs r2, #0x32
 *   0x0821d818  movs r1, #0
 *   0x0821d81a  bl #0x81fcd20
 *   0x0821d81e  b #0x821d7f6
 *   0x0821d820  movs r0, #4
 *   0x0821d822  bl #0x81fa67c
 *   0x0821d826  b #0x821d7f6
 *   0x0821d828  movs r3, #0
 *   0x0821d82a  strb r3, [r0, #0xc]
 *   0x0821d82c  cbz r6, #0x821d83c
 *   0x0821d82e  ldr r0, [pc, #0x130]
 *   0x0821d830  bl #0x81fcb20
 *   0x0821d834  cbz r0, #0x821d83c
 *   0x0821d836  ldr r0, [pc, #0x128]
 *   0x0821d838  bl #0x81fce0c
 *   0x0821d83c  cmp r5, #0x20
 *   0x0821d83e  bne #0x821d7f6
 *   0x0821d840  movs r1, #0
 *   0x0821d842  movs r0, #0xf
 *   0x0821d844  bl #0x82186b8
 *   0x0821d848  mov r2, r0
 *   0x0821d84a  cmp r0, #0
 *   0x0821d84c  bne #0x821d7f6
 *   0x0821d84e  ldr r1, [pc, #0x114]
 *   0x0821d850  ldr r0, [pc, #0xfc]
 *   0x0821d852  ldr r5, [pc, #0x114]
 *   0x0821d854  ldr r6, [pc, #0xf8]
 *   0x0821d856  bl #0x8309260
 *   0x0821d85a  movs r1, #3
 *   0x0821d85c  movs r0, #0xc
 *   0x0821d85e  bl #0x82186b8
 *   0x0821d862  mov r4, r0
 *   0x0821d864  cmp r4, #0
 *   0x0821d866  bne #0x821d928
 *   0x0821d868  movs r2, #0x12
 *   0x0821d86a  mov r1, r4
 *   0x0821d86c  add r0, sp, #0xc
 *   0x0821d86e  bl #0x82665c0
 *   0x0821d872  movs r2, #3
 *   0x0821d874  add r1, sp, #0xc
 *   0x0821d876  mvn r0, #0x100
 *   0x0821d87a  bl #0x81ff2dc
 *   0x0821d87e  ldr r7, [pc, #0xec]
 *   0x0821d880  ldr.w sb, [pc, #0xcc]
 *   0x0821d884  mov r6, r0
 *   0x0821d886  add.w r8, r7, #0x71
 *   0x0821d88a  cmp r4, r6
 *   0x0821d88c  beq #0x821d7f6
 *   0x0821d88e  movs r1, #0
 *   0x0821d890  movs r0, #5
 *   0x0821d892  bl #0x82186b8
 *   0x0821d896  mov r5, r0
 *   0x0821d898  cbnz r0, #0x821d8a6
 *   0x0821d89a  ldr r0, [pc, #0xd4]
 *   0x0821d89c  movw r2, #0x20b
 *   0x0821d8a0  mov r1, r7
 *   0x0821d8a2  bl #0x8267e20
 *   0x0821d8a6  add r3, sp, #0xc
 *   0x0821d8a8  mov.w fp, #6
 *   0x0821d8ac  mla fp, fp, r4, r3
 *   0x0821d8b0  mov r1, fp
 *   0x0821d8b2  mov.w r0, #0x50000000
 *   0x0821d8b6  bl #0x8296754
 *   0x0821d8ba  movs r2, #1
 *   0x0821d8bc  mov r3, r0
 *   0x0821d8be  str.w r0, [r5, #0x9c]
 *   0x0821d8c2  mov r1, r8
 *   0x0821d8c4  mov r0, sb
 *   0x0821d8c6  bl #0x8309260
 *   0x0821d8ca  ldr.w r3, [r5, #0x9c]
 *   0x0821d8ce  cbnz r3, #0x821d8de
 *   0x0821d8d0  ldr r1, [pc, #0xa0]
 *   0x0821d8d2  movw r2, #0x20f
 *   0x0821d8d6  add.w r0, r1, #0x4b
 *   0x0821d8da  bl #0x8267e20
 *   0x0821d8de  add.w sl, r5, #4
 *   0x0821d8e2  mov r1, fp
 *   0x0821d8e4  movs r2, #6
 *   0x0821d8e6  mov r0, sl
 *   0x0821d8e8  bl #0x820e4aa
 *   0x0821d8ec  bl #0x8215684
 *   0x0821d8f0  movs r3, #3
 *   0x0821d8f2  str r0, [r5, #0x18]
 *   0x0821d8f4  strb r3, [r0, #8]
 *   0x0821d8f6  ldr r3, [r5, #0x18]
 *   0x0821d8f8  movs r2, #2
 *   0x0821d8fa  strb r2, [r3, #0x12]
 *   0x0821d8fc  mov r0, sl
 *   0x0821d8fe  ldr.w fp, [r5, #0x18]
 *   0x0821d902  bl #0x8218ca0
 *   0x0821d906  strd r0, r1, [fp, #0x18]
 *   0x0821d90a  ldrh r3, [r5, #0xa]
 *   0x0821d90c  ldr r1, [pc, #0x68]
 *   0x0821d90e  orr r3, r3, #4
 *   0x0821d912  strh r3, [r5, #0xa]
 *   0x0821d914  ldr r3, [r5, #0x10]
 *   0x0821d916  orr r3, r3, #0x40
 *   0x0821d91a  str r3, [r5, #0x10]
 *   0x0821d91c  movs r2, #0
 *   0x0821d91e  mov r0, r5
 *   0x0821d920  bl #0x8216f7c
 *   0x0821d924  adds r4, #1
 *   0x0821d926  b #0x821d88a
 *   0x0821d928  mov r3, r4
 *   0x0821d92a  movs r2, #1
 *   0x0821d92c  mov r1, r5
 *   0x0821d92e  mov r0, r6
 *   0x0821d930  bl #0x8309260
 *   0x0821d934  ldr r0, [r4, #0x18]
 *   0x0821d936  bl #0x82157a0
 *   0x0821d93a  movs r3, #0
 *   0x0821d93c  str r3, [r4, #0x18]
 *   0x0821d93e  mov r0, r4
 *   0x0821d940  bl #0x82188ec
 *   0x0821d944  movs r1, #3
 *   0x0821d946  movs r0, #0xd
 *   0x0821d948  bl #0x82186b8
 *   0x0821d94c  mov r4, r0
 *   0x0821d94e  b #0x821d864
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa67c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcb20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fce0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08215684(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082157a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08216f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082188ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218ca0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821d780(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_0821d7c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821d7c8;
L0821d7c8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 952)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r3;
    r0 = 0x08339484u;
    r4 = r2;
    r5 = r1;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r3;
    r3 = r1;
    r1 = 0x06080A29u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_082186b0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d7fc;
L0821d7ec:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d828;
L0821d7f0:
    if (r4 != 0) goto L0821d7f6;
L0821d7f2:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r3;
L0821d7f6:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821d7fc:
    r0 = ext_0821d780(r0, r1, r2, r3);
    r3 = sh_lsl(r0, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r0;
    if (!fN) goto L0821d810;
L0821d806:
    r0 = 0x88010009u;
    r0 = ext_081fce0c(r0, r1, r2, r3);
    r4 = (r4 & ~0x00000002u);
L0821d810:
    if (r4 == 0) goto L0821d820;
L0821d812:
    r3 = 0x0821DFE1u;
    r0 = 0x88010033u;
    r2 = 0x00000032u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fcd20(r0, r1, r2, r3);
    goto L0821d7f6;
L0821d820:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa67c(r0, r1, r2, r3);
    goto L0821d7f6;
L0821d828:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r3;
    if (r6 == 0) goto L0821d83c;
L0821d82e:
    r0 = 0x88010033u;
    r0 = ext_081fcb20(r0, r1, r2, r3);
    if (r0 == 0) goto L0821d83c;
L0821d836:
    r0 = 0x88010033u;
    r0 = ext_081fce0c(r0, r1, r2, r3);
L0821d83c:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821d7f6;
L0821d840:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821d7f6;
L0821d84e:
    r1 = 0x06080A81u;
    r0 = 0x08339484u;
    r5 = 0x06080AEAu;
    r6 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
L0821d864:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821d928;
L0821d868:
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r7 = 0x06080B47u;
    r9 = 0x08339484u;
    r6 = r0;
    r8 = r7 + 0x00000071u;
L0821d88a:
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d7f6;
L0821d88e:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0821d8a6;
L0821d89a:
    r0 = 0x06080B92u;
    r2 = 0x020Bu;
    r1 = r7;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821d8a6:
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r11 = 0x00000006u;
    r11 = r11 * r4 + r3;
    r1 = r11;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 156)) = (uint32_t)r0;
    r1 = r8;
    r0 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 156));
    if (r3 != 0) goto L0821d8de;
L0821d8d0:
    r1 = 0x06080C09u;
    r2 = 0x020Fu;
    r0 = r1 + 0x0000004Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821d8de:
    r10 = r5 + 0x00000004u;
    r1 = r11;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = ext_08215684(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r2;
    r0 = r10;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r0 = ext_08218ca0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r11 + 24)) + 4) = r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r1 = 0x00800002u;
    r3 = (r3 | 0x00000004u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r3 = (r3 | 0x00000040u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08216f7c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0821d88a;
L0821d928:
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_082157a0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_082188ec(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
    goto L0821d864;
    return r0;
}
