/*
 * func_08274788 — S865 CM4 image, flash 0x08274788, 598 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08274788  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0827478c  sub sp, #0x24
 *   0x0827478e  ldrd r6, sl, [sp, #0x48]
 *   0x08274792  mov r7, r3
 *   0x08274794  ldr r3, [sp, #0x50]
 *   0x08274796  strb.w r0, [sp, #0x1f]
 *   0x0827479a  strd r1, r2, [sp, #0x14]
 *   0x0827479e  strd sl, r3, [sp, #8]
 *   0x082747a2  strd r7, r6, [sp]
 *   0x082747a6  mov r3, r0
 *   0x082747a8  ldr r1, [pc, #0x234]
 *   0x082747aa  ldr r0, [pc, #0x238]
 *   0x082747ac  ldr.w sb, [pc, #0x270]
 *   0x082747b0  movs r2, #5
 *   0x082747b2  bl #0x81fc2e4
 *   0x082747b6  cmp.w sl, #0
 *   0x082747ba  beq #0x82747c8
 *   0x082747bc  ldrh.w r2, [sl]
 *   0x082747c0  ldrh.w r3, [sb, #0x136]
 *   0x082747c4  cmp r2, r3
 *   0x082747c6  bhi #0x827481a
 *   0x082747c8  ldr r3, [sp, #0x50]
 *   0x082747ca  cbz r3, #0x82747d6
 *   0x082747cc  ldrh r2, [r3]
 *   0x082747ce  ldrh.w r3, [sb, #0x136]
 *   0x082747d2  cmp r2, r3
 *   0x082747d4  bhi #0x827481a
 *   0x082747d6  bl #0x82832d0
 *   0x082747da  ldr.w r5, [sb, #0x124]
 *   0x082747de  cbz r5, #0x82747fa
 *   0x082747e0  ldr r1, [pc, #0x204]
 *   0x082747e2  ldr r0, [pc, #0x200]
 *   0x082747e4  ldr.w r8, [pc, #0x23c]
 *   0x082747e8  movs r2, #0
 *   0x082747ea  bl #0x81fc310
 *   0x082747ee  bl #0x82832ec
 *   0x082747f2  mov r0, r8
 *   0x082747f4  add sp, #0x24
 *   0x082747f6  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082747fa  ldr r2, [pc, #0x1f0]
 *   0x082747fc  movw r3, #0x52c
 *   0x08274800  movs r1, #0xb
 *   0x08274802  mov r0, r5
 *   0x08274804  bl #0x82822e4
 *   0x08274808  mov r4, r0
 *   0x0827480a  cbnz r0, #0x8274820
 *   0x0827480c  mov r2, r0
 *   0x0827480e  ldr r1, [pc, #0x1e0]
 *   0x08274810  ldr r0, [pc, #0x1d0]
 *   0x08274812  bl #0x81fc310
 *   0x08274816  bl #0x82832ec
 *   0x0827481a  ldr.w r8, [pc, #0x20c]
 *   0x0827481e  b #0x82747f2
 *   0x08274820  mov r1, r5
 *   0x08274822  movs r2, #0xb
 *   0x08274824  bl #0x828380c
 *   0x08274828  ldrb.w r2, [sp, #0x1f]
 *   0x0827482c  ldr r1, [pc, #0x1c4]
 *   0x0827482e  ldr.w r0, [sb, #0x138]
 *   0x08274832  bl #0x8281ef2
 *   0x08274836  mov r5, r0
 *   0x08274838  cmp r0, #0
 *   0x0827483a  bne #0x82748fe
 *   0x0827483c  cbnz r6, #0x8274860
 *   0x0827483e  ldr r1, [pc, #0x1b8]
 *   0x08274840  ldr r0, [pc, #0x1a0]
 *   0x08274842  ldr.w r8, [pc, #0x1e8]
 *   0x08274846  mov r2, r6
 *   0x08274848  bl #0x81fc310
 *   0x0827484c  ldr r2, [pc, #0x19c]
 *   0x0827484e  movw r3, #0x537
 *   0x08274852  mov r1, r4
 *   0x08274854  mov r0, r6
 *   0x08274856  bl #0x82824b0
 *   0x0827485a  bl #0x82832ec
 *   0x0827485e  b #0x82747f2
 *   0x08274860  ldrb.w fp, [sp, #0x1f]
 *   0x08274864  ldr r1, [pc, #0x194]
 *   0x08274866  ldr r0, [pc, #0x17c]
 *   0x08274868  str.w fp, [sp]
 *   0x0827486c  add.w sb, sb, fp, lsr #3
 *   0x08274870  movs r3, #1
 *   0x08274872  movs r2, #2
 *   0x08274874  bl #0x81fc2e4
 *   0x08274878  ldrb.w r8, [sb, #0x13c]
 *   0x0827487c  and r3, fp, #7
 *   0x08274880  asr.w r8, r8, r3
 *   0x08274884  ands r8, r8, #1
 *   0x08274888  str r3, [sp, #0x10]
 *   0x0827488a  beq #0x82748b2
 *   0x0827488c  ldr r1, [pc, #0x170]
 *   0x0827488e  ldr r0, [pc, #0x154]
 *   0x08274890  mov r3, fp
 *   0x08274892  movs r2, #1
 *   0x08274894  bl #0x81fc2e4
 *   0x08274898  ldr r1, [pc, #0x168]
 *   0x0827489a  ldr r0, [pc, #0x148]
 *   0x0827489c  movs r2, #0
 *   0x0827489e  bl #0x81fc310
 *   0x082748a2  ldr r2, [pc, #0x148]
 *   0x082748a4  movw r3, #0x53c
 *   0x082748a8  mov r1, r4
 *   0x082748aa  movs r0, #0
 *   0x082748ac  bl #0x82824b0
 *   0x082748b0  b #0x8274816
 *   0x082748b2  ldr r1, [pc, #0x154]
 *   0x082748b4  mov.w r2, #0x270
 *   0x082748b8  movs r0, #0x11
 *   0x082748ba  bl #0x82828f4
 *   0x082748be  mov r5, r0
 *   0x082748c0  cmp r0, #0
 *   0x082748c2  beq #0x8274976
 *   0x082748c4  mov r1, r8
 *   0x082748c6  movs r2, #0xe
 *   0x082748c8  bl #0x828380c
 *   0x082748cc  ldr r3, [sp, #0x10]
 *   0x082748ce  ldrb.w r1, [sb, #0x13c]
 *   0x082748d2  ldr r0, [pc, #0x138]
 *   0x082748d4  mov.w r8, #1
 *   0x082748d8  lsl.w r2, r8, r3
 *   0x082748dc  orrs r2, r1
 *   0x082748de  strb.w r2, [sb, #0x13c]
 *   0x082748e2  mov r1, r5
 *   0x082748e4  mov r2, r8
 *   0x082748e6  strb.w fp, [r5, #4]
 *   0x082748ea  bl #0x8281ea4
 *   0x082748ee  ldrb r3, [r5, #4]
 *   0x082748f0  ldr r1, [pc, #0x11c]
 *   0x082748f2  ldr r0, [pc, #0xf0]
 *   0x082748f4  mov r2, r8
 *   0x082748f6  bl #0x81fc2e4
 *   0x082748fa  strb.w r8, [r4, #6]
 *   0x082748fe  ldr r3, [sp, #0x18]
 *   0x08274900  cmp r3, #3
 *   0x08274902  ittt eq
 *   0x08274904  ldrb r3, [r4, #6]
 *   0x08274906  orr r3, r3, #0x10
 *   0x0827490a  strb r3, [r4, #6]
 *   0x0827490c  ldr r3, [sp, #0x14]
 *   0x0827490e  strb r3, [r4, #8]
 *   0x08274910  ldrb.w r3, [sp, #0x1f]
 *   0x08274914  strb r3, [r4, #9]
 *   0x08274916  movs r3, #0x7f
 *   0x08274918  strb r3, [r4, #0xa]
 *   0x0827491a  cbz r6, #0x8274934
 *   0x0827491c  ldr r1, [pc, #0xf4]
 *   0x0827491e  add.w r3, sp, #0x1f
 *   0x08274922  mov r2, r6
 *   0x08274924  movw r0, #0x2036
 *   0x08274928  bl #0x82745ac
 *   0x0827492c  mov r8, r0
 *   0x0827492e  cbnz r0, #0x8274998
 *   0x08274930  ldrb r3, [r6, #9]
 *   0x08274932  strb r3, [r4, #7]
 *   0x08274934  cbz r7, #0x8274954
 *   0x08274936  ldr r1, [pc, #0xdc]
 *   0x08274938  add.w r3, sp, #0x1f
 *   0x0827493c  mov r2, r7
 *   0x0827493e  movw r0, #0x2035
 *   0x08274942  bl #0x82745ac
 *   0x08274946  mov r8, r0
 *   0x08274948  cbnz r0, #0x8274998
 *   0x0827494a  movs r2, #6
 *   0x0827494c  mov r1, r7
 *   0x0827494e  mov r0, r4
 *   0x08274950  bl #0x8283798
 *   0x08274954  cmp.w sl, #0
 *   0x08274958  bne #0x8274982
 *   0x0827495a  ldr r3, [sp, #0x50]
 *   0x0827495c  cbnz r3, #0x82749c6
 *   0x0827495e  movs r3, #0
 *   0x08274960  mov r2, r4
 *   0x08274962  mvn r1, #0xef000000
 *   0x08274966  mov r0, r3
 *   0x08274968  bl #0x82743c4
 *   0x0827496c  mov r8, r0
 *   0x0827496e  cbnz r0, #0x8274998
 *   0x08274970  bl #0x82832ec
 *   0x08274974  b #0x82747f2
 *   0x08274976  mov r2, r0
 *   0x08274978  ldr r1, [pc, #0x9c]
 *   0x0827497a  ldr r0, [pc, #0x68]
 *   0x0827497c  bl #0x81fc2e4
 *   0x08274980  b #0x8274898
 *   0x08274982  ldr r1, [pc, #0x90]
 *   0x08274984  add.w r3, sp, #0x1f
 *   0x08274988  mov r2, sl
 *   0x0827498a  movw r0, #0x2037
 *   0x0827498e  bl #0x82745ac
 *   0x08274992  mov r8, r0
 *   0x08274994  cmp r0, #0
 *   0x08274996  beq #0x827495a
 *   0x08274998  mov r3, r8
 *   0x0827499a  ldr r1, [pc, #0x80]
 *   0x0827499c  ldr r0, [pc, #0x44]
 *   0x0827499e  movs r2, #1
 *   0x082749a0  bl #0x81fc310
 *   0x082749a4  ldrb r3, [r4, #6]
 *   0x082749a6  cmp r3, #1
 *   0x082749a8  bne #0x82749b0
 *   0x082749aa  ldrb r0, [r5, #4]
 *   0x082749ac  bl #0x8273b50
 *   0x082749b0  ldr r2, [pc, #0x38]
 *   0x082749b2  movw r3, #0x56b
 *   0x082749b6  mov r1, r4
 *   0x082749b8  movs r0, #0
 *   0x082749ba  bl #0x82824b0
 *   0x082749be  ldr r0, [pc, #0x54]
 *   0x082749c0  bl #0x8274398
 *   0x082749c4  b #0x8274970
 *   0x082749c6  ldr r2, [sp, #0x50]
 *   0x082749c8  ldr r1, [pc, #0x48]
 *   0x082749ca  add.w r3, sp, #0x1f
 *   0x082749ce  movw r0, #0x2038
 *   0x082749d2  bl #0x82745ac
 *   0x082749d6  mov r8, r0
 *   0x082749d8  cmp r0, #0
 *   0x082749da  beq #0x827495e
 *   0x082749dc  b #0x8274998
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082743c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082745ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_08274788(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08274788;
L08274788:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint32_t *)((_frame + 1024));
    r10 = *(volatile uint32_t *)((uint8_t *)((_frame + 1024)) + 4);
    r7 = r3;
    r3 = *(volatile uint32_t *)((_frame + 1032));
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r0;
    *(volatile uint32_t *)((_frame + 972)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 960)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 952)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r6;
    r3 = r0;
    r1 = 0x06048177u;
    r0 = 0x0830F803u;
    r9 = 0x14241518u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082747c8;
L082747bc:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 310));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827481a;
L082747c8:
    r3 = *(volatile uint32_t *)((_frame + 1032));
    if (r3 == 0) goto L082747d6;
L082747cc:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 310));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827481a;
L082747d6:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 292));
    if (r5 == 0) goto L082747fa;
L082747e0:
    r1 = 0x0604810Eu;
    r0 = 0x0830F803u;
    r8 = 0x03FFFFF4u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L082747f2:
    r0 = r8;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082747fa:
    r2 = 0x0832C57Au;
    r3 = 0x052Cu;
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082822e4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08274820;
L0827480c:
    r2 = r0;
    r1 = 0x060480AFu;
    r0 = 0x0830F803u;
    r0 = ext_081fc310(r0, r1, r2, r3);
L08274816:
    r0 = ext_082832ec(r0, r1, r2, r3);
L0827481a:
    r8 = 0x03FFFFF2u;
    goto L082747f2;
L08274820:
    r1 = r5;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 983));
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 312));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082748fe;
L0827483c:
    if (r6 != 0) goto L08274860;
L0827483e:
    r1 = 0x0604804Au;
    r0 = 0x0830F803u;
    r8 = 0x03FFFFF1u;
    r2 = r6;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r2 = 0x0832C57Au;
    r3 = 0x0537u;
    r1 = r4;
    r0 = r6;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082747f2;
L08274860:
    r11 = *(volatile uint8_t *)((_frame + 983));
    r1 = 0x06048B07u;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r11;
    r9 = r9 + sh_lsr(r11, 3u);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 316));
    r3 = (r11 & 0x00000007u);
    r8 = (uint32_t)((int32_t)r8 >> (r3 & 0xFFu));
    r8 = (r8 & 0x00000001u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    if (fZ) goto L082748b2;
L0827488c:
    r1 = 0x06048AAFu;
    r0 = 0x0830F803u;
    r3 = r11;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L08274898:
    r1 = 0x06047FE3u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r2 = 0x0832C57Au;
    r3 = 0x053Cu;
    r1 = r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L08274816;
L082748b2:
    r1 = 0x0832C4BEu;
    r2 = 0x00000270u;
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274976;
L082748c4:
    r1 = r8;
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 316));
    r0 = 0x14241650u;
    r8 = 0x00000001u;
    r2 = r8 << (r3 & 0xFFu);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 316)) = (uint8_t)r2;
    r1 = r5;
    r2 = r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint8_t)r11;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06048A5Eu;
    r0 = 0x0830F803u;
    r2 = r8;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r8;
L082748fe:
    r3 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    }
    if (fZ) {
        r3 = (r3 | 0x00000010u);
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    }
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 983));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
    r3 = 0x0000007Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r3;
    if (r6 == 0) goto L08274934;
L0827491c:
    r1 = 0x1424163Cu;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Fu;
    r2 = r6;
    r0 = 0x2036u;
    r0 = ext_082745ac(r0, r1, r2, r3);
    r8 = r0;
    if (r0 != 0) goto L08274998;
L08274930:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r3;
L08274934:
    if (r7 == 0) goto L08274954;
L08274936:
    r1 = 0x1424163Cu;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Fu;
    r2 = r7;
    r0 = 0x2035u;
    r0 = ext_082745ac(r0, r1, r2, r3);
    r8 = r0;
    if (r0 != 0) goto L08274998;
L0827494a:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r4;
    r0 = ext_08283798(r0, r1, r2, r3);
L08274954:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274982;
L0827495a:
    r3 = *(volatile uint32_t *)((_frame + 1032));
    if (r3 != 0) goto L082749c6;
L0827495e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = ~0xEF000000u;
    r0 = r3;
    r0 = ext_082743c4(r0, r1, r2, r3);
    r8 = r0;
    if (r0 != 0) goto L08274998;
L08274970:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082747f2;
L08274976:
    r2 = r0;
    r1 = 0x06048A20u;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L08274898;
L08274982:
    r1 = 0x1424163Cu;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Fu;
    r2 = r10;
    r0 = 0x2037u;
    r0 = ext_082745ac(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827495a;
L08274998:
    r3 = r8;
    r1 = 0x06047F81u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082749b0;
L082749aa:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08273b50(r0, r1, r2, r3);
L082749b0:
    r2 = 0x0832C57Au;
    r3 = 0x056Bu;
    r1 = r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = 0x1424163Cu;
    r0 = ext_08274398(r0, r1, r2, r3);
    goto L08274970;
L082749c6:
    r2 = *(volatile uint32_t *)((_frame + 1032));
    r1 = 0x1424163Cu;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Fu;
    r0 = 0x2038u;
    r0 = ext_082745ac(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827495e;
L082749dc:
    goto L08274998;
    return r0;
}
