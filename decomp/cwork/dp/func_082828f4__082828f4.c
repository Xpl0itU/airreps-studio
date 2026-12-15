/*
 * func_082828f4 — S865 CM4 image, flash 0x082828F4, 128 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082828f4  push.w {r4, r5, r6, r7, r8, lr}
 *   0x082828f8  sub sp, #0x18
 *   0x082828fa  cmp r0, #0x22
 *   0x082828fc  mov r5, r1
 *   0x082828fe  mov r6, r2
 *   0x08282900  strb.w r0, [sp, #0x17]
 *   0x08282904  bls #0x8282916
 *   0x08282906  ldr r2, [pc, #0x6c]
 *   0x08282908  movw r3, #0x305
 *   0x0828290c  add.w r1, r2, #0x45
 *   0x08282910  movs r0, #0
 *   0x08282912  bl #0x81fc7fc
 *   0x08282916  ldr r7, [pc, #0x60]
 *   0x08282918  ldrb.w r2, [sp, #0x17]
 *   0x0828291c  ldr r3, [pc, #0x5c]
 *   0x0828291e  ldr r0, [r7]
 *   0x08282920  ldrh.w r8, [r3, r2, lsl #1]
 *   0x08282924  ldr r1, [pc, #0x58]
 *   0x08282926  add.w r2, sp, #0x17
 *   0x0828292a  adds r0, #0x1c
 *   0x0828292c  bl #0x8281ef2
 *   0x08282930  mov r4, r0
 *   0x08282932  cbz r0, #0x828295e
 *   0x08282934  movs r1, #0
 *   0x08282936  bl #0x8281eba
 *   0x0828293a  mov r4, r0
 *   0x0828293c  cbz r0, #0x8282956
 *   0x0828293e  mov r2, r8
 *   0x08282940  movs r1, #0
 *   0x08282942  bl #0x828380c
 *   0x08282946  ldrb.w r2, [sp, #0x17]
 *   0x0828294a  ldr r3, [r7]
 *   0x0828294c  add.w r3, r3, r2, lsl #2
 *   0x08282950  ldr r2, [r3, #0x58]
 *   0x08282952  adds r2, #1
 *   0x08282954  str r2, [r3, #0x58]
 *   0x08282956  mov r0, r4
 *   0x08282958  add sp, #0x18
 *   0x0828295a  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0828295e  str r0, [sp]
 *   0x08282960  strd r5, r6, [sp, #4]
 *   0x08282964  ldrb.w r3, [sp, #0x17]
 *   0x08282968  ldr r1, [pc, #0x18]
 *   0x0828296a  ldr r0, [pc, #0x1c]
 *   0x0828296c  movs r2, #4
 *   0x0828296e  bl #0x81fc2b8
 *   0x08282972  b #0x8282956
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_082828f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082828f4;
L082828f4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r0) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000022u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1;
    r6 = r2;
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r0;
    if ((!fC || fZ)) goto L08282916;
L08282906:
    r2 = 0x060DF5AFu;
    r3 = 0x0305u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282916:
    r7 = 0x142416FCu;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = 0x0832D090u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 1)));
    r1 = 0x08281F51u;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000017u;
    { uint64_t _s = (uint64_t)(r0) + (0x0000001Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000001Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828295e;
L08282934:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281eba(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08282956;
L0828293e:
    r2 = r8;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = r3 + sh_lsl(r2, 2u);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r2;
L08282956:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828295e:
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 980)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r6;
    r3 = *(volatile uint8_t *)((_frame + 999));
    r1 = 0x0602983Fu;
    r0 = 0x0830F7ACu;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2b8(r0, r1, r2, r3);
    goto L08282956;
    return r0;
}
