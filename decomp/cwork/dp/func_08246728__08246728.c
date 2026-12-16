/*
 * func_08246728 — S865 CM4 image, flash 0x08246728, 614 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08246728  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0824672c  ldr r3, [pc, #0x260]
 *   0x0824672e  ldr r3, [r3]
 *   0x08246730  sub sp, #0x2c
 *   0x08246732  mov r8, r0
 *   0x08246734  cmp r3, #0
 *   0x08246736  beq.w #0x8246988
 *   0x0824673a  ldrb r3, [r0, #0x15]
 *   0x0824673c  subs r3, #7
 *   0x0824673e  cmp r3, #1
 *   0x08246740  bls.w #0x8246988
 *   0x08246744  ldr r4, [r0, #0x18]
 *   0x08246746  ldrb.w r3, [r4, #0x3b6]
 *   0x0824674a  cmp r3, #0
 *   0x0824674c  beq.w #0x8246988
 *   0x08246750  ldr r6, [pc, #0x240]
 *   0x08246752  ldr r7, [pc, #0x244]
 *   0x08246754  mov r0, r6
 *   0x08246756  ldrb r3, [r7, #3]
 *   0x08246758  str r3, [sp, #8]
 *   0x0824675a  bl #0x8245498
 *   0x0824675e  ldrb r3, [r6, #9]
 *   0x08246760  lsls r3, r3, #0x1b
 *   0x08246762  bmi #0x8246780
 *   0x08246764  mov r0, r4
 *   0x08246766  bl #0x82452a4
 *   0x0824676a  mov r0, r4
 *   0x0824676c  bl #0x824574c
 *   0x08246770  ldr r3, [pc, #0x228]
 *   0x08246772  ldrb.w r3, [r3, #0x38]
 *   0x08246776  cbnz r3, #0x8246788
 *   0x08246778  strb.w r3, [r4, #0xa8]
 *   0x0824677c  strb.w r3, [r4, #0x234]
 *   0x08246780  ldr r0, [sp, #8]
 *   0x08246782  add sp, #0x2c
 *   0x08246784  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08246788  cmp r3, #1
 *   0x0824678a  bne #0x8246780
 *   0x0824678c  ldr r1, [pc, #0x210]
 *   0x0824678e  ldrb r2, [r1]
 *   0x08246790  adds r0, r2, #1
 *   0x08246792  cmp r2, #1
 *   0x08246794  strb r0, [r1]
 *   0x08246796  bls #0x8246780
 *   0x08246798  ldrb r2, [r6, #0x1b]
 *   0x0824679a  cmp r2, #0
 *   0x0824679c  beq #0x8246780
 *   0x0824679e  ldrb r2, [r4, #0xd]
 *   0x082467a0  cmp r2, #1
 *   0x082467a2  it ne
 *   0x082467a4  mov r2, r3
 *   0x082467a6  ldrb.w r3, [r4, #0x3b8]
 *   0x082467aa  it eq
 *   0x082467ac  ldrb r2, [r4, #0x11]
 *   0x082467ae  str r3, [sp, #0xc]
 *   0x082467b0  cmp r3, #1
 *   0x082467b2  it eq
 *   0x082467b4  ldrb.w r2, [r4, #0x3c0]
 *   0x082467b8  cmp r2, #0x1f
 *   0x082467ba  bhi #0x8246780
 *   0x082467bc  ldrh r3, [r6, #0x10]
 *   0x082467be  str r3, [sp, #0x14]
 *   0x082467c0  ldr r3, [pc, #0x1e0]
 *   0x082467c2  ldrb r6, [r7, #2]
 *   0x082467c4  ldrh r3, [r3]
 *   0x082467c6  str r3, [sp, #0x20]
 *   0x082467c8  ldr r3, [pc, #0x1dc]
 *   0x082467ca  ldrb r7, [r7]
 *   0x082467cc  ldrh r3, [r3]
 *   0x082467ce  str r3, [sp, #0x24]
 *   0x082467d0  movs r3, #2
 *   0x082467d2  smlabb r2, r3, r2, r4
 *   0x082467d6  str r2, [sp, #0x1c]
 *   0x082467d8  ldr r2, [pc, #0x1bc]
 *   0x082467da  str r3, [sp, #0x18]
 *   0x082467dc  mov sb, r4
 *   0x082467de  mov.w lr, #0
 *   0x082467e2  ldr r3, [sp, #0x1c]
 *   0x082467e4  cmp r3, sb
 *   0x082467e6  bne #0x82467f4
 *   0x082467e8  cmp.w lr, #0
 *   0x082467ec  beq #0x8246780
 *   0x082467ee  ldr r3, [pc, #0x1a8]
 *   0x082467f0  strb r7, [r3]
 *   0x082467f2  b #0x8246780
 *   0x082467f4  ldr r3, [sp, #0xc]
 *   0x082467f6  ldrb.w ip, [r4, #0xa]
 *   0x082467fa  cmp r3, #1
 *   0x082467fc  it ne
 *   0x082467fe  ldrh.w r1, [r4, #0x3be]
 *   0x08246802  ldrb r3, [r4, #0xd]
 *   0x08246804  itee eq
 *   0x08246806  ldrh.w r1, [sb, #0x3c2]
 *   0x0824680a  lsls r1, r1, #8
 *   0x0824680c  uxth r1, r1
 *   0x0824680e  cmp r3, #1
 *   0x08246810  itete eq
 *   0x08246812  ldrh.w r3, [sb, #0x1e]
 *   0x08246816  ldrh r3, [r4, #0x12]
 *   0x08246818  ldrh.w r0, [sb, #0x5e]
 *   0x0824681c  ldrh r0, [r4, #0x14]
 *   0x0824681e  ite eq
 *   0x08246820  mov r5, r3
 *   0x08246822  mov r5, r3
 *   0x08246824  ldrh.w r3, [r4, #0x3bc]
 *   0x08246828  str r3, [sp, #0x10]
 *   0x0824682a  cmp.w ip, #1
 *   0x0824682e  beq #0x824683a
 *   0x08246830  ldrb.w ip, [r4, #0xb]
 *   0x08246834  cmp.w ip, #1
 *   0x08246838  bne #0x82468f0
 *   0x0824683a  cmp r1, #0
 *   0x0824683c  beq #0x82468ce
 *   0x0824683e  ldrh.w sl, [r2, #0xc]
 *   0x08246842  cmp r1, sl
 *   0x08246844  bhs #0x82468c8
 *   0x08246846  sub.w ip, sl, r1
 *   0x0824684a  movw r3, #0x2fff
 *   0x0824684e  cmp ip, r3
 *   0x08246850  ite le
 *   0x08246852  mov.w ip, #0
 *   0x08246856  mov.w ip, #1
 *   0x0824685a  ldrh.w fp, [r2, #0xe]
 *   0x0824685e  cmp sl, fp
 *   0x08246860  bhs #0x8246874
 *   0x08246862  cmp r1, sl
 *   0x08246864  bhs #0x8246874
 *   0x08246866  sub.w fp, fp, r1
 *   0x0824686a  cmp.w fp, #0x4800
 *   0x0824686e  it ge
 *   0x08246870  mov.w ip, #2
 *   0x08246874  strh.w sl, [r2, #0xe]
 *   0x08246878  strh r1, [r2, #0xc]
 *   0x0824687a  cmp r5, #0x63
 *   0x0824687c  bls #0x82468b8
 *   0x0824687e  cbz r0, #0x82468b8
 *   0x08246880  ldrb.w sl, [r4, #1]
 *   0x08246884  cmp.w sl, #0x10
 *   0x08246888  bne #0x82468d2
 *   0x0824688a  ldr r3, [sp, #0x14]
 *   0x0824688c  subs r3, r5, r3
 *   0x0824688e  uxth r3, r3
 *   0x08246890  cmp r0, r3
 *   0x08246892  ite hi
 *   0x08246894  sub.w sl, r0, r3
 *   0x08246898  sub.w sl, r3, r0
 *   0x0824689c  cmp r0, r3
 *   0x0824689e  ite hi
 *   0x082468a0  subs r3, r0, r3
 *   0x082468a2  subs r3, r3, r0
 *   0x082468a4  ldr r0, [sp, #0x20]
 *   0x082468a6  uxth.w sl, sl
 *   0x082468aa  cmp r0, r3
 *   0x082468ac  strh.w sl, [r4, #0x16]
 *   0x082468b0  bgt #0x82468de
 *   0x082468b2  ldr r3, [sp, #0x18]
 *   0x082468b4  str r3, [r2, #8]
 *   0x082468b6  strb r3, [r2, #4]
 *   0x082468b8  ldr r3, [r2, #8]
 *   0x082468ba  cmp r6, #1
 *   0x082468bc  beq #0x82468f4
 *   0x082468be  cmp r6, #2
 *   0x082468c0  beq #0x824693c
 *   0x082468c2  add.w sb, sb, #2
 *   0x082468c6  b #0x82467e2
 *   0x082468c8  mov.w ip, #0
 *   0x082468cc  b #0x824685a
 *   0x082468ce  mov ip, r1
 *   0x082468d0  b #0x824687a
 *   0x082468d2  cmp.w sl, #0x30
 *   0x082468d6  ldr r3, [sp, #0x14]
 *   0x082468d8  it ne
 *   0x082468da  movs r3, #0
 *   0x082468dc  b #0x8246890
 *   0x082468de  ldr r0, [sp, #0x24]
 *   0x082468e0  cmp r3, r0
 *   0x082468e2  bgt #0x82468b8
 *   0x082468e4  cmp.w ip, #0
 *   0x082468e8  beq #0x82468b8
 *   0x082468ea  movs r3, #1
 *   0x082468ec  str r3, [r2, #8]
 *   0x082468ee  b #0x82468b8
 *   0x082468f0  movs r3, #0
 *   0x082468f2  b #0x82468ba
 *   0x082468f4  cmp.w r1, #0xb400
 *   0x082468f8  blo #0x824697e
 *   0x082468fa  ldr r1, [sp, #0x10]
 *   0x082468fc  cmp r1, #0xff
 *   0x082468fe  bhi #0x824697e
 *   0x08246900  bics r3, r3, #2
 *   0x08246904  bne #0x824697e
 *   0x08246906  ldrh r3, [r2, #4]
 *   0x08246908  movw r1, #0x202
 *   0x0824690c  cmp r3, r1
 *   0x0824690e  bne #0x824697e
 *   0x08246910  subs r7, #1
 *   0x08246912  ands r7, r7, #0xff
 *   0x08246916  bne #0x8246984
 *   0x08246918  ldr r3, [pc, #0x90]
 *   0x0824691a  str r3, [r2]
 *   0x0824691c  movs r5, #2
 *   0x0824691e  ldr r1, [pc, #0x74]
 *   0x08246920  strb.w r5, [r8, #0x16]
 *   0x08246924  ldrb r3, [r1, #8]
 *   0x08246926  str r3, [sp, #4]
 *   0x08246928  ldrb r3, [r1, #7]
 *   0x0824692a  str r3, [sp]
 *   0x0824692c  ldrb r3, [r1, #6]
 *   0x0824692e  ldrh r2, [r1, #4]
 *   0x08246930  ldr r1, [r1]
 *   0x08246932  mov r0, r8
 *   0x08246934  bl #0x8245c34
 *   0x08246938  str r5, [sp, #8]
 *   0x0824693a  b #0x8246780
 *   0x0824693c  cmp.w r1, #0xb400
 *   0x08246940  ldrb r0, [r2, #4]
 *   0x08246942  blo #0x824695a
 *   0x08246944  ldr r1, [sp, #0x10]
 *   0x08246946  cmp r1, #0xff
 *   0x08246948  bhi #0x824695a
 *   0x0824694a  cmp r3, #1
 *   0x0824694c  beq #0x824695a
 *   0x0824694e  cmp r0, #1
 *   0x08246950  bne #0x8246976
 *   0x08246952  mov.w r3, #1
 *   0x08246956  strb r3, [r2, #1]
 *   0x08246958  b #0x8246962
 *   0x0824695a  cmp r0, #1
 *   0x0824695c  beq #0x8246952
 *   0x0824695e  cmp r3, #1
 *   0x08246960  beq #0x8246952
 *   0x08246962  ldrb r3, [r2, #1]
 *   0x08246964  subs r3, #1
 *   0x08246966  uxtb r3, r3
 *   0x08246968  strb r3, [r2, #1]
 *   0x0824696a  cmp r3, #0
 *   0x0824696c  bne #0x82468c2
 *   0x0824696e  ldr r3, [pc, #0x40]
 *   0x08246970  str r3, [r2]
 *   0x08246972  movs r5, #1
 *   0x08246974  b #0x824691e
 *   0x08246976  mov.w r3, #3
 *   0x0824697a  strb r3, [r2, #1]
 *   0x0824697c  b #0x82468c2
 *   0x0824697e  mov lr, r6
 *   0x08246980  mov r7, r6
 *   0x08246982  b #0x82468c2
 *   0x08246984  mov lr, r6
 *   0x08246986  b #0x82468c2
 *   0x08246988  movs r3, #2
 *   0x0824698a  str r3, [sp, #8]
 *   0x0824698c  b #0x8246780
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082452a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245498(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824574c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245c34(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08246728(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08246728;
L08246728:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x1423ABF4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r8 = r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08246988;
L0824673a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 21));
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08246988;
L08246744:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 950));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08246988;
L08246750:
    r6 = 0x1423A680u;
    r7 = 0x1423ABFCu;
    r0 = r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r0 = ext_08245498(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08246780;
L08246764:
    r0 = r4;
    r0 = ext_082452a4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0824574c(r0, r1, r2, r3);
    r3 = 0x1423A644u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 56));
    if (r3 != 0) goto L08246788;
L08246778:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 168)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 564)) = (uint8_t)r3;
L08246780:
    r0 = *(volatile uint32_t *)((_frame + 952));
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08246788:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08246780;
L0824678c:
    r1 = 0x1423ABF9u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r0;
    if ((!fC || fZ)) goto L08246780;
L08246798:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 27));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08246780;
L0824679e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r3;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 952));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    }
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 960));
    }
    { int64_t _d = (int64_t)(r2) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000001Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08246780;
L082467bc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = 0x142077DCu;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = 0x142077DAu;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r2 & 0xFFFFu) + (int32_t)r4);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = 0x1423ABFCu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r9 = r4;
    lr_ = 0x00000000u;
L082467e2:
    r3 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082467f4;
L082467e8:
    { int64_t _d = (int64_t)(lr_) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (0x00000000u)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08246780;
L082467ee:
    r3 = 0x1423ABFCu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r7;
    goto L08246780;
L082467f4:
    r3 = *(volatile uint32_t *)((_frame + 956));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 958));
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    /* itee: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 962));
    }
    if (!fZ) {
        r1 = r1 << (0x00000008u & 0xFFu);
    }
    if (!fZ) {
        r1 = r1 & 0xFFFFu;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itete: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 30));
    }
    if (!fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    }
    if (fZ) {
        r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 94));
    }
    if (!fZ) {
        r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    }
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = r3;
    }
    if (!fZ) {
        r5 = r3;
    }
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 956));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r12) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000001u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824683a;
L08246830:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    { int64_t _d = (int64_t)(r12) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000001u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082468f0;
L0824683a:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082468ce;
L0824683e:
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    { int64_t _d = (int64_t)(r1) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r10)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L082468c8;
L08246846:
    r12 = r10 - r1;
    r3 = 0x2FFFu;
    { int64_t _d = (int64_t)(r12) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r3)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0x00000000u;
    }
    if ((!fZ && (fN == fV))) {
        r12 = 0x00000001u;
    }
L0824685a:
    r11 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 14));
    { int64_t _d = (int64_t)(r10) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r11)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08246874;
L08246862:
    { int64_t _d = (int64_t)(r1) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r10)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08246874;
L08246866:
    r11 = r11 - r1;
    { int64_t _d = (int64_t)(r11) - (0x00004800u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00004800u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r12 = 0x00000002u;
    }
L08246874:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 14)) = (uint16_t)r10;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint16_t)r1;
L0824687a:
    { int64_t _d = (int64_t)(r5) - (0x00000063u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000063u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082468b8;
L0824687e:
    if (r0 == 0) goto L082468b8;
L08246880:
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r10) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000010u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082468d2;
L0824688a:
    r3 = *(volatile uint32_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
L08246890:
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r10 = r0 - r3;
    }
    if ((!fC || fZ)) {
        r10 = r3 - r0;
    }
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r0 - r3;
    }
    if ((!fC || fZ)) {
        r3 = r3 - r0;
    }
    r0 = *(volatile uint32_t *)((_frame + 976));
    r10 = r10 & 0xFFFFu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r10;
    if ((!fZ && (fN == fV))) goto L082468de;
L082468b2:
    r3 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r3;
L082468b8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
L082468ba:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082468f4;
L082468be:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824693c;
L082468c2:
    r9 = r9 + 0x00000002u;
    goto L082467e2;
L082468c8:
    r12 = 0x00000000u;
    goto L0824685a;
L082468ce:
    r12 = r1;
    goto L0824687a;
L082468d2:
    { int64_t _d = (int64_t)(r10) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000030u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 964));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000000u;
    }
    goto L08246890;
L082468de:
    r0 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082468b8;
L082468e4:
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082468b8;
L082468ea:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    goto L082468b8;
L082468f0:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082468ba;
L082468f4:
    { int64_t _d = (int64_t)(r1) - (0x0000B400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000B400u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0824697e;
L082468fa:
    r1 = *(volatile uint32_t *)((_frame + 960));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824697e;
L08246900:
    r3 = (r3 & ~0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824697e;
L08246906:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = 0x0202u;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824697e;
L08246910:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r7 = (r7 & 0x000000FFu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08246984;
L08246918:
    r3 = 0x02020301u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824691e:
    r1 = 0x1423A680u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 22)) = (uint8_t)r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = r8;
    r0 = ext_08245c34(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    goto L08246780;
L0824693c:
    { int64_t _d = (int64_t)(r1) - (0x0000B400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000B400u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    if (!fC) goto L0824695a;
L08246944:
    r1 = *(volatile uint32_t *)((_frame + 960));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824695a;
L0824694a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824695a;
L0824694e:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08246976;
L08246952:
    r3 = 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r3;
    goto L08246962;
L0824695a:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08246952;
L0824695e:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08246952;
L08246962:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082468c2;
L0824696e:
    r3 = 0x01010301u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824691e;
L08246976:
    r3 = 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r3;
    goto L082468c2;
L0824697e:
    lr_ = r6;
    r7 = r6;
    goto L082468c2;
L08246984:
    lr_ = r6;
    goto L082468c2;
L08246988:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    goto L08246780;
    return r0;
}
