/*
 * boot_080032fc — boot region, flash 0x080032FC, entry of shared-body
 * unit span [0x080032FC, 0x08003720).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080032fc  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08003300  ldrb.w lr, [r0, #2]
 *   0x08003304  ldr.w sb, [r0, #0x28]
 *   0x08003308  ldr.w ip, [r0, #0x40]
 *   0x0800330c  ldr r6, [r0, #0xc]
 *   0x0800330e  ldr r7, [r2]
 *   0x08003310  mov.w r4, #-1
 *   0x08003314  lsl.w r4, r4, lr
 *   0x08003318  bic.w r4, sb, r4
 *   0x0800331c  ldrd r5, r3, [r0, #0x20]
 *   0x08003320  lsl.w lr, r4, #4
 *   0x08003324  add.w r4, ip, r4, lsl #4
 *   0x08003328  add.w r4, r4, #-0x80000000
 *   0x0800332c  sub.w r4, r4, #0x100
 *   0x08003330  cmp.w r5, #0x1000000
 *   0x08003334  ldrh.w sl, [r6, r4, lsl #1]
 *   0x08003338  lsl.w r8, r4, #1
 *   0x0800333c  bhs #0x800334e
 *   0x0800333e  cmp r7, r1
 *   0x08003340  bls.w #0x800371c
 *   0x08003344  ldrb r4, [r1], #1
 *   0x08003348  lsls r5, r5, #8
 *   0x0800334a  orr.w r3, r4, r3, lsl #8
 *   0x0800334e  lsrs r4, r5, #0xb
 *   0x08003350  mul r4, sl, r4
 *   0x08003354  cmp r3, r4
 *   0x08003356  bhs.w #0x8003466
 *   0x0800335a  ldr r5, [r0, #0x2c]
 *   0x0800335c  orrs.w r5, sb, r5
 *   0x08003360  add.w r6, r6, #0x280
 *   0x08003364  beq #0x80033a0
 *   0x08003366  ldrb.w r8, [r0, #1]
 *   0x0800336a  ldrb.w lr, [r0]
 *   0x0800336e  mov.w r5, #-1
 *   0x08003372  lsl.w r5, r5, r8
 *   0x08003376  bic.w sb, sb, r5
 *   0x0800337a  ldr r5, [r0, #0x18]
 *   0x0800337c  ldr.w r8, [r0, #0x10]
 *   0x08003380  lsl.w sb, sb, lr
 *   0x08003384  cbnz r5, #0x8003388
 *   0x08003386  ldr r5, [r0, #0x14]
 *   0x08003388  subs r5, #1
 *   0x0800338a  rsb.w lr, lr, #8
 *   0x0800338e  ldrb.w r5, [r8, r5]
 *   0x08003392  lsr.w r5, r5, lr
 *   0x08003396  add sb, r5
 *   0x08003398  mov.w r5, #0x600
 *   0x0800339c  mla r6, r5, sb, r6
 *   0x080033a0  cmp.w ip, #6
 *   0x080033a4  bhi #0x80033f0
 *   0x080033a6  movs r0, #1
 *   0x080033a8  lsls r0, r0, #1
 *   0x080033aa  cmp.w r4, #0x1000000
 *   0x080033ae  ldrh r5, [r6, r0]
 *   0x080033b0  bhs #0x80033c2
 *   0x080033b2  cmp r1, r7
 *   0x080033b4  bhs.w #0x800371c
 *   0x080033b8  ldrb ip, [r1], #1
 *   0x080033bc  lsls r4, r4, #8
 *   0x080033be  orr.w r3, ip, r3, lsl #8
 *   0x080033c2  lsr.w ip, r4, #0xb
 *   0x080033c6  mul r5, r5, ip
 *   0x080033ca  cmp r3, r5
 *   0x080033cc  ittte hs
 *   0x080033ce  adds r0, #1
 *   0x080033d0  subs r4, r4, r5
 *   0x080033d2  subs r3, r3, r5
 *   0x080033d4  mov r4, r5
 *   0x080033d6  cmp r0, #0xff
 *   0x080033d8  bls #0x80033a8
 *   0x080033da  movs r0, #1
 *   0x080033dc  cmp.w r4, #0x1000000
 *   0x080033e0  bhs #0x80033ea
 *   0x080033e2  cmp r1, r7
 *   0x080033e4  bhs.w #0x800371c
 *   0x080033e8  adds r1, #1
 *   0x080033ea  str r1, [r2]
 *   0x080033ec  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x080033f0  ldr.w ip, [r0, #0x30]
 *   0x080033f4  ldr.w lr, [r0, #0x18]
 *   0x080033f8  ldr r5, [r0, #0x10]
 *   0x080033fa  sub.w r8, lr, ip
 *   0x080033fe  cmp lr, ip
 *   0x08003400  ite lo
 *   0x08003402  ldr.w ip, [r0, #0x14]
 *   0x08003406  mov.w ip, #0
 *   0x0800340a  add.w r0, r5, r8
 *   0x0800340e  movs r5, #1
 *   0x08003410  ldrb.w lr, [r0, ip]
 *   0x08003414  mov.w ip, #0x100
 *   0x08003418  lsl.w lr, lr, #1
 *   0x0800341c  and.w r8, ip, lr
 *   0x08003420  add.w r0, ip, r5
 *   0x08003424  add r0, r8
 *   0x08003426  cmp.w r4, #0x1000000
 *   0x0800342a  ldrh.w r0, [r6, r0, lsl #1]
 *   0x0800342e  bhs #0x8003440
 *   0x08003430  cmp r1, r7
 *   0x08003432  bhs.w #0x800371c
 *   0x08003436  ldrb sb, [r1], #1
 *   0x0800343a  lsls r4, r4, #8
 *   0x0800343c  orr.w r3, sb, r3, lsl #8
 *   0x08003440  lsr.w sb, r4, #0xb
 *   0x08003444  mul r0, r0, sb
 *   0x08003448  cmp r3, r0
 *   0x0800344a  lsl.w r5, r5, #1
 *   0x0800344e  iteet hs
 *   0x08003450  adds r5, #1
 *   0x08003452  eor.w ip, ip, r8
 *   0x08003456  mov r4, r0
 *   0x08003458  subs r4, r4, r0
 *   0x0800345a  itt hs
 *   0x0800345c  subs r3, r3, r0
 *   0x0800345e  mov ip, r8
 *   0x08003460  cmp r5, #0xff
 *   0x08003462  bls #0x8003418
 *   0x08003464  b #0x80033da
 *   0x08003466  subs r0, r5, r4
 *   0x08003468  add.w ip, ip, #0x10
 *   0x0800346c  cmp.w r0, #0x1000000
 *   0x08003470  sub.w r3, r3, r4
 *   0x08003474  lsl.w r4, ip, #1
 *   0x08003478  ldrh.w ip, [r6, ip, lsl #1]
 *   0x0800347c  bhs #0x800348e
 *   0x0800347e  cmp r1, r7
 *   0x08003480  bhs.w #0x800371c
 *   0x08003484  ldrb r5, [r1], #1
 *   0x08003488  lsls r0, r0, #8
 *   0x0800348a  orr.w r3, r5, r3, lsl #8
 *   0x0800348e  lsrs r5, r0, #0xb
 *   0x08003490  mul r5, ip, r5
 *   0x08003494  cmp r3, r5
 *   0x08003496  bhs.w #0x80035ec
 *   0x0800349a  sub.w ip, r6, #0x600
 *   0x0800349e  movs r0, #2
 *   0x080034a0  mov.w sb, #0
 *   0x080034a4  cmp.w r5, #0x1000000
 *   0x080034a8  ldrh.w r8, [ip]
 *   0x080034ac  bhs #0x80034be
 *   0x080034ae  cmp r1, r7
 *   0x080034b0  bhs.w #0x800371c
 *   0x080034b4  ldrb r4, [r1], #1
 *   0x080034b8  lsls r5, r5, #8
 *   0x080034ba  orr.w r3, r4, r3, lsl #8
 *   0x080034be  lsrs r4, r5, #0xb
 *   0x080034c0  mul r4, r8, r4
 *   0x080034c4  cmp r3, r4
 *   0x080034c6  bhs.w #0x80036a2
 *   0x080034ca  add.w lr, ip, lr, lsl #1
 *   0x080034ce  movs r5, #0
 *   0x080034d0  mov.w sl, #8
 *   0x080034d4  mov.w r8, #1
 *   0x080034d8  lsl.w r8, r8, #1
 *   0x080034dc  cmp.w r4, #0x1000000
 *   0x080034e0  ldrh.w ip, [lr, r8]
 *   0x080034e4  bhs #0x80034f6
 *   0x080034e6  cmp r1, r7
 *   0x080034e8  bhs.w #0x800371c
 *   0x080034ec  ldrb fp, [r1], #1
 *   0x080034f0  lsls r4, r4, #8
 *   0x080034f2  orr.w r3, fp, r3, lsl #8
 *   0x080034f6  lsr.w fp, r4, #0xb
 *   0x080034fa  mul ip, ip, fp
 *   0x080034fe  cmp r3, ip
 *   0x08003500  ittte hs
 *   0x08003502  add.w r8, r8, #1
 *   0x08003506  sub.w r4, r4, ip
 *   0x0800350a  sub.w r3, r3, ip
 *   0x0800350e  mov r4, ip
 *   0x08003510  cmp r8, sl
 *   0x08003512  blo #0x80034d8
 *   0x08003514  cmp.w sb, #3
 *   0x08003518  bhi.w #0x80033dc
 *   0x0800351c  sub.w r5, r5, sl
 *   0x08003520  add r5, r8
 *   0x08003522  cmp r5, #2
 *   0x08003524  itte ls
 *   0x08003526  adds r5, #1
 *   0x08003528  lsls r5, r5, #7
 *   0x0800352a  mov.w r5, #0x200
 *   0x0800352e  mov.w lr, #1
 *   0x08003532  lsl.w lr, lr, #1
 *   0x08003536  add.w ip, r6, lr
 *   0x0800353a  cmp.w r4, #0x1000000
 *   0x0800353e  ldrh.w ip, [ip, r5]
 *   0x08003542  bhs #0x8003554
 *   0x08003544  cmp r1, r7
 *   0x08003546  bhs.w #0x800371c
 *   0x0800354a  ldrb r8, [r1], #1
 *   0x0800354e  lsls r4, r4, #8
 *   0x08003550  orr.w r3, r8, r3, lsl #8
 *   0x08003554  lsr.w r8, r4, #0xb
 *   0x08003558  mul ip, ip, r8
 *   0x0800355c  cmp r3, ip
 *   0x0800355e  ittte hs
 *   0x08003560  add.w lr, lr, #1
 *   0x08003564  sub.w r4, r4, ip
 *   0x08003568  sub.w r3, r3, ip
 *   0x0800356c  mov r4, ip
 *   0x0800356e  cmp.w lr, #0x3f
 *   0x08003572  bls #0x8003532
 *   0x08003574  sub.w r5, lr, #0x40
 *   0x08003578  cmp r5, #3
 *   0x0800357a  bls.w #0x80033dc
 *   0x0800357e  cmp r5, #0xd
 *   0x08003580  lsr.w ip, r5, #1
 *   0x08003584  bhi.w #0x80036e6
 *   0x08003588  and r5, r5, #1
 *   0x0800358c  add.w ip, ip, #-1
 *   0x08003590  orr r5, r5, #2
 *   0x08003594  lsl.w r5, r5, ip
 *   0x08003598  add.w r5, r5, #-0x80000000
 *   0x0800359c  sub.w r5, r5, #0x680
 *   0x080035a0  add.w r6, r6, r5, lsl #1
 *   0x080035a4  mov.w r8, #1
 *   0x080035a8  mov lr, r8
 *   0x080035aa  cmp.w r4, #0x1000000
 *   0x080035ae  ldrh.w r5, [r6, lr, lsl #1]
 *   0x080035b2  bhs #0x80035c4
 *   0x080035b4  cmp r1, r7
 *   0x080035b6  bhs.w #0x800371c
 *   0x080035ba  ldrb sb, [r1], #1
 *   0x080035be  lsls r4, r4, #8
 *   0x080035c0  orr.w r3, sb, r3, lsl #8
 *   0x080035c4  lsr.w sb, r4, #0xb
 *   0x080035c8  mul r5, r5, sb
 *   0x080035cc  cmp r3, r5
 *   0x080035ce  lsl.w sb, r8, #1
 *   0x080035d2  ittee lo
 *   0x080035d4  add lr, r8
 *   0x080035d6  mov r4, r5
 *   0x080035d8  subs r4, r4, r5
 *   0x080035da  subs r3, r3, r5
 *   0x080035dc  it hs
 *   0x080035de  add lr, sb
 *   0x080035e0  subs.w ip, ip, #1
 *   0x080035e4  beq.w #0x80033dc
 *   0x080035e8  mov r8, sb
 *   0x080035ea  b #0x80035aa
 *   0x080035ec  subs r0, r0, r5
 *   0x080035ee  add r4, r6
 *   0x080035f0  cmp.w r0, #0x1000000
 *   0x080035f4  ldrh.w ip, [r4, #0x18]
 *   0x080035f8  sub.w r3, r3, r5
 *   0x080035fc  bhs #0x800360e
 *   0x080035fe  cmp r1, r7
 *   0x08003600  bhs.w #0x800371c
 *   0x08003604  ldrb r5, [r1], #1
 *   0x08003608  lsls r0, r0, #8
 *   0x0800360a  orr.w r3, r5, r3, lsl #8
 *   0x0800360e  lsrs r5, r0, #0xb
 *   0x08003610  mul r5, ip, r5
 *   0x08003614  cmp r3, r5
 *   0x08003616  bhs #0x800364e
 *   0x08003618  add r8, r6
 *   0x0800361a  sub.w r8, r8, #0xa00
 *   0x0800361e  cmp.w r5, #0x1000000
 *   0x08003622  ldrh.w r4, [r8]
 *   0x08003626  bhs #0x8003636
 *   0x08003628  cmp r1, r7
 *   0x0800362a  bhs #0x800371c
 *   0x0800362c  ldrb r0, [r1], #1
 *   0x08003630  lsls r5, r5, #8
 *   0x08003632  orr.w r3, r0, r3, lsl #8
 *   0x08003636  lsrs r0, r5, #0xb
 *   0x08003638  muls r4, r0, r4
 *   0x0800363a  cmp r3, r4
 *   0x0800363c  blo #0x8003718
 *   0x0800363e  subs r5, r5, r4
 *   0x08003640  subs r3, r3, r4
 *   0x08003642  sub.w ip, r6, #0xa00
 *   0x08003646  movs r0, #3
 *   0x08003648  mov.w sb, #0xc
 *   0x0800364c  b #0x80034a4
 *   0x0800364e  subs r0, r0, r5
 *   0x08003650  cmp.w r0, #0x1000000
 *   0x08003654  ldrh.w ip, [r4, #0x30]
 *   0x08003658  sub.w r3, r3, r5
 *   0x0800365c  bhs #0x800366c
 *   0x0800365e  cmp r1, r7
 *   0x08003660  bhs #0x800371c
 *   0x08003662  ldrb r5, [r1], #1
 *   0x08003666  lsls r0, r0, #8
 *   0x08003668  orr.w r3, r5, r3, lsl #8
 *   0x0800366c  lsrs r5, r0, #0xb
 *   0x0800366e  mul r5, ip, r5
 *   0x08003672  cmp r3, r5
 *   0x08003674  blo #0x8003642
 *   0x08003676  subs r0, r0, r5
 *   0x08003678  cmp.w r0, #0x1000000
 *   0x0800367c  sub.w r3, r3, r5
 *   0x08003680  ldrh.w r5, [r4, #0x48]
 *   0x08003684  bhs #0x8003694
 *   0x08003686  cmp r1, r7
 *   0x08003688  bhs #0x800371c
 *   0x0800368a  ldrb r4, [r1], #1
 *   0x0800368e  lsls r0, r0, #8
 *   0x08003690  orr.w r3, r4, r3, lsl #8
 *   0x08003694  lsrs r4, r0, #0xb
 *   0x08003696  muls r5, r4, r5
 *   0x08003698  cmp r3, r5
 *   0x0800369a  itt hs
 *   0x0800369c  subs r3, r3, r5
 *   0x0800369e  subs r5, r0, r5
 *   0x080036a0  b #0x8003642
 *   0x080036a2  subs r5, r5, r4
 *   0x080036a4  cmp.w r5, #0x1000000
 *   0x080036a8  ldrh.w r8, [ip, #0x10]
 *   0x080036ac  sub.w r3, r3, r4
 *   0x080036b0  bhs #0x80036c0
 *   0x080036b2  cmp r1, r7
 *   0x080036b4  bhs #0x800371c
 *   0x080036b6  ldrb r4, [r1], #1
 *   0x080036ba  lsls r5, r5, #8
 *   0x080036bc  orr.w r3, r4, r3, lsl #8
 *   0x080036c0  lsrs r4, r5, #0xb
 *   0x080036c2  mul r4, r8, r4
 *   0x080036c6  cmp r3, r4
 *   0x080036c8  bhs #0x80036d6
 *   0x080036ca  add.w lr, lr, #8
 *   0x080036ce  add.w lr, ip, lr, lsl #1
 *   0x080036d2  movs r5, #8
 *   0x080036d4  b #0x80034d0
 *   0x080036d6  subs r3, r3, r4
 *   0x080036d8  add.w lr, ip, #0x200
 *   0x080036dc  subs r4, r5, r4
 *   0x080036de  mov.w sl, #0x100
 *   0x080036e2  movs r5, #0x10
 *   0x080036e4  b #0x80034d4
 *   0x080036e6  sub.w ip, ip, #5
 *   0x080036ea  cmp.w r4, #0x1000000
 *   0x080036ee  bhs #0x80036fe
 *   0x080036f0  cmp r1, r7
 *   0x080036f2  bhs #0x800371c
 *   0x080036f4  ldrb r5, [r1], #1
 *   0x080036f8  lsls r4, r4, #8
 *   0x080036fa  orr.w r3, r5, r3, lsl #8
 *   0x080036fe  lsrs r4, r4, #1
 *   0x08003700  subs r5, r3, r4
 *   0x08003702  lsrs r5, r5, #0x1f
 *   0x08003704  subs r5, #1
 *   0x08003706  ands r5, r4
 *   0x08003708  subs.w ip, ip, #1
 *   0x0800370c  sub.w r3, r3, r5
 *   0x08003710  bne #0x80036ea
 *   0x08003712  mov.w ip, #4
 *   0x08003716  b #0x80035a4
 *   0x08003718  movs r0, #3
 *   0x0800371a  b #0x80033dc
 *   0x0800371c  movs r0, #0
 *   0x0800371e  b #0x80033ec
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>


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
__attribute__((section(".text.func_080032fc"), used))
uint32_t boot_080032fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080032fc;
L080032fc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 40));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 64));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r4 = 0xFFFFFFFFu;
    r4 = r4 << (lr_ & 0xFFu);
    r4 = (r9 & ~r4);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 32)) + 4);
    lr_ = r4 << (0x00000004u & 0xFFu);
    r4 = r12 + sh_lsl(r4, 4u);
    r4 = r4 + 0x80000000u;
    r4 = r4 - 0x00000100u;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + (r4 << 1)));
    r8 = r4 << (0x00000001u & 0xFFu);
    if (fC) goto L0800334e;
L0800333e:
    { int64_t _d = (int64_t)(r7) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r1)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800371c;
L08003344:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r5 = sh_lsl(r5, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r4 | sh_lsl(r3, 8u));
L0800334e:
    r4 = sh_lsr(r5, 0x0000000Bu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r10 * r4;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08003466;
L0800335a:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    r5 = (r9 | r5);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 + 0x00000280u;
    if (fZ) goto L080033a0;
L08003366:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = 0xFFFFFFFFu;
    r5 = r5 << (r8 & 0xFFu);
    r9 = (r9 & ~r5);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r9 = r9 << (lr_ & 0xFFu);
    if (r5 != 0) goto L08003388;
L08003386:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
L08003388:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    lr_ = 0x00000008u - lr_;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r5));
    r5 = r5 >> (lr_ & 0xFFu);
    r9 = r9 + r5;
    r5 = 0x00000600u;
    r6 = r5 * r9 + r6;
L080033a0:
    { int64_t _d = (int64_t)(r12) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000006u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L080033f0;
L080033a6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080033a8:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r4) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x01000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + r0));
    if (fC) goto L080033c2;
L080033b2:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L080033b8:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r4 = sh_lsl(r4, 0x00000008u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r12 | sh_lsl(r3, 8u));
L080033c2:
    r12 = r4 >> (0x0000000Bu & 0xFFu);
    r5 = r5 * r12;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = r0 + 0x00000001u;
    }
    if (fC) {
        r4 = r4 - r5;
    }
    if (fC) {
        r3 = r3 - r5;
    }
    if (!fC) {
        r4 = r5;
    }
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080033a8;
L080033da:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080033dc:
    { int64_t _d = (int64_t)(r4) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x01000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080033ea;
L080033e2:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L080033e8:
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L080033ea:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
L080033ec:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L080033f0:
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 48));
    lr_ = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r8 = lr_ - r12;
    { int64_t _d = (int64_t)(lr_) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r12)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    }
    if (fC) {
        r12 = 0x00000000u;
    }
    r0 = r5 + r8;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r12));
    r12 = 0x00000100u;
L08003418:
    lr_ = lr_ << (0x00000001u & 0xFFu);
    r8 = (r12 & lr_);
    r0 = r12 + r5;
    r0 = r0 + r8;
    { int64_t _d = (int64_t)(r4) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x01000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + (r0 << 1)));
    if (fC) goto L08003440;
L08003430:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L08003436:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r4 = sh_lsl(r4, 0x00000008u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r9 | sh_lsl(r3, 8u));
L08003440:
    r9 = r4 >> (0x0000000Bu & 0xFFu);
    r0 = r0 * r9;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 << (0x00000001u & 0xFFu);
    /* iteet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r5 = r5 + 0x00000001u;
    }
    if (!fC) {
        r12 = (r12 ^ r8);
    }
    if (!fC) {
        r4 = r0;
    }
    if (fC) {
        r4 = r4 - r0;
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = r3 - r0;
    }
    if (fC) {
        r12 = r8;
    }
    { int64_t _d = (int64_t)(r5) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000000FFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003418;
L08003464:
    goto L080033da;
L08003466:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r12 = r12 + 0x00000010u;
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 - r4;
    r4 = r12 << (0x00000001u & 0xFFu);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + (r12 << 1)));
    if (fC) goto L0800348e;
L0800347e:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L08003484:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r0 = sh_lsl(r0, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r5 | sh_lsl(r3, 8u));
L0800348e:
    r5 = sh_lsr(r0, 0x0000000Bu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r12 * r5;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080035ec;
L0800349a:
    r12 = r6 - 0x00000600u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000000u;
L080034a4:
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12));
    if (fC) goto L080034be;
L080034ae:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L080034b4:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r5 = sh_lsl(r5, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r4 | sh_lsl(r3, 8u));
L080034be:
    r4 = sh_lsr(r5, 0x0000000Bu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r8 * r4;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080036a2;
L080034ca:
    lr_ = r12 + sh_lsl(lr_, 1u);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080034d0:
    r10 = 0x00000008u;
L080034d4:
    r8 = 0x00000001u;
L080034d8:
    r8 = r8 << (0x00000001u & 0xFFu);
    { int64_t _d = (int64_t)(r4) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x01000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)lr_ + r8));
    if (fC) goto L080034f6;
L080034e6:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L080034ec:
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r4 = sh_lsl(r4, 0x00000008u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r11 | sh_lsl(r3, 8u));
L080034f6:
    r11 = r4 >> (0x0000000Bu & 0xFFu);
    r12 = r12 * r11;
    { int64_t _d = (int64_t)(r3) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r12)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r8 = r8 + 0x00000001u;
    }
    if (fC) {
        r4 = r4 - r12;
    }
    if (fC) {
        r3 = r3 - r12;
    }
    if (!fC) {
        r4 = r12;
    }
    { int64_t _d = (int64_t)(r8) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r10)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L080034d8;
L08003514:
    { int64_t _d = (int64_t)(r9) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000003u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L080033dc;
L0800351c:
    r5 = r5 - r10;
    r5 = r5 + r8;
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r5 = r5 + 0x00000001u;
    }
    if ((!fC || fZ)) {
        r5 = r5 << (0x00000007u & 0xFFu);
    }
    if ((fC && !fZ)) {
        r5 = 0x00000200u;
    }
    lr_ = 0x00000001u;
L08003532:
    lr_ = lr_ << (0x00000001u & 0xFFu);
    r12 = r6 + lr_;
    { int64_t _d = (int64_t)(r4) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x01000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + r5));
    if (fC) goto L08003554;
L08003544:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L0800354a:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r4 = sh_lsl(r4, 0x00000008u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r8 | sh_lsl(r3, 8u));
L08003554:
    r8 = r4 >> (0x0000000Bu & 0xFFu);
    r12 = r12 * r8;
    { int64_t _d = (int64_t)(r3) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r12)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        lr_ = lr_ + 0x00000001u;
    }
    if (fC) {
        r4 = r4 - r12;
    }
    if (fC) {
        r3 = r3 - r12;
    }
    if (!fC) {
        r4 = r12;
    }
    { int64_t _d = (int64_t)(lr_) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (0x0000003Fu)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003532;
L08003574:
    r5 = lr_ - 0x00000040u;
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080033dc;
L0800357e:
    { int64_t _d = (int64_t)(r5) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Du)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r5 >> (0x00000001u & 0xFFu);
    if ((fC && !fZ)) goto L080036e6;
L08003588:
    r5 = (r5 & 0x00000001u);
    r12 = r12 + 0xFFFFFFFFu;
    r5 = (r5 | 0x00000002u);
    r5 = r5 << (r12 & 0xFFu);
    r5 = r5 + 0x80000000u;
    r5 = r5 - 0x00000680u;
    r6 = r6 + sh_lsl(r5, 1u);
L080035a4:
    r8 = 0x00000001u;
    lr_ = r8;
L080035aa:
    { int64_t _d = (int64_t)(r4) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x01000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + (lr_ << 1)));
    if (fC) goto L080035c4;
L080035b4:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L080035ba:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r4 = sh_lsl(r4, 0x00000008u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r9 | sh_lsl(r3, 8u));
L080035c4:
    r9 = r4 >> (0x0000000Bu & 0xFFu);
    r5 = r5 * r9;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r8 << (0x00000001u & 0xFFu);
    /* ittee: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        lr_ = lr_ + r8;
    }
    if (!fC) {
        r4 = r5;
    }
    if (fC) {
        r4 = r4 - r5;
    }
    if (fC) {
        r3 = r3 - r5;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        lr_ = lr_ + r9;
    }
    { int64_t _d = (int64_t)(r12) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000001u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    if (fZ) goto L080033dc;
L080035e8:
    r8 = r9;
    goto L080035aa;
L080035ec:
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r4 + r6;
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = r3 - r5;
    if (fC) goto L0800360e;
L080035fe:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L08003604:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r0 = sh_lsl(r0, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r5 | sh_lsl(r3, 8u));
L0800360e:
    r5 = sh_lsr(r0, 0x0000000Bu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r12 * r5;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800364e;
L08003618:
    r8 = r8 + r6;
    r8 = r8 - 0x00000A00u;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8));
    if (fC) goto L08003636;
L08003628:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L0800362c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r5 = sh_lsl(r5, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r0 | sh_lsl(r3, 8u));
L08003636:
    r0 = sh_lsr(r5, 0x0000000Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r0 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08003718;
L0800363e:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L08003642:
    r12 = r6 - 0x00000A00u;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x0000000Cu;
    goto L080034a4;
L0800364e:
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = r3 - r5;
    if (fC) goto L0800366c;
L0800365e:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L08003662:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r0 = sh_lsl(r0, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r5 | sh_lsl(r3, 8u));
L0800366c:
    r5 = sh_lsr(r0, 0x0000000Bu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r12 * r5;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08003642;
L08003676:
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 - r5;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    if (fC) goto L08003694;
L08003686:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L0800368a:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r0 = sh_lsl(r0, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r4 | sh_lsl(r3, 8u));
L08003694:
    r4 = sh_lsr(r0, 0x0000000Bu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r4 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = r3 - r5;
    }
    if (fC) {
        r5 = r0 - r5;
    }
    goto L08003642;
L080036a2:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 16));
    r3 = r3 - r4;
    if (fC) goto L080036c0;
L080036b2:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L080036b6:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r5 = sh_lsl(r5, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r4 | sh_lsl(r3, 8u));
L080036c0:
    r4 = sh_lsr(r5, 0x0000000Bu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r8 * r4;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080036d6;
L080036ca:
    lr_ = lr_ + 0x00000008u;
    lr_ = r12 + sh_lsl(lr_, 1u);
    r5 = 0x00000008u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080034d0;
L080036d6:
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    lr_ = r12 + 0x00000200u;
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r10 = 0x00000100u;
    r5 = 0x00000010u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080034d4;
L080036e6:
    r12 = r12 - 0x00000005u;
L080036ea:
    { int64_t _d = (int64_t)(r4) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x01000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080036fe;
L080036f0:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800371c;
L080036f4:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    r4 = sh_lsl(r4, 0x00000008u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r5 | sh_lsl(r3, 8u));
L080036fe:
    r4 = sh_lsr(r4, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = sh_lsr(r5, 0x0000001Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & r4);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r12) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000001u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    r3 = r3 - r5;
    if (!fZ) goto L080036ea;
L08003712:
    r12 = 0x00000004u;
    goto L080035a4;
L08003718:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080033dc;
L0800371c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080033ec;
    return r0;
}
