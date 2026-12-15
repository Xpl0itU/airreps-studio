/*
 * func_08273894 — S865 CM4 image, flash 0x08273894, 384 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08273894  push {r4, r5, r6, r7, lr}
 *   0x08273896  sub sp, #0x1c
 *   0x08273898  mov r7, r0
 *   0x0827389a  lsls r0, r2, #0x1b
 *   0x0827389c  mov r5, r1
 *   0x0827389e  str r2, [sp, #0xc]
 *   0x082738a0  mov r6, r3
 *   0x082738a2  bpl #0x82738ea
 *   0x082738a4  bic r2, r2, #0x10
 *   0x082738a8  str r2, [sp, #0xc]
 *   0x082738aa  movs r4, #0
 *   0x082738ac  ldr r3, [sp, #0xc]
 *   0x082738ae  str r3, [sp]
 *   0x082738b0  ldr r1, [pc, #0x160]
 *   0x082738b2  ldr r0, [pc, #0x164]
 *   0x082738b4  str r4, [sp, #4]
 *   0x082738b6  mov r3, r5
 *   0x082738b8  movs r2, #3
 *   0x082738ba  bl #0x81fc2e4
 *   0x082738be  cbz r7, #0x82738fa
 *   0x082738c0  bl #0x8283290
 *   0x082738c4  ldr r2, [pc, #0x154]
 *   0x082738c6  movs r3, #0xaf
 *   0x082738c8  add.w r1, r2, #0x4d
 *   0x082738cc  movs r0, #0
 *   0x082738ce  bl #0x81fc7fc
 *   0x082738d2  movs r3, #1
 *   0x082738d4  ldr r1, [pc, #0x148]
 *   0x082738d6  ldr r0, [pc, #0x14c]
 *   0x082738d8  strb.w r3, [sp, #0x10]
 *   0x082738dc  add r2, sp, #0x10
 *   0x082738de  bl #0x8272104
 *   0x082738e2  mov r4, r0
 *   0x082738e4  mov r0, r4
 *   0x082738e6  add sp, #0x1c
 *   0x082738e8  pop {r4, r5, r6, r7, pc}
 *   0x082738ea  cbz r3, #0x82738f6
 *   0x082738ec  mov r0, r3
 *   0x082738ee  bl #0x8281a7a
 *   0x082738f2  mov r4, r0
 *   0x082738f4  b #0x82738ac
 *   0x082738f6  mov r4, r3
 *   0x082738f8  b #0x82738ac
 *   0x082738fa  cbnz r4, #0x827395c
 *   0x082738fc  ldr r3, [pc, #0x128]
 *   0x082738fe  add r3, r5
 *   0x08273900  cmp r3, #4
 *   0x08273902  bhi #0x82739f2
 *   0x08273904  tbb [pc, r3]
 *   0x0827390e  ldr r3, [sp, #0xc]
 *   0x08273910  lsls r1, r3, #0x1a
 *   0x08273912  bpl #0x827399a
 *   0x08273914  bic r3, r3, #0x20
 *   0x08273918  str r3, [sp, #0xc]
 *   0x0827391a  movw r3, #0x2008
 *   0x0827391e  strh.w r3, [sp, #0x10]
 *   0x08273922  movs r3, #0x20
 *   0x08273924  strb.w r3, [sp, #0x12]
 *   0x08273928  ldr r3, [pc, #0x100]
 *   0x0827392a  ldr.w r3, [r3, #0x124]
 *   0x0827392e  str.w r3, [sp, #0x13]
 *   0x08273932  ldr r2, [pc, #0xfc]
 *   0x08273934  ldr r1, [sp, #0xc]
 *   0x08273936  add r0, sp, #0x10
 *   0x08273938  bl #0x826bfb0
 *   0x0827393c  mov r4, r0
 *   0x0827393e  cmp r0, #0
 *   0x08273940  beq #0x82738e4
 *   0x08273942  movw r3, #0x200a
 *   0x08273946  cmp r5, r3
 *   0x08273948  bne #0x827395c
 *   0x0827394a  ldr r1, [sp, #0xc]
 *   0x0827394c  cmp r1, #1
 *   0x0827394e  bne #0x827395c
 *   0x08273950  ldr r3, [pc, #0xd8]
 *   0x08273952  movs r0, #0
 *   0x08273954  strb.w r0, [r3, #0x15e]
 *   0x08273958  bl #0x827117c
 *   0x0827395c  ldr r3, [sp, #0xc]
 *   0x0827395e  ldr r6, [pc, #0xcc]
 *   0x08273960  orrs.w r2, r4, r3
 *   0x08273964  beq #0x8273974
 *   0x08273966  cmp r3, #1
 *   0x08273968  bne #0x8273980
 *   0x0827396a  cbz r4, #0x8273980
 *   0x0827396c  movw r3, #0x200a
 *   0x08273970  cmp r5, r3
 *   0x08273972  bne #0x8273980
 *   0x08273974  movs r0, #0
 *   0x08273976  movs r1, #1
 *   0x08273978  strb.w r0, [r6, #0x15e]
 *   0x0827397c  bl #0x827117c
 *   0x08273980  ldr r2, [pc, #0xb0]
 *   0x08273982  ldr.w r1, [r6, #0x124]
 *   0x08273986  movs r0, #0
 *   0x08273988  movs r3, #0xfc
 *   0x0827398a  bl #0x82824b0
 *   0x0827398e  movs r2, #0
 *   0x08273990  ldr r0, [pc, #0xa4]
 *   0x08273992  str.w r2, [r6, #0x124]
 *   0x08273996  mov r1, r4
 *   0x08273998  b #0x82738de
 *   0x0827399a  ldr r5, [pc, #0xa0]
 *   0x0827399c  ldr r3, [sp, #0xc]
 *   0x0827399e  lsls r2, r3, #0x19
 *   0x082739a0  bpl #0x82739c0
 *   0x082739a2  bic r3, r3, #0x40
 *   0x082739a6  str r3, [sp, #0xc]
 *   0x082739a8  movw r3, #0x2009
 *   0x082739ac  strh.w r3, [sp, #0x10]
 *   0x082739b0  movs r3, #0x20
 *   0x082739b2  strb.w r3, [sp, #0x12]
 *   0x082739b6  ldr r3, [pc, #0x74]
 *   0x082739b8  ldr.w r3, [r3, #0x124]
 *   0x082739bc  adds r3, #0x20
 *   0x082739be  b #0x827392e
 *   0x082739c0  ldr r5, [pc, #0x7c]
 *   0x082739c2  ldr r0, [sp, #0xc]
 *   0x082739c4  lsls r3, r0, #0x18
 *   0x082739c6  bpl #0x827395c
 *   0x082739c8  movw r3, #0x200a
 *   0x082739cc  bic r0, r0, #0x80
 *   0x082739d0  strh.w r3, [sp, #0x10]
 *   0x082739d4  movs r3, #1
 *   0x082739d6  strb.w r3, [sp, #0x12]
 *   0x082739da  cmp r0, #1
 *   0x082739dc  add r3, sp, #0xc
 *   0x082739de  str r0, [sp, #0xc]
 *   0x082739e0  str.w r3, [sp, #0x13]
 *   0x082739e4  bne #0x8273932
 *   0x082739e6  ldr r3, [pc, #0x44]
 *   0x082739e8  strb.w r0, [r3, #0x15e]
 *   0x082739ec  bl #0x8271234
 *   0x082739f0  b #0x8273932
 *   0x082739f2  cbz r6, #0x8273a10
 *   0x082739f4  movw r3, #0x2006
 *   0x082739f8  strh.w r3, [sp, #0x10]
 *   0x082739fc  movs r3, #0xf
 *   0x082739fe  strb.w r3, [sp, #0x12]
 *   0x08273a02  ldr r3, [pc, #0x28]
 *   0x08273a04  ldrb r2, [r6, #5]
 *   0x08273a06  str.w r6, [sp, #0x13]
 *   0x08273a0a  strb.w r2, [r3, #0x27]
 *   0x08273a0e  b #0x8273932
 *   0x08273a10  ldr r4, [pc, #0xc]
 *   0x08273a12  b #0x82738e4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08273894(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08273894;
L08273894:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r0 = sh_lsl(r2, 0x0000001Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r1;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r6 = r3;
    if (!fN) goto L082738ea;
L082738a4:
    r2 = (r2 & ~0x00000010u);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082738ac:
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x06048F00u;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r4;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r7 == 0) goto L082738fa;
L082738c0:
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D6EC1u;
    r3 = 0x000000AFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Du;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
L082738de:
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
L082738e4:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082738ea:
    if (r3 == 0) goto L082738f6;
L082738ec:
    r0 = r3;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r4 = r0;
    goto L082738ac;
L082738f6:
    r4 = r3;
    goto L082738ac;
L082738fa:
    if (r4 != 0) goto L0827395c;
L082738fc:
    r3 = 0xF3FFDFFAu;
    r3 = r3 + r5;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082739f2;
L08273904:
    switch (r3) {
    case 0: goto L0827390e;
    case 1: goto L082739f2;
    case 2: goto L0827399c;
    case 3: goto L082739c2;
    case 4: goto L0827395c;
    default: return r0; }
L0827390e:
    r3 = *(volatile uint32_t *)((_frame + 988));
    r1 = sh_lsl(r3, 0x0000001Au);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827399a;
L08273914:
    r3 = (r3 & ~0x00000020u);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = 0x2008u;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 292));
L0827392e:
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r3;
L08273932:
    r2 = 0x08273895u;
    r1 = *(volatile uint32_t *)((_frame + 988));
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082738e4;
L08273942:
    r3 = 0x200Au;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827395c;
L0827394a:
    r1 = *(volatile uint32_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827395c;
L08273950:
    r3 = 0x14241518u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 350)) = (uint8_t)r0;
    r0 = ext_0827117c(r0, r1, r2, r3);
L0827395c:
    r3 = *(volatile uint32_t *)((_frame + 988));
    r6 = 0x14241518u;
    r2 = (r4 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273974;
L08273966:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273980;
L0827396a:
    if (r4 == 0) goto L08273980;
L0827396c:
    r3 = 0x200Au;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273980;
L08273974:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 350)) = (uint8_t)r0;
    r0 = ext_0827117c(r0, r1, r2, r3);
L08273980:
    r2 = 0x0832C477u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 292));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x000000FCu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x10000006u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 292)) = (uint32_t)r2;
    r1 = r4;
    goto L082738de;
L0827399a:
    r5 = 0x0C002008u;
L0827399c:
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = sh_lsl(r3, 0x00000019u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082739c0;
L082739a2:
    r3 = (r3 & ~0x00000040u);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = 0x2009u;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 292));
    { uint64_t _s = (uint64_t)(r3) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0827392e;
L082739c0:
    r5 = 0x0C002009u;
L082739c2:
    r0 = *(volatile uint32_t *)((_frame + 988));
    r3 = sh_lsl(r0, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827395c;
L082739c8:
    r3 = 0x200Au;
    r0 = (r0 & ~0x00000080u);
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r3;
    if (!fZ) goto L08273932;
L082739e6:
    r3 = 0x14241518u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 350)) = (uint8_t)r0;
    r0 = ext_08271234(r0, r1, r2, r3);
    goto L08273932;
L082739f2:
    if (r6 == 0) goto L08273a10;
L082739f4:
    r3 = 0x2006u;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r3 = 0x14241518u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 39)) = (uint8_t)r2;
    goto L08273932;
L08273a10:
    r4 = 0x03FFFFF1u;
    goto L082738e4;
    return r0;
}
