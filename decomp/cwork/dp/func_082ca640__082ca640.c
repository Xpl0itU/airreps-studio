/*
 * func_082ca640 — S865 CM4 image, flash 0x082CA640, 698 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082ca640  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x082ca644  mov r5, r0
 *   0x082ca646  ldr r7, [pc, #0x2b4]
 *   0x082ca648  ldrb r3, [r0]
 *   0x082ca64a  ldr r1, [pc, #0x2b4]
 *   0x082ca64c  ldr r4, [r7]
 *   0x082ca64e  movs r2, #1
 *   0x082ca650  movs r0, #0
 *   0x082ca652  bl #0x81fd344
 *   0x082ca656  ldrb r3, [r5]
 *   0x082ca658  add.w r6, r4, #0x2e8
 *   0x082ca65c  cmp r3, #0xe
 *   0x082ca65e  bhi.w #0x82ca8ec
 *   0x082ca662  tbh [pc, r3, lsl #1]
 *   0x082ca684  ldr r0, [r7]
 *   0x082ca686  movw r1, #0x80b
 *   0x082ca68a  add.w r0, r0, #0x334
 *   0x082ca68e  bl #0x82d2ac4
 *   0x082ca692  mov r8, r0
 *   0x082ca694  cbnz r0, #0x82ca6a2
 *   0x082ca696  ldr r1, [pc, #0x26c]
 *   0x082ca698  ldr r0, [pc, #0x26c]
 *   0x082ca69a  movw r2, #0x1bd
 *   0x082ca69e  bl #0x8267dd4
 *   0x082ca6a2  mov r0, r8
 *   0x082ca6a4  bl #0x8309150
 *   0x082ca6a8  ldr r0, [r7]
 *   0x082ca6aa  movs r2, #0x13
 *   0x082ca6ac  movs r1, #1
 *   0x082ca6ae  add.w r0, r0, #0x324
 *   0x082ca6b2  bl #0x82cc2b8
 *   0x082ca6b6  ldrb r3, [r4, #5]
 *   0x082ca6b8  str r3, [sp]
 *   0x082ca6ba  mov r0, r6
 *   0x082ca6bc  movs r3, #0x43
 *   0x082ca6be  movs r2, #0
 *   0x082ca6c0  mov r1, r5
 *   0x082ca6c2  bl #0x82d31c8
 *   0x082ca6c6  ldrb.w r3, [r4, #0x1d3]
 *   0x082ca6ca  movs r0, #1
 *   0x082ca6cc  cbz r3, #0x82ca6d6
 *   0x082ca6ce  strb r0, [r5]
 *   0x082ca6d0  add sp, #8
 *   0x082ca6d2  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082ca6d6  movs r3, #4
 *   0x082ca6d8  strb r3, [r5]
 *   0x082ca6da  b #0x82ca6d0
 *   0x082ca6dc  ldrb r3, [r4, #5]
 *   0x082ca6de  str r3, [sp]
 *   0x082ca6e0  movs r2, #0
 *   0x082ca6e2  movs r3, #0x13
 *   0x082ca6e4  mov r1, r5
 *   0x082ca6e6  mov r0, r6
 *   0x082ca6e8  bl #0x82d31c8
 *   0x082ca6ec  movs r3, #1
 *   0x082ca6ee  movs r2, #2
 *   0x082ca6f0  strb.w r3, [r4, #0x24e]
 *   0x082ca6f4  strb.w r3, [r4, #0x227]
 *   0x082ca6f8  strb r2, [r5]
 *   0x082ca6fa  mov r0, r3
 *   0x082ca6fc  b #0x82ca6d0
 *   0x082ca6fe  ldrb r2, [r4, #5]
 *   0x082ca700  cbnz r2, #0x82ca716
 *   0x082ca702  str r2, [sp]
 *   0x082ca704  movs r3, #0x12
 *   0x082ca706  mov r1, r5
 *   0x082ca708  mov r0, r6
 *   0x082ca70a  bl #0x82d31c8
 *   0x082ca70e  movs r3, #4
 *   0x082ca710  strb r3, [r5]
 *   0x082ca712  movs r0, #1
 *   0x082ca714  b #0x82ca6d0
 *   0x082ca716  movs r2, #0
 *   0x082ca718  movs r3, #2
 *   0x082ca71a  str r2, [sp]
 *   0x082ca71c  movs r1, #0x12
 *   0x082ca71e  mov r0, r5
 *   0x082ca720  bl #0x82d3114
 *   0x082ca724  movs r3, #3
 *   0x082ca726  strb r3, [r5]
 *   0x082ca728  b #0x82ca6fa
 *   0x082ca72a  ldrb r3, [r4, #5]
 *   0x082ca72c  str r3, [sp]
 *   0x082ca72e  movs r2, #1
 *   0x082ca730  movs r3, #0x36
 *   0x082ca732  b #0x82ca706
 *   0x082ca734  movs r2, #0xa
 *   0x082ca736  mov r1, r5
 *   0x082ca738  mov r0, r6
 *   0x082ca73a  bl #0x82d32dc
 *   0x082ca73e  movs r3, #5
 *   0x082ca740  b #0x82ca710
 *   0x082ca742  ldrb r3, [r4, #5]
 *   0x082ca744  cbnz r3, #0x82ca754
 *   0x082ca746  ldrb.w r3, [r4, #0x74]
 *   0x082ca74a  cmp r3, #1
 *   0x082ca74c  bne #0x82ca754
 *   0x082ca74e  ldr r0, [r7]
 *   0x082ca750  bl #0x82bb96c
 *   0x082ca754  ldrb r2, [r4, #5]
 *   0x082ca756  ldr.w r1, [r4, #0xb0]
 *   0x082ca75a  cmp r2, #1
 *   0x082ca75c  itt eq
 *   0x082ca75e  ldrh.w r3, [r4, #0xb4]
 *   0x082ca762  strh.w r3, [r4, #0x24c]
 *   0x082ca766  ldr r3, [pc, #0x1a4]
 *   0x082ca768  ldr.w r3, [r3, #0x104]
 *   0x082ca76c  bic r3, r3, #3
 *   0x082ca770  add r3, r1
 *   0x082ca772  add.w r3, r3, #0x3c0
 *   0x082ca776  bic r3, r3, #0xf0000000
 *   0x082ca77a  bic r3, r3, #1
 *   0x082ca77e  str.w r3, [r4, #0x248]
 *   0x082ca782  mov r1, r5
 *   0x082ca784  str r2, [sp]
 *   0x082ca786  movs r3, #0x1a
 *   0x082ca788  movs r2, #0
 *   0x082ca78a  mov r0, r6
 *   0x082ca78c  bl #0x82d31c8
 *   0x082ca790  ldrb.w r3, [r4, #0x24e]
 *   0x082ca794  cbz r3, #0x82ca7be
 *   0x082ca796  movs r3, #6
 *   0x082ca798  b #0x82ca710
 *   0x082ca79a  ldrb r4, [r4, #5]
 *   0x082ca79c  str r4, [sp]
 *   0x082ca79e  cmp r4, #1
 *   0x082ca7a0  bne #0x82ca7b2
 *   0x082ca7a2  movs r3, #0x14
 *   0x082ca7a4  movs r2, #0
 *   0x082ca7a6  mov r1, r5
 *   0x082ca7a8  mov r0, r6
 *   0x082ca7aa  bl #0x82d31c8
 *   0x082ca7ae  movs r3, #7
 *   0x082ca7b0  b #0x82ca710
 *   0x082ca7b2  movs r3, #0x11
 *   0x082ca7b4  movs r2, #0
 *   0x082ca7b6  mov r1, r5
 *   0x082ca7b8  mov r0, r6
 *   0x082ca7ba  bl #0x82d31c8
 *   0x082ca7be  movs r3, #9
 *   0x082ca7c0  b #0x82ca710
 *   0x082ca7c2  movs r2, #0
 *   0x082ca7c4  movs r3, #2
 *   0x082ca7c6  mov r0, r5
 *   0x082ca7c8  str r2, [sp]
 *   0x082ca7ca  movs r1, #0x11
 *   0x082ca7cc  bl #0x82d3114
 *   0x082ca7d0  movs r3, #8
 *   0x082ca7d2  strb r3, [r5]
 *   0x082ca7d4  movs r0, #3
 *   0x082ca7d6  b #0x82ca6d0
 *   0x082ca7d8  ldrb r3, [r4, #5]
 *   0x082ca7da  str r3, [sp]
 *   0x082ca7dc  movs r2, #1
 *   0x082ca7de  movs r3, #0x35
 *   0x082ca7e0  b #0x82ca7b6
 *   0x082ca7e2  ldr r0, [r7]
 *   0x082ca7e4  movs r2, #0x13
 *   0x082ca7e6  movs r1, #2
 *   0x082ca7e8  add.w r0, r0, #0x324
 *   0x082ca7ec  bl #0x82cc2b8
 *   0x082ca7f0  ldrb r3, [r4, #5]
 *   0x082ca7f2  str r3, [sp]
 *   0x082ca7f4  movs r2, #0
 *   0x082ca7f6  movs r3, #0x44
 *   0x082ca7f8  mov r1, r5
 *   0x082ca7fa  mov r0, r6
 *   0x082ca7fc  bl #0x82d31c8
 *   0x082ca800  ldrb.w r3, [r4, #0x1d3]
 *   0x082ca804  cbz r3, #0x82ca80a
 *   0x082ca806  movs r3, #0xa
 *   0x082ca808  b #0x82ca710
 *   0x082ca80a  movs r3, #0xb
 *   0x082ca80c  b #0x82ca710
 *   0x082ca80e  ldr r3, [r7]
 *   0x082ca810  ldr.w r3, [r3, #0x2a8]
 *   0x082ca814  movs r0, #0
 *   0x082ca816  ldrh r1, [r3]
 *   0x082ca818  bl #0x82ac00c
 *   0x082ca81c  cbnz r0, #0x82ca822
 *   0x082ca81e  movs r0, #2
 *   0x082ca820  b #0x82ca6d0
 *   0x082ca822  movs r3, #0
 *   0x082ca824  strb.w r3, [r4, #0x227]
 *   0x082ca828  bl #0x82abc2c
 *   0x082ca82c  movs r3, #0xb
 *   0x082ca82e  strb r3, [r5]
 *   0x082ca830  movs r1, #0x12
 *   0x082ca832  movs r0, #8
 *   0x082ca834  bl #0x82abd14
 *   0x082ca838  mov r8, r0
 *   0x082ca83a  cmp r0, #0
 *   0x082ca83c  beq #0x82ca81e
 *   0x082ca83e  ldrh r0, [r0]
 *   0x082ca840  ldrb.w r3, [r4, #0x24f]
 *   0x082ca844  add r0, r8
 *   0x082ca846  strb r3, [r0, #2]
 *   0x082ca848  ldr r2, [r7, #0x38]
 *   0x082ca84a  cbz r2, #0x82ca88e
 *   0x082ca84c  cbnz r3, #0x82ca886
 *   0x082ca84e  ldrb.w r3, [r7, #0x54]
 *   0x082ca852  strb r3, [r0, #9]
 *   0x082ca854  movs r2, #6
 *   0x082ca856  adds r1, r4, r2
 *   0x082ca858  adds r0, #3
 *   0x082ca85a  bl #0x8309de0
 *   0x082ca85e  ldr r1, [r7]
 *   0x082ca860  mov r0, r8
 *   0x082ca862  bl #0x82bba60
 *   0x082ca866  movs r2, #8
 *   0x082ca868  movs r1, #0
 *   0x082ca86a  add.w r0, r4, #0x248
 *   0x082ca86e  bl #0x82665c0
 *   0x082ca872  ldrb.w r3, [r4, #0x24f]
 *   0x082ca876  cbnz r3, #0x82ca892
 *   0x082ca878  movs r2, #0xa
 *   0x082ca87a  mov r1, r5
 *   0x082ca87c  mov r0, r6
 *   0x082ca87e  bl #0x82d32dc
 *   0x082ca882  movs r3, #0xc
 *   0x082ca884  b #0x82ca710
 *   0x082ca886  ldrb r3, [r4, #5]
 *   0x082ca888  orr r3, r3, #0x40
 *   0x082ca88c  b #0x82ca852
 *   0x082ca88e  ldrb r3, [r4, #5]
 *   0x082ca890  b #0x82ca852
 *   0x082ca892  ldrb.w r3, [r4, #0x39]
 *   0x082ca896  lsls r0, r3, #0x1c
 *   0x082ca898  bmi #0x82ca89e
 *   0x082ca89a  movs r0, #0
 *   0x082ca89c  b #0x82ca6d0
 *   0x082ca89e  ldr r3, [pc, #0x70]
 *   0x082ca8a0  ldrb r3, [r3, #5]
 *   0x082ca8a2  lsls r1, r3, #0x1c
 *   0x082ca8a4  bpl #0x82ca89a
 *   0x082ca8a6  ldrb r4, [r4, #5]
 *   0x082ca8a8  cmp r4, #0
 *   0x082ca8aa  bne #0x82ca89a
 *   0x082ca8ac  ldr r0, [r7]
 *   0x082ca8ae  bl #0x82bb960
 *   0x082ca8b2  b #0x82ca89a
 *   0x082ca8b4  movs r2, #0xd
 *   0x082ca8b6  mov r1, r5
 *   0x082ca8b8  adds r0, r4, #4
 *   0x082ca8ba  bl #0x82ca164
 *   0x082ca8be  subs r0, #0
 *   0x082ca8c0  it ne
 *   0x082ca8c2  movs r0, #1
 *   0x082ca8c4  b #0x82ca6d0
 *   0x082ca8c6  ldrb.w r3, [r4, #0x39]
 *   0x082ca8ca  lsls r2, r3, #0x1b
 *   0x082ca8cc  bpl #0x82ca89a
 *   0x082ca8ce  ldr r3, [pc, #0x40]
 *   0x082ca8d0  ldrb r3, [r3, #5]
 *   0x082ca8d2  lsls r3, r3, #0x1b
 *   0x082ca8d4  bpl #0x82ca89a
 *   0x082ca8d6  ldrb r2, [r4, #5]
 *   0x082ca8d8  cmp r2, #0
 *   0x082ca8da  bne #0x82ca89a
 *   0x082ca8dc  movs r3, #0x1d
 *   0x082ca8de  str r2, [sp]
 *   0x082ca8e0  mov r1, r5
 *   0x082ca8e2  mov r0, r6
 *   0x082ca8e4  bl #0x82d31c8
 *   0x082ca8e8  movs r3, #0xe
 *   0x082ca8ea  b #0x82ca710
 *   0x082ca8ec  ldr r1, [pc, #0x14]
 *   0x082ca8ee  ldr r0, [pc, #0x18]
 *   0x082ca8f0  movw r2, #0x2b7
 *   0x082ca8f4  bl #0x8267dd4
 *   0x082ca8f8  b #0x82ca712
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ac00c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb960(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb96c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bba60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ca164(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc2b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3114(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082ca640(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ca640;
L082ca640:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r7 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060C9792u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r4 + 0x000002E8u;
    { int64_t _d = (int64_t)(r3) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ca8ec;
L082ca662:
    switch (r3) {
    case 0: goto L082ca684;
    case 1: goto L082ca6dc;
    case 2: goto L082ca6fe;
    case 3: goto L082ca72a;
    case 4: goto L082ca734;
    case 5: goto L082ca742;
    case 6: goto L082ca79a;
    case 7: goto L082ca7c2;
    case 8: goto L082ca7d8;
    case 9: goto L082ca7e2;
    case 10: goto L082ca80e;
    case 11: goto L082ca830;
    case 12: goto L082ca8b4;
    case 13: goto L082ca8c6;
    case 14: goto L082ca89a;
    default: return r0; }
L082ca684:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = 0x080Bu;
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r8 = r0;
    if (r0 != 0) goto L082ca6a2;
L082ca696:
    r1 = 0x083304DDu;
    r0 = 0x0832E881u;
    r2 = 0x01BDu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082ca6a2:
    r0 = r8;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000324u;
    r0 = ext_082cc2b8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r0 = r6;
    r3 = 0x00000043u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 467));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r3 == 0) goto L082ca6d6;
L082ca6ce:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r0;
L082ca6d0:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ca6d6:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082ca6d0;
L082ca6dc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 590)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 551)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
L082ca6fa:
    r0 = r3;
    goto L082ca6d0;
L082ca6fe:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r2 != 0) goto L082ca716;
L082ca702:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ca706:
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ca710:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082ca712:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca6d0;
L082ca716:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x00000012u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082d3114(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082ca6fa;
L082ca72a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000036u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca706;
L082ca734:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca710;
L082ca742:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r3 != 0) goto L082ca754;
L082ca746:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 116));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca754;
L082ca74e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_082bb96c(r0, r1, r2, r3);
L082ca754:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 180));
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 588)) = (uint16_t)r3;
    }
    r3 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260));
    r3 = (r3 & ~0x00000003u);
    r3 = r3 + r1;
    r3 = r3 + 0x000003C0u;
    r3 = (r3 & ~0xF0000000u);
    r3 = (r3 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 584)) = (uint32_t)r3;
    r1 = r5;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r3 = 0x0000001Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 590));
    if (r3 == 0) goto L082ca7be;
L082ca796:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca710;
L082ca79a:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca7b2;
L082ca7a2:
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca710;
L082ca7b2:
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ca7b6:
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
L082ca7be:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca710;
L082ca7c2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x00000011u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d3114(r0, r1, r2, r3);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca6d0;
L082ca7d8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000035u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca7b6;
L082ca7e2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000324u;
    r0 = ext_082cc2b8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000044u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 467));
    if (r3 == 0) goto L082ca80a;
L082ca806:
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca710;
L082ca80a:
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca710;
L082ca80e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 680));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_082ac00c(r0, r1, r2, r3);
    if (r0 != 0) goto L082ca822;
L082ca81e:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca6d0;
L082ca822:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 551)) = (uint8_t)r3;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082ca830:
    r1 = 0x00000012u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ca81e;
L082ca83e:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 591));
    r0 = r0 + r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 56));
    if (r2 == 0) goto L082ca88e;
L082ca84c:
    if (r3 != 0) goto L082ca886;
L082ca84e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 84));
L082ca852:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = r8;
    r0 = ext_082bba60(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000248u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 591));
    if (r3 != 0) goto L082ca892;
L082ca878:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca710;
L082ca886:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = (r3 | 0x00000040u);
    goto L082ca852;
L082ca88e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    goto L082ca852;
L082ca892:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 57));
    r0 = sh_lsl(r3, 0x0000001Cu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082ca89e;
L082ca89a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca6d0;
L082ca89e:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r1 = sh_lsl(r3, 0x0000001Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ca89a;
L082ca8a6:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca89a;
L082ca8ac:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_082bb960(r0, r1, r2, r3);
    goto L082ca89a;
L082ca8b4:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082ca164(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    goto L082ca6d0;
L082ca8c6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 57));
    r2 = sh_lsl(r3, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ca89a;
L082ca8ce:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ca89a;
L082ca8d6:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca89a;
L082ca8dc:
    r3 = 0x0000001Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca710;
L082ca8ec:
    r1 = 0x083304DDu;
    r0 = 0x0832E881u;
    r2 = 0x02B7u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082ca712;
    return r0;
}
