/*
 * func_082aa388 — S865 CM4 image, flash 0x082AA388, 684 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082aa388  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082aa38c  ldrh r4, [r0]
 *   0x082aa38e  add r4, r0
 *   0x082aa390  sub sp, #0x24
 *   0x082aa392  ldrb.w sl, [r4, #0x11]
 *   0x082aa396  str r0, [sp, #0xc]
 *   0x082aa398  lsl.w r1, sl, #1
 *   0x082aa39c  adds r1, #3
 *   0x082aa39e  uxtb r1, r1
 *   0x082aa3a0  movw r0, #0x2062
 *   0x082aa3a4  bl #0x82abdb2
 *   0x082aa3a8  mov r8, r0
 *   0x082aa3aa  cbz r0, #0x82aa3be
 *   0x082aa3ac  movs r1, #0xfc
 *   0x082aa3ae  movs r0, #4
 *   0x082aa3b0  bl #0x82acbd0
 *   0x082aa3b4  mov sb, r0
 *   0x082aa3b6  cbnz r0, #0x82aa3c2
 *   0x082aa3b8  mov r0, r8
 *   0x082aa3ba  bl #0x8309150
 *   0x082aa3be  movs r0, #1
 *   0x082aa3c0  b #0x82aa492
 *   0x082aa3c2  ldrh.w r3, [r8]
 *   0x082aa3c6  ldrb r7, [r4, #5]
 *   0x082aa3c8  ldrb r1, [r4, #9]
 *   0x082aa3ca  ldrb.w fp, [r4, #8]
 *   0x082aa3ce  ldrb r2, [r4, #7]
 *   0x082aa3d0  add r3, r8
 *   0x082aa3d2  str r3, [sp, #8]
 *   0x082aa3d4  ldrh r3, [r0]
 *   0x082aa3d6  str r3, [sp, #0x10]
 *   0x082aa3d8  ldrb r3, [r4, #6]
 *   0x082aa3da  ldr r0, [sp, #8]
 *   0x082aa3dc  lsls r7, r7, #8
 *   0x082aa3de  orr.w r7, r7, r3, lsl #16
 *   0x082aa3e2  ldrb r3, [r4, #4]
 *   0x082aa3e4  orrs r7, r3
 *   0x082aa3e6  ldrb r3, [r4, #3]
 *   0x082aa3e8  strb r3, [r0, #6]
 *   0x082aa3ea  strb.w sl, [r0, #7]
 *   0x082aa3ee  ldrb r5, [r4, #3]
 *   0x082aa3f0  cmp r5, #0xef
 *   0x082aa3f2  bhi.w #0x82aa630
 *   0x082aa3f6  ldr r3, [pc, #0x23c]
 *   0x082aa3f8  sub.w r0, r7, #0xff
 *   0x082aa3fc  cmp r0, r3
 *   0x082aa3fe  bhi.w #0x82aa630
 *   0x082aa402  lsl.w fp, fp, #8
 *   0x082aa406  orr.w fp, fp, r1, lsl #16
 *   0x082aa40a  orr.w fp, fp, r2
 *   0x082aa40e  sub.w r2, fp, #0xff
 *   0x082aa412  cmp r2, r3
 *   0x082aa414  bhi.w #0x82aa630
 *   0x082aa418  ldrb r3, [r4, #0xa]
 *   0x082aa41a  cmp r3, #7
 *   0x082aa41c  bhi.w #0x82aa630
 *   0x082aa420  ldrb r3, [r4, #0xb]
 *   0x082aa422  cmp r3, #1
 *   0x082aa424  bhi.w #0x82aa630
 *   0x082aa428  ldrb r3, [r4, #0xc]
 *   0x082aa42a  cmp r3, #1
 *   0x082aa42c  bhi.w #0x82aa630
 *   0x082aa430  ldrh.w r3, [r4, #0xd]
 *   0x082aa434  subs r3, #5
 *   0x082aa436  uxth r3, r3
 *   0x082aa438  movw r2, #0xf9b
 *   0x082aa43c  cmp r3, r2
 *   0x082aa43e  bhi.w #0x82aa630
 *   0x082aa442  ldrh.w r3, [r4, #0xf]
 *   0x082aa446  subs r3, #5
 *   0x082aa448  uxth r3, r3
 *   0x082aa44a  cmp r3, r2
 *   0x082aa44c  bhi.w #0x82aa630
 *   0x082aa450  cmp.w sl, #0x1f
 *   0x082aa454  bhi.w #0x82aa630
 *   0x082aa458  mov r1, sl
 *   0x082aa45a  add.w r0, r4, #0x12
 *   0x082aa45e  bl #0x82aa340
 *   0x082aa462  mov r6, r0
 *   0x082aa464  cbnz r0, #0x82aa47a
 *   0x082aa466  mov r1, r0
 *   0x082aa468  movw r2, #0xffff
 *   0x082aa46c  mov r0, r5
 *   0x082aa46e  bl #0x82b5ae0
 *   0x082aa472  cmp r0, #2
 *   0x082aa474  mov r5, r0
 *   0x082aa476  bne #0x82aa498
 *   0x082aa478  movs r6, #7
 *   0x082aa47a  ldr r0, [sp, #0xc]
 *   0x082aa47c  bl #0x8309150
 *   0x082aa480  ldr r3, [sp, #8]
 *   0x082aa482  mov r0, r8
 *   0x082aa484  strb r6, [r3, #5]
 *   0x082aa486  bl #0x82abc2c
 *   0x082aa48a  mov r0, sb
 *   0x082aa48c  bl #0x82abc2c
 *   0x082aa490  movs r0, #0
 *   0x082aa492  add sp, #0x24
 *   0x082aa494  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082aa498  movs r0, #1
 *   0x082aa49a  bl #0x82afe48
 *   0x082aa49e  cmp r0, #0
 *   0x082aa4a0  beq #0x82aa478
 *   0x082aa4a2  cmp r5, #0xff
 *   0x082aa4a4  bne #0x82aa570
 *   0x082aa4a6  mov r0, r6
 *   0x082aa4a8  bl #0x82b5b2c
 *   0x082aa4ac  mov r3, r6
 *   0x082aa4ae  mov r5, r0
 *   0x082aa4b0  sub.w r0, sl, r3
 *   0x082aa4b4  uxtb r0, r0
 *   0x082aa4b6  bl #0x82d04f0
 *   0x082aa4ba  cmp r0, #0
 *   0x082aa4bc  beq.w #0x82aa618
 *   0x082aa4c0  mov r0, r5
 *   0x082aa4c2  bl #0x82b5c58
 *   0x082aa4c6  cmp r0, #0
 *   0x082aa4c8  bne.w #0x82aa628
 *   0x082aa4cc  ldrb r3, [r4, #0xc]
 *   0x082aa4ce  cmp r3, #1
 *   0x082aa4d0  beq.w #0x82aa62c
 *   0x082aa4d4  ldrb r3, [r5]
 *   0x082aa4d6  bic r3, r3, #6
 *   0x082aa4da  strb r3, [r5]
 *   0x082aa4dc  ldrb r3, [r4, #3]
 *   0x082aa4de  strb.w r3, [r5, #0x2c]
 *   0x082aa4e2  strd r7, fp, [r5, #0x48]
 *   0x082aa4e6  ldr r3, [pc, #0x150]
 *   0x082aa4e8  ldrb r2, [r4, #0xa]
 *   0x082aa4ea  ldr.w fp, [pc, #0x154]
 *   0x082aa4ee  add.w r3, r3, r2, lsl #1
 *   0x082aa4f2  adds r4, #0x12
 *   0x082aa4f4  ldrh.w r3, [r3, #0x406]
 *   0x082aa4f8  strh r3, [r5, #0x32]
 *   0x082aa4fa  ldrb r3, [r4, #-0x7]
 *   0x082aa4fe  strb.w r3, [r5, #0x2d]
 *   0x082aa502  ldrb r3, [r4, #-0x6]
 *   0x082aa506  strb.w r3, [r5, #0x2e]
 *   0x082aa50a  ldrh r2, [r4, #-0x5]
 *   0x082aa50e  mov.w r3, #0x3e8
 *   0x082aa512  muls r2, r3, r2
 *   0x082aa514  str r2, [r5, #0x38]
 *   0x082aa516  ldrh r2, [r4, #-0x3]
 *   0x082aa51a  muls r3, r2, r3
 *   0x082aa51c  str r3, [r5, #0x3c]
 *   0x082aa51e  mov r7, r0
 *   0x082aa520  uxtb r3, r7
 *   0x082aa522  cmp sl, r3
 *   0x082aa524  bhi #0x82aa5ac
 *   0x082aa526  mov r0, r5
 *   0x082aa528  bl #0x82b613c
 *   0x082aa52c  cbnz r0, #0x82aa53a
 *   0x082aa52e  ldr r1, [pc, #0x10c]
 *   0x082aa530  ldr r0, [pc, #0x10c]
 *   0x082aa532  movw r2, #0x18c6
 *   0x082aa536  bl #0x8267dd4
 *   0x082aa53a  ldr r2, [r5, #0x50]
 *   0x082aa53c  ldrh r3, [r5, #0x34]
 *   0x082aa53e  movs r1, #0x64
 *   0x082aa540  movw r0, #0x4e2
 *   0x082aa544  muls r1, r2, r1
 *   0x082aa546  muls r0, r3, r0
 *   0x082aa548  udiv r1, r1, r0
 *   0x082aa54c  cmp r1, #0x4f
 *   0x082aa54e  itt hi
 *   0x082aa550  mov.w r2, #0x3e8
 *   0x082aa554  muls r2, r3, r2
 *   0x082aa556  ldrb r1, [r5, #2]
 *   0x082aa558  ldrb r0, [r5, #3]
 *   0x082aa55a  str r2, [sp]
 *   0x082aa55c  movs r2, #0
 *   0x082aa55e  bl #0x829d0ec
 *   0x082aa562  cmp r0, #0
 *   0x082aa564  bne #0x82aa604
 *   0x082aa566  mov r0, r8
 *   0x082aa568  bl #0x8309150
 *   0x082aa56c  mov r0, sb
 *   0x082aa56e  b #0x82aa3ba
 *   0x082aa570  ldr r0, [pc, #0xd0]
 *   0x082aa572  sxth r5, r5
 *   0x082aa574  movs r3, #9
 *   0x082aa576  smlabb r3, r3, sl, r4
 *   0x082aa57a  rsb r5, r5, r5, lsl #4
 *   0x082aa57e  str r3, [sp, #0x14]
 *   0x082aa580  add.w r5, r0, r5, lsl #3
 *   0x082aa584  mov r2, r4
 *   0x082aa586  mov r3, r6
 *   0x082aa588  ldr r1, [sp, #0x14]
 *   0x082aa58a  cmp r1, r2
 *   0x082aa58c  beq #0x82aa4b0
 *   0x082aa58e  ldrb r1, [r2, #0x12]
 *   0x082aa590  str r3, [sp, #0x1c]
 *   0x082aa592  mov r0, r5
 *   0x082aa594  str r2, [sp, #0x18]
 *   0x082aa596  bl #0x82b5c5e
 *   0x082aa59a  ldr r3, [sp, #0x1c]
 *   0x082aa59c  ldr r2, [sp, #0x18]
 *   0x082aa59e  cmp r0, #0
 *   0x082aa5a0  ite eq
 *   0x082aa5a2  mov r0, r3
 *   0x082aa5a4  adds r0, r3, #1
 *   0x082aa5a6  uxtb r3, r0
 *   0x082aa5a8  adds r2, #9
 *   0x082aa5aa  b #0x82aa588
 *   0x082aa5ac  ldrb r1, [r4]
 *   0x082aa5ae  mov r0, r5
 *   0x082aa5b0  bl #0x82b5c5e
 *   0x082aa5b4  mov r3, r0
 *   0x082aa5b6  cbnz r0, #0x82aa5d2
 *   0x082aa5b8  mov r0, r5
 *   0x082aa5ba  bl #0x82d03cc
 *   0x082aa5be  mov r3, r0
 *   0x082aa5c0  cbnz r0, #0x82aa5d2
 *   0x082aa5c2  str r0, [sp, #0x14]
 *   0x082aa5c4  ldr r1, [pc, #0x74]
 *   0x082aa5c6  movw r2, #0x18bb
 *   0x082aa5ca  mov r0, fp
 *   0x082aa5cc  bl #0x8267dd4
 *   0x082aa5d0  ldr r3, [sp, #0x14]
 *   0x082aa5d2  ldrb r2, [r4]
 *   0x082aa5d4  strb r2, [r3, #0x18]
 *   0x082aa5d6  ldrh.w r2, [r4, #1]
 *   0x082aa5da  strh r2, [r3, #0x22]
 *   0x082aa5dc  ldrh.w r2, [r4, #3]
 *   0x082aa5e0  strh r2, [r3, #0x24]
 *   0x082aa5e2  ldrb r2, [r4, #5]
 *   0x082aa5e4  strb r2, [r3, #0x1a]
 *   0x082aa5e6  ldrb r2, [r4, #6]
 *   0x082aa5e8  strb r2, [r3, #0x1b]
 *   0x082aa5ea  ldrb r2, [r4, #7]
 *   0x082aa5ec  strb r2, [r3, #0x1e]
 *   0x082aa5ee  ldrb r2, [r4, #8]
 *   0x082aa5f0  strb r2, [r3, #0x1f]
 *   0x082aa5f2  ldr r2, [r3, #8]
 *   0x082aa5f4  ldr r3, [sp, #8]
 *   0x082aa5f6  ldrh r2, [r2]
 *   0x082aa5f8  add.w r3, r3, r7, lsl #1
 *   0x082aa5fc  adds r4, #9
 *   0x082aa5fe  strh r2, [r3, #8]
 *   0x082aa600  adds r7, #1
 *   0x082aa602  b #0x82aa520
 *   0x082aa604  ldr r2, [sp, #0x10]
 *   0x082aa606  add.w r3, sb, #2
 *   0x082aa60a  add r3, r2
 *   0x082aa60c  ldrh r2, [r5, #0x34]
 *   0x082aa60e  strh r2, [r3, #2]
 *   0x082aa610  ldrb.w r2, [r5, #0x2c]
 *   0x082aa614  strb r2, [r3, #1]
 *   0x082aa616  b #0x82aa47a
 *   0x082aa618  movs r6, #9
 *   0x082aa61a  cmp r5, #0
 *   0x082aa61c  beq.w #0x82aa47a
 *   0x082aa620  mov r0, r5
 *   0x082aa622  bl #0x82b5b6c
 *   0x082aa626  b #0x82aa47a
 *   0x082aa628  movs r6, #0xc
 *   0x082aa62a  b #0x82aa61a
 *   0x082aa62c  movs r6, #0x11
 *   0x082aa62e  b #0x82aa61a
 *   0x082aa630  movs r6, #0x12
 *   0x082aa632  b #0x82aa47a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d0ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aa340(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082acbd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082afe48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5ae0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5b2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5b6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5c58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5c5e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b613c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d03cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d04f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082aa388(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082aa388;
L082aa388:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r4 + r0;
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r1 = r10 << (0x00000001u & 0xFFu);
    { uint64_t _s = (uint64_t)(r1) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFu;
    r0 = 0x2062u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r8 = r0;
    if (r0 == 0) goto L082aa3be;
L082aa3ac:
    r1 = 0x000000FCu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082acbd0(r0, r1, r2, r3);
    r9 = r0;
    if (r0 != 0) goto L082aa3c2;
L082aa3b8:
    r0 = r8;
L082aa3ba:
    r0 = ext_08309150(r0, r1, r2, r3);
L082aa3be:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082aa492;
L082aa3c2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r3 = r3 + r8;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r0 = *(volatile uint32_t *)((_frame + 960));
    r7 = sh_lsl(r7, 0x00000008u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = (r7 | sh_lsl(r3, 16u));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r7 = (r7 | r3);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7)) = (uint8_t)r10;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r5) - (0x000000EFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000000EFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa630;
L082aa3f6:
    r3 = 0x000FFF00u;
    r0 = r7 - 0x000000FFu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa630;
L082aa402:
    r11 = r11 << (0x00000008u & 0xFFu);
    r11 = (r11 | sh_lsl(r1, 16u));
    r11 = (r11 | r2);
    r2 = r11 - 0x000000FFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa630;
L082aa418:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa630;
L082aa420:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa630;
L082aa428:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa630;
L082aa430:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    r2 = 0x0F9Bu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa630;
L082aa442:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa630;
L082aa450:
    { int64_t _d = (int64_t)(r10) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x0000001Fu)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa630;
L082aa458:
    r1 = r10;
    r0 = r4 + 0x00000012u;
    r0 = ext_082aa340(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L082aa47a;
L082aa466:
    r1 = r0;
    r2 = 0xFFFFu;
    r0 = r5;
    r0 = ext_082b5ae0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L082aa498;
L082aa478:
    r6 = 0x00000007u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082aa47a:
    r0 = *(volatile uint32_t *)((_frame + 964));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 960));
    r0 = r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r6;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = r9;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082aa492:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082aa498:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082afe48(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082aa478;
L082aa4a2:
    { int64_t _d = (int64_t)(r5) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000000FFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082aa570;
L082aa4a6:
    r0 = r6;
    r0 = ext_082b5b2c(r0, r1, r2, r3);
    r3 = r6;
    r5 = r0;
L082aa4b0:
    r0 = r10 - r3;
    r0 = r0 & 0xFFu;
    r0 = ext_082d04f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082aa618;
L082aa4c0:
    r0 = r5;
    r0 = ext_082b5c58(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082aa628;
L082aa4cc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082aa62c;
L082aa4d4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = (r3 & ~0x00000006u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 72)) = r7;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 72)) + 4) = r11;
    r3 = 0x14242404u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r11 = 0x0832E881u;
    r3 = r3 + sh_lsl(r2, 1u);
    { uint64_t _s = (uint64_t)(r4) + (0x00000012u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000012u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1030));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 50)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 45)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 46)) = (uint8_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + -5));
    r3 = 0x000003E8u;
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + -3));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60)) = (uint32_t)r3;
    r7 = r0;
L082aa520:
    r3 = r7 & 0xFFu;
    { int64_t _d = (int64_t)(r10) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r3)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aa5ac;
L082aa526:
    r0 = r5;
    r0 = ext_082b613c(r0, r1, r2, r3);
    if (r0 != 0) goto L082aa53a;
L082aa52e:
    r1 = 0x0832F21Du;
    r0 = 0x0832E881u;
    r2 = 0x18C6u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082aa53a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 80));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x04E2u;
    r1 = r2 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 ? (r1 / r0) : 0;
    { int64_t _d = (int64_t)(r1) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000004Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = 0x000003E8u;
    }
    if ((fC && !fZ)) {
        r2 = r3 * r2;
    }
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829d0ec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082aa604;
L082aa566:
    r0 = r8;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r9;
    goto L082aa3ba;
L082aa570:
    r0 = 0x1424281Cu;
    r5 = (uint32_t)((int32_t)(r5 << 16) >> 16);
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r10 & 0xFFFFu) + (int32_t)r4);
    r5 = sh_lsl(r5, 4u) - r5;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r5 = r0 + sh_lsl(r5, 3u);
    r2 = r4;
    r3 = r6;
L082aa588:
    r1 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082aa4b0;
L082aa58e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 18));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r0 = ext_082b5c5e(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r2 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r3;
    }
    if (!fZ) {
        r0 = r3 + 0x00000001u;
    }
    r3 = r0 & 0xFFu;
    { uint64_t _s = (uint64_t)(r2) + (0x00000009u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000009u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L082aa588;
L082aa5ac:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = r5;
    r0 = ext_082b5c5e(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L082aa5d2;
L082aa5b8:
    r0 = r5;
    r0 = ext_082d03cc(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L082aa5d2;
L082aa5c2:
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r1 = 0x0832F21Du;
    r2 = 0x18BBu;
    r0 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
L082aa5d2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 34)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 26)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 27)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 30)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 31)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = *(volatile uint32_t *)((_frame + 960));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r3 + sh_lsl(r7, 1u);
    { uint64_t _s = (uint64_t)(r4) + (0x00000009u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000009u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint16_t)r2;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082aa520;
L082aa604:
    r2 = *(volatile uint32_t *)((_frame + 968));
    r3 = r9 + 0x00000002u;
    r3 = r3 + r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    goto L082aa47a;
L082aa618:
    r6 = 0x00000009u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082aa61a:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082aa47a;
L082aa620:
    r0 = r5;
    r0 = ext_082b5b6c(r0, r1, r2, r3);
    goto L082aa47a;
L082aa628:
    r6 = 0x0000000Cu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082aa61a;
L082aa62c:
    r6 = 0x00000011u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082aa61a;
L082aa630:
    r6 = 0x00000012u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082aa47a;
    return r0;
}
