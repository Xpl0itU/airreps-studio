/*
 * fn_08361790 — S865 CM4 image, flash 0x08361790, 712 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08361790  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08361794  add.w r8, r0, #0x88
 *   0x08361798  mov sb, r0
 *   0x0836179a  mov r0, r8
 *   0x0836179c  mov sl, r1
 *   0x0836179e  bl #0x835e938
 *   0x083617a2  cmp r0, #1
 *   0x083617a4  bne.w #0x8361a50
 *   0x083617a8  add.w r6, sb, #0x80
 *   0x083617ac  ldr.w r3, [sb, #0xd8]
 *   0x083617b0  str r3, [sp]
 *   0x083617b2  mov r1, sl
 *   0x083617b4  mov r0, r6
 *   0x083617b6  bl #0x835e764
 *   0x083617ba  ldrh.w r3, [sb, #0x58]
 *   0x083617be  ldr.w r1, [sb, #0x5c]
 *   0x083617c2  movw fp, #0x4e2
 *   0x083617c6  mul fp, fp, r3
 *   0x083617ca  ldrb.w r3, [sb, #0x64]
 *   0x083617ce  udiv r7, r0, fp
 *   0x083617d2  uxth r5, r7
 *   0x083617d4  mul r7, fp, r5
 *   0x083617d8  subs r3, #1
 *   0x083617da  mla r3, r1, r3, r7
 *   0x083617de  ldrb.w r1, [sb]
 *   0x083617e2  and r1, r1, #9
 *   0x083617e6  cmp r1, #9
 *   0x083617e8  mov r4, r0
 *   0x083617ea  bne #0x8361818
 *   0x083617ec  ldrb.w r1, [sb, #0x145]
 *   0x083617f0  cmp r1, #0xff
 *   0x083617f2  bne #0x8361818
 *   0x083617f4  ldr r1, [pc, #0x260]
 *   0x083617f6  ldrh.w r2, [sl, #4]
 *   0x083617fa  ldr.w r0, [sl]
 *   0x083617fe  strh r2, [r1, #4]
 *   0x08361800  ldr r2, [pc, #0x258]
 *   0x08361802  str r0, [r1]
 *   0x08361804  cmp r4, r2
 *   0x08361806  bls #0x8361818
 *   0x08361808  ldr r1, [pc, #0x254]
 *   0x0836180a  ldr r0, [pc, #0x258]
 *   0x0836180c  str r3, [sp, #4]
 *   0x0836180e  mov.w r2, #0x112
 *   0x08361812  bl #0x8366848
 *   0x08361816  ldr r3, [sp, #4]
 *   0x08361818  cmp r4, r3
 *   0x0836181a  bhs.w #0x8361a1c
 *   0x0836181e  ldr.w r0, [sb, #0x5c]
 *   0x08361822  subs r3, r0, #1
 *   0x08361824  add r4, r3
 *   0x08361826  subs r4, r4, r7
 *   0x08361828  udiv r4, r4, r0
 *   0x0836182c  adds r4, #1
 *   0x0836182e  uxtb r4, r4
 *   0x08361830  movs r3, #0
 *   0x08361832  strb.w r3, [sb, #0x1ca]
 *   0x08361836  cmp r5, #0
 *   0x08361838  beq.w #0x83619b2
 *   0x0836183c  ldrd r2, r3, [sb, #8]
 *   0x08361840  adds r2, r2, r5
 *   0x08361842  adc r3, r3, #0
 *   0x08361846  strd r2, r3, [sb, #8]
 *   0x0836184a  mov r1, r6
 *   0x0836184c  mov r2, r6
 *   0x0836184e  mov r0, r7
 *   0x08361850  bl #0x835e6c4
 *   0x08361854  ldrb.w r0, [sb, #0x64]
 *   0x08361858  ldr.w r3, [sb, #0x5c]
 *   0x0836185c  subs r0, #1
 *   0x0836185e  add.w r2, sb, #0xa0
 *   0x08361862  muls r0, r3, r0
 *   0x08361864  mov r1, r6
 *   0x08361866  bl #0x835e6c4
 *   0x0836186a  ldr.w r3, [sb, #0x234]
 *   0x0836186e  ldr r3, [r3, #0x44]
 *   0x08361870  cmp sb, r3
 *   0x08361872  ittt eq
 *   0x08361874  ldr r3, [pc, #0x1f0]
 *   0x08361876  ldr.w r2, [sb, #8]
 *   0x0836187a  str r2, [r3, #0x28]
 *   0x0836187c  ldrb.w r3, [sb]
 *   0x08361880  and r3, r3, #0xa
 *   0x08361884  cmp r3, #0xa
 *   0x08361886  bne #0x836192e
 *   0x08361888  ldrb.w r1, [sb, #0x68]
 *   0x0836188c  ldr.w r2, [sb, #0x130]
 *   0x08361890  movs r3, #1
 *   0x08361892  ldrh r2, [r2]
 *   0x08361894  lsls r3, r1
 *   0x08361896  subs r3, #1
 *   0x08361898  ands r3, r2
 *   0x0836189a  movs r0, #0
 *   0x0836189c  uxtb r2, r0
 *   0x0836189e  adds r0, #1
 *   0x083618a0  cmp r3, #0
 *   0x083618a2  bne.w #0x8361a28
 *   0x083618a6  subs r3, r1, r2
 *   0x083618a8  ands r3, r3, #0xff
 *   0x083618ac  beq #0x83618c2
 *   0x083618ae  ldr.w r2, [sb, #0x1c]
 *   0x083618b2  subs r2, r2, r1
 *   0x083618b4  strh.w r2, [sb, #0x158]
 *   0x083618b8  ldrb.w r2, [sb, #0x15c]
 *   0x083618bc  add r3, r2
 *   0x083618be  strb.w r3, [sb, #0x15c]
 *   0x083618c2  ldrb.w r0, [sb, #0xeb]
 *   0x083618c6  cmp r0, #0
 *   0x083618c8  beq.w #0x8361a2e
 *   0x083618cc  ldr.w ip, [sb, #8]
 *   0x083618d0  ldr.w r7, [sb, #0x128]
 *   0x083618d4  sub.w r7, ip, r7
 *   0x083618d8  udiv r3, r7, r0
 *   0x083618dc  mls r7, r0, r3, r7
 *   0x083618e0  uxtb r7, r7
 *   0x083618e2  movs r2, #0xc
 *   0x083618e4  mla r2, r2, r7, sb
 *   0x083618e8  ldr.w r3, [r2, #0xf8]
 *   0x083618ec  ldrh.w lr, [r2, #0x100]
 *   0x083618f0  sub.w r3, ip, r3
 *   0x083618f4  udiv r0, r3, r0
 *   0x083618f8  muls r1, r0, r1
 *   0x083618fa  asr.w r1, lr, r1
 *   0x083618fe  strh.w r1, [r2, #0x100]
 *   0x08361902  ldr.w r3, [sb, #8]
 *   0x08361906  str.w r3, [r2, #0xf8]
 *   0x0836190a  ldr.w r3, [sb, #0xc]
 *   0x0836190e  str.w r3, [r2, #0xfc]
 *   0x08361912  movs r1, #0
 *   0x08361914  strb.w r4, [sb, #0x10]
 *   0x08361918  mov r0, sb
 *   0x0836191a  bl #0x835946a
 *   0x0836191e  mov r4, r0
 *   0x08361920  movs r3, #0xc
 *   0x08361922  mla r7, r3, r7, sb
 *   0x08361926  add.w r7, r7, #0x100
 *   0x0836192a  str.w r7, [sb, #0x130]
 *   0x0836192e  movs r3, #1
 *   0x08361930  strb.w r3, [sb, #0xde]
 *   0x08361934  ldrb.w r3, [sb, #0x68]
 *   0x08361938  subs r3, #0
 *   0x0836193a  it ne
 *   0x0836193c  movs r3, #1
 *   0x0836193e  strb.w r3, [sb, #0x6f]
 *   0x08361942  movs r2, #0x28
 *   0x08361944  add.w r1, sb, #0x178
 *   0x08361948  add.w r0, sb, #0x1a0
 *   0x0836194c  bl #0x8342ba0
 *   0x08361950  movs r2, #0x20
 *   0x08361952  movs r1, #0xff
 *   0x08361954  add.w r0, sb, #0x17c
 *   0x08361958  bl #0x8366578
 *   0x0836195c  ldr.w r3, [sb, #8]
 *   0x08361960  str.w r3, [sb, #0x178]
 *   0x08361964  movs r1, #0
 *   0x08361966  ldr.w r3, [sb, #0xd8]
 *   0x0836196a  strb.w r1, [sb, #0x19c]
 *   0x0836196e  ldrh.w r2, [r3, #0x42]
 *   0x08361972  bfi r2, r1, #6, #5
 *   0x08361976  strh.w r2, [r3, #0x42]
 *   0x0836197a  ldrb.w r2, [sb, #0x65]
 *   0x0836197e  ldrb.w r0, [sb, #0x66]
 *   0x08361982  ldrd r1, r7, [sb, #0x1c]
 *   0x08361986  smulbb r2, r2, r5
 *   0x0836198a  uxth r2, r2
 *   0x0836198c  adds r1, r1, r2
 *   0x0836198e  mov.w r3, #0
 *   0x08361992  adc.w r7, r3, r7
 *   0x08361996  ldrd r3, r2, [sb, #0x24]
 *   0x0836199a  smulbb r0, r0, r5
 *   0x0836199e  uxth r0, r0
 *   0x083619a0  adds r3, r3, r0
 *   0x083619a2  strd r1, r7, [sb, #0x1c]
 *   0x083619a6  mov.w r1, #0
 *   0x083619aa  adc.w r2, r1, r2
 *   0x083619ae  strd r3, r2, [sb, #0x24]
 *   0x083619b2  ldr.w r3, [sb, #0x5c]
 *   0x083619b6  subs r0, r4, #1
 *   0x083619b8  mov r1, r6
 *   0x083619ba  muls r0, r3, r0
 *   0x083619bc  mov r2, r8
 *   0x083619be  bl #0x835e6c4
 *   0x083619c2  ldrb.w r3, [sb]
 *   0x083619c6  lsls r1, r3, #0x1c
 *   0x083619c8  bpl #0x8361a36
 *   0x083619ca  mov r0, sb
 *   0x083619cc  bl #0x8361334
 *   0x083619d0  ldr r2, [sp]
 *   0x083619d2  ldr.w r3, [sb, #8]
 *   0x083619d6  strh r3, [r2, #0xa]
 *   0x083619d8  ldr.w r3, [sb, #0xd8]
 *   0x083619dc  strb.w r4, [sb, #0x10]
 *   0x083619e0  ldrb.w r2, [r3, #0x43]
 *   0x083619e4  bfi r2, r4, #3, #5
 *   0x083619e8  strb.w r2, [r3, #0x43]
 *   0x083619ec  ldrb.w r3, [sb]
 *   0x083619f0  lsls r2, r3, #0x1e
 *   0x083619f2  bpl #0x83619fc
 *   0x083619f4  cbz r5, #0x8361a18
 *   0x083619f6  mov r0, sb
 *   0x083619f8  bl #0x8361248
 *   0x083619fc  cbz r5, #0x8361a18
 *   0x083619fe  ldrb.w r3, [sb, #0x245]
 *   0x08361a02  cbnz r3, #0x8361a18
 *   0x08361a04  ldrb.w r3, [sb, #1]
 *   0x08361a08  lsls r3, r3, #0x1e
 *   0x08361a0a  bmi #0x8361a18
 *   0x08361a0c  ldrb.w r3, [sb, #0x208]
 *   0x08361a10  cbz r3, #0x8361a18
 *   0x08361a12  mov r0, sb
 *   0x08361a14  bl #0x83664b8
 *   0x08361a18  movs r0, #1
 *   0x08361a1a  b #0x8361a52
 *   0x08361a1c  adds r5, #1
 *   0x08361a1e  uxth r5, r5
 *   0x08361a20  mul r7, fp, r5
 *   0x08361a24  movs r4, #1
 *   0x08361a26  b #0x8361830
 *   0x08361a28  subs r2, r3, #1
 *   0x08361a2a  ands r3, r2
 *   0x08361a2c  b #0x836189c
 *   0x08361a2e  strh.w r0, [sb, #0x100]
 *   0x08361a32  mov r7, r0
 *   0x08361a34  b #0x8361920
 *   0x08361a36  ldr.w r2, [sb, #0x88]
 *   0x08361a3a  ldrh.w r3, [sb, #0x8c]
 *   0x08361a3e  str.w r2, [sb, #0x90]
 *   0x08361a42  strh.w r3, [sb, #0x94]
 *   0x08361a46  str.w r2, [sb, #0x98]
 *   0x08361a4a  strh.w r3, [sb, #0x9c]
 *   0x08361a4e  b #0x83619d0
 *   0x08361a50  movs r0, #0
 *   0x08361a52  add sp, #0xc
 *   0x08361a54  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835946a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e938(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361248(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361334(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083664b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08361790(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08361790;
L08361790:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = r0 + 0x00000088u;
    r9 = r0;
    r0 = r8;
    r10 = r1;
    r0 = ext_0835e938(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08361a50;
L083617a8:
    r6 = r9 + 0x00000080u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 216));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = r10;
    r0 = r6;
    r0 = ext_0835e764(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 88));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 92));
    r11 = 0x04E2u;
    r11 = r11 * r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 100));
    r7 = r11 ? (r0 / r11) : 0;
    r5 = r7 & 0xFFFFu;
    r7 = r11 * r5;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 * r3 + r7;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    r1 = (r1 & 0x00000009u);
    { int64_t _d = (int64_t)(r1) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000009u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L08361818;
L083617ec:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 325));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08361818;
L083617f4:
    r1 = 0x14246028u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint16_t)r2;
    r2 = 0x000F423Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08361818;
L08361808:
    r1 = 0x08331573u;
    r0 = 0x0832E881u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = 0x00000112u;
    r0 = ext_08366848(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
L08361818:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08361a1c;
L0836181e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 92));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r4 = r4 + r3;
    { int64_t _d = (int64_t)(r4) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r7)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r0 ? (r4 / r0) : 0;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
L08361830:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 458)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083619b2;
L0836183c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 8)) + 4);
    { uint64_t _s = (uint64_t)(r2) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000000u) + fC;
      _res = (uint32_t)_s; }
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 8)) + 4) = r3;
    r1 = r6;
    r2 = r6;
    r0 = r7;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 100));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 92));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = r9 + 0x000000A0u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 564));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x14245AF8u;
    }
    if (fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40)) = (uint32_t)r2;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    r3 = (r3 & 0x0000000Au);
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0836192e;
L08361888:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 104));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 304));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = sh_lsl(r3, r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0836189c:
    r2 = r0 & 0xFFu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08361a28;
L083618a6:
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083618c2;
L083618ae:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 344)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 348));
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 348)) = (uint8_t)r3;
L083618c2:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 235));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08361a2e;
L083618cc:
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 296));
    r7 = r12 - r7;
    r3 = r0 ? (r7 / r0) : 0;
    r7 = r7 - r0 * r3;
    r7 = r7 & 0xFFu;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r7 + r9;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 248));
    lr_ = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 256));
    r3 = r12 - r3;
    r0 = r0 ? (r3 / r0) : 0;
    r1 = r0 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)((int32_t)lr_ >> (r1 & 0xFFu));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 256)) = (uint16_t)r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 248)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 252)) = (uint32_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 16)) = (uint8_t)r4;
    r0 = r9;
    r0 = ext_0835946a(r0, r1, r2, r3);
    r4 = r0;
L08361920:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r3 * r7 + r9;
    r7 = r7 + 0x00000100u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 304)) = (uint32_t)r7;
L0836192e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 222)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 104));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 111)) = (uint8_t)r3;
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9 + 0x00000178u;
    r0 = r9 + 0x000001A0u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9 + 0x0000017Cu;
    r0 = ext_08366578(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 376)) = (uint32_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 216));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 412)) = (uint8_t)r1;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 66));
    r2 = (r2 & ~0x000007C0u) | ((r1 << 6) & 0x000007C0u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 66)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 101));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 102));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28));
    r7 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 28)) + 4);
    r2 = (uint32_t)((int32_t)(int16_t)(r2 & 0xFFFFu) * (int32_t)(int16_t)(r5 & 0xFFFFu));
    r2 = r2 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r1) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = 0x00000000u;
    { uint64_t _s = (uint64_t)(r3) + (r7) + fC;
      _res = (uint32_t)_s; }
    r7 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 36));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 36)) + 4);
    r0 = (uint32_t)((int32_t)(int16_t)(r0 & 0xFFFFu) * (int32_t)(int16_t)(r5 & 0xFFFFu));
    r0 = r0 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r3) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28)) = r1;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 28)) + 4) = r7;
    r1 = 0x00000000u;
    { uint64_t _s = (uint64_t)(r1) + (r2) + fC;
      _res = (uint32_t)_s; }
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 36)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 36)) + 4) = r2;
L083619b2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 92));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r6;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r8;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    r1 = sh_lsl(r3, 0x0000001Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08361a36;
L083619ca:
    r0 = r9;
    r0 = ext_08361334(r0, r1, r2, r3);
L083619d0:
    r2 = *(volatile uint32_t *)((_frame + 976));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 216));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 16)) = (uint8_t)r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 67));
    r2 = (r2 & ~0x000000F8u) | ((r4 << 3) & 0x000000F8u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 67)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L083619fc;
L083619f4:
    if (r5 == 0) goto L08361a18;
L083619f6:
    r0 = r9;
    r0 = ext_08361248(r0, r1, r2, r3);
L083619fc:
    if (r5 == 0) goto L08361a18;
L083619fe:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 581));
    if (r3 != 0) goto L08361a18;
L08361a04:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08361a18;
L08361a0c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 520));
    if (r3 == 0) goto L08361a18;
L08361a12:
    r0 = r9;
    r0 = ext_083664b8(r0, r1, r2, r3);
L08361a18:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08361a52;
L08361a1c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFFFu;
    r7 = r11 * r5;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08361830;
L08361a28:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0836189c;
L08361a2e:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 256)) = (uint16_t)r0;
    r7 = r0;
    goto L08361920;
L08361a36:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 136));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 140));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 144)) = (uint32_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 148)) = (uint16_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 152)) = (uint32_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 156)) = (uint16_t)r3;
    goto L083619d0;
L08361a50:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08361a52:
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
