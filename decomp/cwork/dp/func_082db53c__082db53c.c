/*
 * func_082db53c — S865 CM4 image, flash 0x082DB53C, 968 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082db53c  push.w {r3, r4, r5, r6, r7, r8, sb, lr}
 *   0x082db540  ldr r5, [pc, #0x2f0]
 *   0x082db542  ldr r6, [pc, #0x2f4]
 *   0x082db544  ldr.w r4, [r5, #0x22c]
 *   0x082db548  ldrb.w r3, [r6, #0x20]
 *   0x082db54c  ldr.w sb, [r4, #4]
 *   0x082db550  ldr r7, [r4, #0xc]
 *   0x082db552  cmp r3, #4
 *   0x082db554  bhi #0x82db5f0
 *   0x082db556  tbh [pc, r3, lsl #1]
 *   0x082db564  movs r2, #6
 *   0x082db566  adds r1, r7, r2
 *   0x082db568  ldr r0, [pc, #0x2d0]
 *   0x082db56a  ldr.w r8, [pc, #0x2dc]
 *   0x082db56e  bl #0x8309de0
 *   0x082db572  mov r1, r7
 *   0x082db574  movs r2, #5
 *   0x082db576  ldr r0, [pc, #0x2c8]
 *   0x082db578  bl #0x8309de0
 *   0x082db57c  ldr r3, [pc, #0x2c4]
 *   0x082db57e  ldrb.w r2, [r7, #0x24]
 *   0x082db582  strb r2, [r3]
 *   0x082db584  bl #0x8309d50
 *   0x082db588  str.w sb, [r8, #0x184]
 *   0x082db58c  add.w r0, r7, #0x48
 *   0x082db590  bl #0x8308be0
 *   0x082db594  ldrb.w r3, [r4, #0x19c]
 *   0x082db598  cbz r3, #0x82db5d2
 *   0x082db59a  ldr r2, [r6, #0x38]
 *   0x082db59c  ldr.w r3, [r8, #0x1b4]
 *   0x082db5a0  bfi r3, r2, #0x10, #0xc
 *   0x082db5a4  str.w r3, [r8, #0x1b4]
 *   0x082db5a8  ldr r3, [r4, #4]
 *   0x082db5aa  ldrb.w r1, [r4, #0x1a0]
 *   0x082db5ae  ldrb r2, [r3, #0xb]
 *   0x082db5b0  bfi r2, r1, #4, #4
 *   0x082db5b4  strb r2, [r3, #0xb]
 *   0x082db5b6  ldr r3, [r4, #4]
 *   0x082db5b8  ldrb.w r1, [r4, #0x1a0]
 *   0x082db5bc  ldrb r2, [r3, #9]
 *   0x082db5be  bfi r2, r1, #4, #4
 *   0x082db5c2  strb r2, [r3, #9]
 *   0x082db5c4  ldr r1, [r4, #4]
 *   0x082db5c6  ldrb.w r0, [r4, #0x19c]
 *   0x082db5ca  movs r3, #3
 *   0x082db5cc  movs r2, #2
 *   0x082db5ce  bl #0x8308ff0
 *   0x082db5d2  ldr r2, [pc, #0x274]
 *   0x082db5d4  movs r3, #0xe3
 *   0x082db5d6  str.w r3, [r2, #0x1a0]
 *   0x082db5da  movs r3, #1
 *   0x082db5dc  strb.w r3, [r2, #0x1a4]
 *   0x082db5e0  movs r2, #6
 *   0x082db5e2  str r2, [r6, #0x1c]
 *   0x082db5e4  ldrb.w r2, [r5, #0x30d]
 *   0x082db5e8  cbz r2, #0x82db5ec
 *   0x082db5ea  movs r3, #2
 *   0x082db5ec  strb.w r3, [r6, #0x20]
 *   0x082db5f0  pop.w {r3, r4, r5, r6, r7, r8, sb, pc}
 *   0x082db5f4  ldrb.w r3, [r4, #0x19c]
 *   0x082db5f8  cbz r3, #0x82db61a
 *   0x082db5fa  ldr r3, [pc, #0x24c]
 *   0x082db5fc  ldr.w r1, [r5, #0x320]
 *   0x082db600  ldr.w r2, [r3, #0x1b4]
 *   0x082db604  bfi r2, r1, #0x10, #0xc
 *   0x082db608  str.w r2, [r3, #0x1b4]
 *   0x082db60c  ldrb.w r0, [r4, #0x19c]
 *   0x082db610  movs r3, #3
 *   0x082db612  movs r2, #0
 *   0x082db614  mov r1, sb
 *   0x082db616  bl #0x8308ff0
 *   0x082db61a  ldr r3, [pc, #0x22c]
 *   0x082db61c  ldrh.w r1, [r3, #0x600]
 *   0x082db620  movs r2, #0
 *   0x082db622  movs r3, #1
 *   0x082db624  uxth r1, r1
 *   0x082db626  mov r0, r4
 *   0x082db628  bl #0x82dabdc
 *   0x082db62c  cbz r0, #0x82db668
 *   0x082db62e  ldrb.w r3, [r5, #0x30d]
 *   0x082db632  and r0, r0, #0x60
 *   0x082db636  orrs.w r7, r3, r0
 *   0x082db63a  bne #0x82db668
 *   0x082db63c  ldr.w r0, [r5, #0x300]
 *   0x082db640  cbz r0, #0x82db64a
 *   0x082db642  bl #0x8309150
 *   0x082db646  str.w r7, [r5, #0x300]
 *   0x082db64a  movs r3, #0
 *   0x082db64c  strb.w r3, [r5, #0x30d]
 *   0x082db650  strb.w r3, [r5, #0x30f]
 *   0x082db654  strb.w r3, [r5, #0x311]
 *   0x082db658  strb.w r3, [r5, #0x304]
 *   0x082db65c  movs r3, #1
 *   0x082db65e  strb.w r3, [r5, #0x30b]
 *   0x082db662  movs r3, #0xff
 *   0x082db664  str r3, [r6, #0x1c]
 *   0x082db666  b #0x82db5f0
 *   0x082db668  bl #0x8309d50
 *   0x082db66c  ldrb.w r3, [r4, #0x19c]
 *   0x082db670  cbz r3, #0x82db69c
 *   0x082db672  ldr r3, [r4, #4]
 *   0x082db674  ldrb.w r1, [r4, #0x19f]
 *   0x082db678  ldrb r2, [r3, #0xb]
 *   0x082db67a  bfi r2, r1, #4, #4
 *   0x082db67e  strb r2, [r3, #0xb]
 *   0x082db680  ldr r3, [r4, #4]
 *   0x082db682  ldrb.w r1, [r4, #0x19f]
 *   0x082db686  ldrb r2, [r3, #9]
 *   0x082db688  bfi r2, r1, #4, #4
 *   0x082db68c  strb r2, [r3, #9]
 *   0x082db68e  ldr r1, [r4, #4]
 *   0x082db690  ldrb.w r0, [r4, #0x19c]
 *   0x082db694  movs r3, #3
 *   0x082db696  movs r2, #2
 *   0x082db698  bl #0x8308ff0
 *   0x082db69c  ldr r3, [pc, #0x1a8]
 *   0x082db69e  movs r2, #0xeb
 *   0x082db6a0  str.w r2, [r3, #0x1a0]
 *   0x082db6a4  movs r2, #1
 *   0x082db6a6  strb.w r2, [r3, #0x1a4]
 *   0x082db6aa  b #0x82db5ea
 *   0x082db6ac  ldrb.w r3, [r4, #0x19c]
 *   0x082db6b0  cbz r3, #0x82db6ee
 *   0x082db6b2  ldr r3, [pc, #0x194]
 *   0x082db6b4  ldr.w r1, [r5, #0x320]
 *   0x082db6b8  ldr.w r2, [r3, #0x1b4]
 *   0x082db6bc  bfi r2, r1, #0x10, #0xc
 *   0x082db6c0  str.w r2, [r3, #0x1b4]
 *   0x082db6c4  ldr r3, [r4, #4]
 *   0x082db6c6  ldrb.w r1, [r4, #0x1a0]
 *   0x082db6ca  ldrb r2, [r3, #0xb]
 *   0x082db6cc  bfi r2, r1, #4, #4
 *   0x082db6d0  strb r2, [r3, #0xb]
 *   0x082db6d2  ldr r3, [r4, #4]
 *   0x082db6d4  ldrb.w r1, [r4, #0x1a0]
 *   0x082db6d8  ldrb r2, [r3, #9]
 *   0x082db6da  bfi r2, r1, #4, #4
 *   0x082db6de  strb r2, [r3, #9]
 *   0x082db6e0  ldr r1, [r4, #4]
 *   0x082db6e2  ldrb.w r0, [r4, #0x19c]
 *   0x082db6e6  movs r3, #3
 *   0x082db6e8  movs r2, #0
 *   0x082db6ea  bl #0x8308ff0
 *   0x082db6ee  ldr r3, [pc, #0x158]
 *   0x082db6f0  ldrh.w r1, [r3, #0x600]
 *   0x082db6f4  movs r3, #0
 *   0x082db6f6  mov r2, r3
 *   0x082db6f8  uxth r1, r1
 *   0x082db6fa  mov r0, r4
 *   0x082db6fc  bl #0x82dabdc
 *   0x082db700  lsls r2, r0, #0x1f
 *   0x082db702  bpl #0x82db722
 *   0x082db704  ldrb.w r4, [r5, #0x30d]
 *   0x082db708  cbnz r4, #0x82db722
 *   0x082db70a  ldr.w r0, [r5, #0x300]
 *   0x082db70e  cbz r0, #0x82db718
 *   0x082db710  bl #0x8309150
 *   0x082db714  str.w r4, [r5, #0x300]
 *   0x082db718  add.w r0, r7, #0x48
 *   0x082db71c  bl #0x8308be0
 *   0x082db720  b #0x82db64a
 *   0x082db722  ldrb.w r3, [r5, #0x30d]
 *   0x082db726  cmp r3, #0
 *   0x082db728  beq #0x82db662
 *   0x082db72a  movs r2, #6
 *   0x082db72c  adds r0, r7, r2
 *   0x082db72e  ldr r1, [pc, #0x11c]
 *   0x082db730  bl #0x8309de0
 *   0x082db734  ldr r1, [pc, #0x118]
 *   0x082db736  movs r2, #5
 *   0x082db738  mov r0, r7
 *   0x082db73a  bl #0x8309de0
 *   0x082db73e  movs r3, #0xd
 *   0x082db740  ldr r2, [pc, #0x110]
 *   0x082db742  strb.w r3, [r7, #0x24]
 *   0x082db746  ldr r7, [pc, #0x110]
 *   0x082db748  movs r3, #0
 *   0x082db74a  strb.w r3, [r7, #0x3c8]
 *   0x082db74e  ldrh r3, [r2]
 *   0x082db750  movs r0, #8
 *   0x082db752  adds r3, #1
 *   0x082db754  strh r3, [r2]
 *   0x082db756  bl #0x830a370
 *   0x082db75a  mov r4, r0
 *   0x082db75c  cbnz r0, #0x82db76a
 *   0x082db75e  ldr r1, [pc, #0xfc]
 *   0x082db760  ldr r0, [pc, #0xfc]
 *   0x082db762  movw r2, #0xa4e
 *   0x082db766  bl #0x8267dd4
 *   0x082db76a  ldrh r0, [r4]
 *   0x082db76c  movs r1, #4
 *   0x082db76e  strb r1, [r0, r4]
 *   0x082db770  adds r3, r0, r4
 *   0x082db772  movs r2, #0
 *   0x082db774  strb r2, [r3, #1]
 *   0x082db776  strb r2, [r3, #3]
 *   0x082db778  strb r2, [r3, #7]
 *   0x082db77a  ldrb r2, [r3, #5]
 *   0x082db77c  strb r1, [r3, #6]
 *   0x082db77e  movs r0, #8
 *   0x082db780  and r2, r2, #0xfc
 *   0x082db784  strb r2, [r3, #5]
 *   0x082db786  strb r0, [r3, #2]
 *   0x082db788  strb r0, [r3, #4]
 *   0x082db78a  ldrb.w r1, [r5, #0x32c]
 *   0x082db78e  and r1, r1, #3
 *   0x082db792  orrs r2, r1
 *   0x082db794  strb r2, [r3, #5]
 *   0x082db796  ldrh r3, [r4, #0x10]
 *   0x082db798  strh r3, [r4, #0xe]
 *   0x082db79a  movs r3, #0x24
 *   0x082db79c  strb r3, [r4, #0xd]
 *   0x082db79e  ldr r3, [pc, #0xa8]
 *   0x082db7a0  ldr r2, [pc, #0xc0]
 *   0x082db7a2  str.w r4, [r7, #0x3c0]
 *   0x082db7a6  str.w r2, [r3, #0x184]
 *   0x082db7aa  movs r2, #0x6f
 *   0x082db7ac  str.w r2, [r3, #0x1a0]
 *   0x082db7b0  movs r2, #1
 *   0x082db7b2  strb.w r2, [r3, #0x1a4]
 *   0x082db7b6  str r4, [r6, #0x24]
 *   0x082db7b8  movs r3, #3
 *   0x082db7ba  b #0x82db5ec
 *   0x082db7bc  ldr r0, [r6, #0x24]
 *   0x082db7be  bl #0x8309150
 *   0x082db7c2  ldr r1, [pc, #0x94]
 *   0x082db7c4  movs r3, #0
 *   0x082db7c6  str.w r3, [r1, #0x3c0]
 *   0x082db7ca  ldrb.w r3, [r4, #0x19c]
 *   0x082db7ce  cbz r3, #0x82db810
 *   0x082db7d0  ldr r3, [pc, #0x74]
 *   0x082db7d2  ldr r0, [r6, #0x38]
 *   0x082db7d4  ldr.w r2, [r3, #0x1b4]
 *   0x082db7d8  bfi r2, r0, #0x10, #0xc
 *   0x082db7dc  str.w r2, [r3, #0x1b4]
 *   0x082db7e0  ldrb.w r2, [r4, #0x1a0]
 *   0x082db7e4  ldrb.w r3, [r1, #0x3c7]
 *   0x082db7e8  bfi r3, r2, #4, #4
 *   0x082db7ec  strb.w r3, [r1, #0x3c7]
 *   0x082db7f0  ldrb.w r2, [r4, #0x1a0]
 *   0x082db7f4  ldrb.w r3, [r1, #0x3c5]
 *   0x082db7f8  bfi r3, r2, #4, #4
 *   0x082db7fc  strb.w r3, [r1, #0x3c5]
 *   0x082db800  ldrb.w r0, [r4, #0x19c]
 *   0x082db804  movs r3, #3
 *   0x082db806  movs r2, #2
 *   0x082db808  add.w r1, r1, #0x3bc
 *   0x082db80c  bl #0x8308ff0
 *   0x082db810  ldr r3, [pc, #0x34]
 *   0x082db812  ldr.w r2, [r3, #0x668]
 *   0x082db816  movw r1, #0x271
 *   0x082db81a  bfi r2, r1, #0, #0xc
 *   0x082db81e  str.w r2, [r3, #0x668]
 *   0x082db822  movs r2, #0xe7
 *   0x082db824  str.w r2, [r3, #0x1a0]
 *   0x082db828  movs r2, #1
 *   0x082db82a  strb.w r2, [r3, #0x1a4]
 *   0x082db82e  movs r3, #4
 *   0x082db830  b #0x82db5ec
 *   0x082db868  ldrb.w r3, [r4, #0x19c]
 *   0x082db86c  cbz r3, #0x82db88e
 *   0x082db86e  ldr r3, [pc, #0x94]
 *   0x082db870  ldr.w r1, [r5, #0x320]
 *   0x082db874  ldr.w r2, [r3, #0x1b4]
 *   0x082db878  bfi r2, r1, #0x10, #0xc
 *   0x082db87c  str.w r2, [r3, #0x1b4]
 *   0x082db880  ldr r1, [r4, #4]
 *   0x082db882  ldrb.w r0, [r4, #0x19c]
 *   0x082db886  movs r3, #3
 *   0x082db888  movs r2, #0
 *   0x082db88a  bl #0x8308ff0
 *   0x082db88e  movs r2, #6
 *   0x082db890  ldr r1, [pc, #0x74]
 *   0x082db892  adds r0, r7, r2
 *   0x082db894  bl #0x8309de0
 *   0x082db898  ldr r1, [pc, #0x70]
 *   0x082db89a  movs r2, #5
 *   0x082db89c  mov r0, r7
 *   0x082db89e  bl #0x8309de0
 *   0x082db8a2  ldr r3, [pc, #0x6c]
 *   0x082db8a4  ldrb r3, [r3]
 *   0x082db8a6  strb.w r3, [r7, #0x24]
 *   0x082db8aa  ldr r3, [pc, #0x58]
 *   0x082db8ac  ldr.w r2, [r3, #0x668]
 *   0x082db8b0  bfc r2, #0, #0xc
 *   0x082db8b4  str.w r2, [r3, #0x668]
 *   0x082db8b8  ldrh.w r2, [r3, #0x600]
 *   0x082db8bc  movw r1, #0x1831
 *   0x082db8c0  tst r1, r2
 *   0x082db8c2  beq #0x82db8fe
 *   0x082db8c4  ldrh.w r3, [r3, #0x610]
 *   0x082db8c8  lsls r3, r3, #0x17
 *   0x082db8ca  bpl #0x82db8fe
 *   0x082db8cc  movs r1, #0
 *   0x082db8ce  ldr.w r3, [r5, #0x22c]
 *   0x082db8d2  strb.w r1, [r5, #0x30d]
 *   0x082db8d6  strb.w r1, [r5, #0x304]
 *   0x082db8da  strb.w r1, [r5, #0x311]
 *   0x082db8de  ldrb r0, [r3]
 *   0x082db8e0  movs r2, #2
 *   0x082db8e2  bl #0x8309d30
 *   0x082db8e6  mov r4, r0
 *   0x082db8e8  cbnz r0, #0x82db8f6
 *   0x082db8ea  ldr r1, [pc, #0x28]
 *   0x082db8ec  ldr r0, [pc, #0x28]
 *   0x082db8ee  movw r2, #0xaa7
 *   0x082db8f2  bl #0x8267dd4
 *   0x082db8f6  movs r1, #0
 *   0x082db8f8  mov r0, r4
 *   0x082db8fa  bl #0x82e5310
 *   0x082db8fe  bl #0x8309650
 *   0x082db902  b #0x82db662
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dabdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e5310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308be0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a370(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082db53c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082db53c;
L082db53c:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x04025B98u;
    r6 = 0x0402445Cu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 32));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082db5f0;
L082db556:
    switch (r3) {
    case 0: goto L082db564;
    case 1: goto L082db5f4;
    case 2: goto L082db6ac;
    case 3: goto L082db7bc;
    case 4: goto L082db868;
    default: return r0; }
L082db564:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x04024486u;
    r8 = 0xB0010000u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r7;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0402448Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x14245C59u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_08309d50(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 388)) = (uint32_t)r9;
    r0 = r7 + 0x00000048u;
    r0 = ext_08308be0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db5d2;
L082db59a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436));
    r3 = (r3 & ~0x0FFF0000u) | ((r2 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db5d2:
    r2 = 0xB0010000u;
    r3 = 0x000000E3u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 416)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 420)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781));
    if (r2 == 0) goto L082db5ec;
L082db5ea:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082db5ec:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 32)) = (uint8_t)r3;
L082db5f0:
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082db5f4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db61a;
L082db5fa:
    r3 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 800));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r1 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db61a:
    r3 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 & 0xFFFFu;
    r0 = r4;
    r0 = ext_082dabdc(r0, r1, r2, r3);
    if (r0 == 0) goto L082db668;
L082db62e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781));
    r0 = (r0 & 0x00000060u);
    r7 = (r3 | r0);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db668;
L082db63c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 768));
    if (r0 == 0) goto L082db64a;
L082db642:
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 768)) = (uint32_t)r7;
L082db64a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 783)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 785)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 772)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 779)) = (uint8_t)r3;
L082db662:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28)) = (uint32_t)r3;
    goto L082db5f0;
L082db668:
    r0 = ext_08309d50(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db69c;
L082db672:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db69c:
    r3 = 0xB0010000u;
    r2 = 0x000000EBu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    goto L082db5ea;
L082db6ac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db6ee;
L082db6b2:
    r3 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 800));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r1 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db6ee:
    r3 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r1 & 0xFFFFu;
    r0 = r4;
    r0 = ext_082dabdc(r0, r1, r2, r3);
    r2 = sh_lsl(r0, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082db722;
L082db704:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781));
    if (r4 != 0) goto L082db722;
L082db70a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 768));
    if (r0 == 0) goto L082db718;
L082db710:
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 768)) = (uint32_t)r4;
L082db718:
    r0 = r7 + 0x00000048u;
    r0 = ext_08308be0(r0, r1, r2, r3);
    goto L082db64a;
L082db722:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db662;
L082db72a:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = 0x14242F09u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x14242F0Fu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x14245C98u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint8_t)r3;
    r7 = 0x04297350u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 968)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r0 = ext_0830a370(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082db76a;
L082db75e:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x0A4Eu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082db76a:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r4)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r0) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r1;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & 0x000000FCu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 812));
    r1 = (r1 & 0x00000003u);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint16_t)r3;
    r3 = 0x00000024u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
    r3 = 0xB0010000u;
    r2 = 0x0429770Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 960)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 388)) = (uint32_t)r2;
    r2 = 0x0000006Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36)) = (uint32_t)r4;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082db5ec;
L082db7bc:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    r0 = ext_08309150(r0, r1, r2, r3);
    r1 = 0x04297350u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db810;
L082db7d0:
    r3 = 0xB0010000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r0 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 967));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 967)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 965));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 965)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x000003BCu;
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db810:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640));
    r1 = 0x0271u;
    r2 = (r2 & ~0x00000FFFu) | ((r1 << 0) & 0x00000FFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640)) = (uint32_t)r2;
    r2 = 0x000000E7u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082db5ec;
L082db868:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db88e;
L082db86e:
    r3 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 800));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r1 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db88e:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x04024486u;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x0402448Cu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x14245C59u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint8_t)r3;
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640));
    r2 &= ~0x00000FFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r1 = 0x1831u;
    _res = (r1 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db8fe;
L082db8c4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1552));
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082db8fe;
L082db8cc:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 772)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 785)) = (uint8_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309d30(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082db8f6;
L082db8ea:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x0AA7u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082db8f6:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082e5310(r0, r1, r2, r3);
L082db8fe:
    r0 = ext_08309650(r0, r1, r2, r3);
    goto L082db662;
    return r0;
}
