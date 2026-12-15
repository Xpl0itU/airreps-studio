/*
 * func_081d235c — S865 CM4 image, flash 0x081D235C, 822 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081d235c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081d2360  sub sp, #0x44
 *   0x081d2362  bl #0x81d1498
 *   0x081d2366  mov r4, r0
 *   0x081d2368  bl #0x81d134c
 *   0x081d236c  orrs r0, r4
 *   0x081d236e  tst.w r0, #0xff
 *   0x081d2372  bne #0x81d238c
 *   0x081d2374  bl #0x81d341c
 *   0x081d2378  mov r4, r0
 *   0x081d237a  cbnz r0, #0x81d238c
 *   0x081d237c  mov r2, r0
 *   0x081d237e  ldr r1, [pc, #0x314]
 *   0x081d2380  ldr r0, [pc, #0x314]
 *   0x081d2382  bl #0x8309260
 *   0x081d2386  mov r0, r4
 *   0x081d2388  bl #0x81d20bc
 *   0x081d238c  movs r3, #1
 *   0x081d238e  mov r1, r3
 *   0x081d2390  movs r2, #2
 *   0x081d2392  movs r0, #0x94
 *   0x081d2394  bl #0x81d1588
 *   0x081d2398  movs r3, #1
 *   0x081d239a  mov r1, r3
 *   0x081d239c  movs r2, #3
 *   0x081d239e  movs r0, #0x94
 *   0x081d23a0  bl #0x81d1588
 *   0x081d23a4  movs r3, #0x1f
 *   0x081d23a6  mov r1, r3
 *   0x081d23a8  movs r2, #3
 *   0x081d23aa  movs r0, #0x82
 *   0x081d23ac  bl #0x81d1588
 *   0x081d23b0  movs r3, #0
 *   0x081d23b2  movs r2, #0xc
 *   0x081d23b4  movs r1, #7
 *   0x081d23b6  movs r0, #4
 *   0x081d23b8  bl #0x81d1588
 *   0x081d23bc  movs r3, #1
 *   0x081d23be  mov r2, r3
 *   0x081d23c0  mov r1, r3
 *   0x081d23c2  movs r0, #0x9e
 *   0x081d23c4  bl #0x81d1588
 *   0x081d23c8  movs r3, #1
 *   0x081d23ca  mov r1, r3
 *   0x081d23cc  movs r2, #0
 *   0x081d23ce  movs r0, #0x9e
 *   0x081d23d0  bl #0x81d1588
 *   0x081d23d4  movs r3, #0
 *   0x081d23d6  movs r2, #7
 *   0x081d23d8  movs r1, #1
 *   0x081d23da  mov.w r0, #0x328
 *   0x081d23de  bl #0x81d1588
 *   0x081d23e2  movs r3, #0
 *   0x081d23e4  mov r2, r3
 *   0x081d23e6  movs r1, #1
 *   0x081d23e8  mov.w r0, #0x32c
 *   0x081d23ec  bl #0x81d1588
 *   0x081d23f0  movs r2, #1
 *   0x081d23f2  mov r1, r2
 *   0x081d23f4  movs r3, #0
 *   0x081d23f6  mov.w r0, #0x32c
 *   0x081d23fa  bl #0x81d1588
 *   0x081d23fe  movs r3, #3
 *   0x081d2400  movs r2, #0
 *   0x081d2402  movs r1, #7
 *   0x081d2404  mov.w r0, #0x10c
 *   0x081d2408  bl #0x81d1588
 *   0x081d240c  movs r3, #0
 *   0x081d240e  mov r2, r3
 *   0x081d2410  movs r1, #7
 *   0x081d2412  mov.w r0, #0x11c
 *   0x081d2416  bl #0x81d1588
 *   0x081d241a  movs r3, #0x1f
 *   0x081d241c  mov r1, r3
 *   0x081d241e  movs r2, #3
 *   0x081d2420  mov.w r0, #0x116
 *   0x081d2424  bl #0x81d1588
 *   0x081d2428  movs r3, #6
 *   0x081d242a  movs r2, #0
 *   0x081d242c  movs r1, #7
 *   0x081d242e  movs r0, #0xa0
 *   0x081d2430  bl #0x81d1588
 *   0x081d2434  movs r3, #0x11
 *   0x081d2436  movs r2, #8
 *   0x081d2438  movs r1, #0xff
 *   0x081d243a  movs r0, #0x14
 *   0x081d243c  bl #0x81d1588
 *   0x081d2440  movs r3, #0xd
 *   0x081d2442  movs r2, #7
 *   0x081d2444  movs r1, #0xf
 *   0x081d2446  mov.w r0, #0x11c
 *   0x081d244a  bl #0x81d1588
 *   0x081d244e  movs r3, #0
 *   0x081d2450  movs r2, #5
 *   0x081d2452  movs r1, #1
 *   0x081d2454  mov.w r0, #0x19c
 *   0x081d2458  bl #0x81d1588
 *   0x081d245c  movs r3, #0
 *   0x081d245e  movs r2, #4
 *   0x081d2460  movs r1, #1
 *   0x081d2462  mov.w r0, #0x19c
 *   0x081d2466  bl #0x81d1588
 *   0x081d246a  movs r2, #7
 *   0x081d246c  mov r1, r2
 *   0x081d246e  movs r3, #4
 *   0x081d2470  mov.w r0, #0x19a
 *   0x081d2474  bl #0x81d1588
 *   0x081d2478  movs r2, #9
 *   0x081d247a  movs r3, #0xb
 *   0x081d247c  movs r1, #0xf
 *   0x081d247e  mov.w r0, #0x18c
 *   0x081d2482  bl #0x81d1588
 *   0x081d2486  ldr r3, [pc, #0x214]
 *   0x081d2488  movs r0, #0
 *   0x081d248a  ldrh r1, [r3]
 *   0x081d248c  bl #0x81d1b78
 *   0x081d2490  ldr r3, [pc, #0x20c]
 *   0x081d2492  movs r0, #2
 *   0x081d2494  ldrh r1, [r3]
 *   0x081d2496  bl #0x81d1b78
 *   0x081d249a  movs r0, #0
 *   0x081d249c  bl #0x81d4978
 *   0x081d24a0  bl #0x81d341c
 *   0x081d24a4  cmp r0, #0
 *   0x081d24a6  beq.w #0x81d268e
 *   0x081d24aa  movs r0, #0
 *   0x081d24ac  bl #0x81d4922
 *   0x081d24b0  movs r0, #1
 *   0x081d24b2  bl #0x81d492e
 *   0x081d24b6  movs r0, #0
 *   0x081d24b8  bl #0x81d4910
 *   0x081d24bc  movs r3, #1
 *   0x081d24be  mov r1, r3
 *   0x081d24c0  movs r2, #0xb
 *   0x081d24c2  movs r0, #0x12
 *   0x081d24c4  bl #0x81d1588
 *   0x081d24c8  bl #0x81d1f6c
 *   0x081d24cc  movs r3, #0
 *   0x081d24ce  mov r2, r3
 *   0x081d24d0  movs r1, #1
 *   0x081d24d2  movs r0, #0xc
 *   0x081d24d4  bl #0x81d1588
 *   0x081d24d8  movs r2, #1
 *   0x081d24da  mov r1, r2
 *   0x081d24dc  movs r3, #0
 *   0x081d24de  movs r0, #0xe
 *   0x081d24e0  bl #0x81d1588
 *   0x081d24e4  movs r3, #0
 *   0x081d24e6  movs r2, #0xa
 *   0x081d24e8  movs r1, #1
 *   0x081d24ea  movs r0, #0xe
 *   0x081d24ec  bl #0x81d1588
 *   0x081d24f0  movs r3, #3
 *   0x081d24f2  movs r2, #5
 *   0x081d24f4  movs r1, #0x3f
 *   0x081d24f6  mov.w r0, #0x102
 *   0x081d24fa  bl #0x81d1588
 *   0x081d24fe  movs r3, #3
 *   0x081d2500  movs r2, #5
 *   0x081d2502  movs r1, #0x3f
 *   0x081d2504  mov.w r0, #0x112
 *   0x081d2508  bl #0x81d1588
 *   0x081d250c  movs r3, #3
 *   0x081d250e  movs r2, #5
 *   0x081d2510  movs r1, #0x3f
 *   0x081d2512  mov.w r0, #0x182
 *   0x081d2516  bl #0x81d1588
 *   0x081d251a  movs r2, #0
 *   0x081d251c  movw r1, #0xffff
 *   0x081d2520  movs r0, #0xc
 *   0x081d2522  bl #0x81d11ec
 *   0x081d2526  movs r2, #0
 *   0x081d2528  str r0, [sp, #0x3c]
 *   0x081d252a  movw r1, #0xffff
 *   0x081d252e  movs r0, #0xe
 *   0x081d2530  bl #0x81d11ec
 *   0x081d2534  movs r2, #0
 *   0x081d2536  str r0, [sp, #0x30]
 *   0x081d2538  movw r1, #0xffff
 *   0x081d253c  movs r0, #0x12
 *   0x081d253e  bl #0x81d11ec
 *   0x081d2542  movs r2, #0
 *   0x081d2544  str r0, [sp, #0x34]
 *   0x081d2546  movw r1, #0xffff
 *   0x081d254a  movs r0, #0x82
 *   0x081d254c  bl #0x81d11ec
 *   0x081d2550  movs r2, #0
 *   0x081d2552  str r0, [sp, #0x38]
 *   0x081d2554  movw r1, #0xffff
 *   0x081d2558  movs r0, #0x92
 *   0x081d255a  bl #0x81d11ec
 *   0x081d255e  movs r2, #0
 *   0x081d2560  mov r4, r0
 *   0x081d2562  movw r1, #0xffff
 *   0x081d2566  movs r0, #0x9a
 *   0x081d2568  bl #0x81d11ec
 *   0x081d256c  movs r2, #0
 *   0x081d256e  mov r5, r0
 *   0x081d2570  movw r1, #0xffff
 *   0x081d2574  mov.w r0, #0x324
 *   0x081d2578  bl #0x81d11ec
 *   0x081d257c  movs r2, #0
 *   0x081d257e  mov r6, r0
 *   0x081d2580  movw r1, #0xffff
 *   0x081d2584  mov.w r0, #0x102
 *   0x081d2588  bl #0x81d11ec
 *   0x081d258c  movs r2, #0
 *   0x081d258e  mov r7, r0
 *   0x081d2590  movw r1, #0xffff
 *   0x081d2594  mov.w r0, #0x112
 *   0x081d2598  bl #0x81d11ec
 *   0x081d259c  movs r2, #0
 *   0x081d259e  mov r8, r0
 *   0x081d25a0  movw r1, #0xffff
 *   0x081d25a4  mov.w r0, #0x182
 *   0x081d25a8  bl #0x81d11ec
 *   0x081d25ac  movs r2, #0
 *   0x081d25ae  mov sb, r0
 *   0x081d25b0  movw r1, #0xffff
 *   0x081d25b4  movw r0, #0x606
 *   0x081d25b8  bl #0x81d11ec
 *   0x081d25bc  movs r2, #0
 *   0x081d25be  mov sl, r0
 *   0x081d25c0  movw r1, #0xffff
 *   0x081d25c4  mov.w r0, #0x608
 *   0x081d25c8  bl #0x81d11ec
 *   0x081d25cc  movs r2, #0
 *   0x081d25ce  mov fp, r0
 *   0x081d25d0  movw r1, #0xffff
 *   0x081d25d4  movw r0, #0x60c
 *   0x081d25d8  bl #0x81d11ec
 *   0x081d25dc  ldr r3, [sp, #0x38]
 *   0x081d25de  str r3, [sp, #8]
 *   0x081d25e0  ldr r3, [sp, #0x34]
 *   0x081d25e2  str r3, [sp, #4]
 *   0x081d25e4  ldr r3, [sp, #0x30]
 *   0x081d25e6  ldr r1, [pc, #0xbc]
 *   0x081d25e8  str r4, [sp, #0xc]
 *   0x081d25ea  strd fp, r0, [sp, #0x28]
 *   0x081d25ee  strd r5, r6, [sp, #0x10]
 *   0x081d25f2  ldr r0, [pc, #0xa4]
 *   0x081d25f4  str r3, [sp]
 *   0x081d25f6  movs r2, #0xd
 *   0x081d25f8  ldr r3, [sp, #0x3c]
 *   0x081d25fa  strd sb, sl, [sp, #0x20]
 *   0x081d25fe  strd r7, r8, [sp, #0x18]
 *   0x081d2602  bl #0x8309260
 *   0x081d2606  bl #0x81d104c
 *   0x081d260a  ldr r1, [pc, #0x9c]
 *   0x081d260c  movs r2, #0
 *   0x081d260e  movs r0, #0x11
 *   0x081d2610  bl #0x81e0cd4
 *   0x081d2614  ldr r1, [pc, #0x94]
 *   0x081d2616  movs r2, #0
 *   0x081d2618  movs r0, #0x11
 *   0x081d261a  bl #0x81e0d2c
 *   0x081d261e  ldr r3, [pc, #0x90]
 *   0x081d2620  movs r2, #1
 *   0x081d2622  movw r1, #0xffff
 *   0x081d2626  movs r0, #0x84
 *   0x081d2628  strb r2, [r3]
 *   0x081d262a  bl #0x81d1fdc
 *   0x081d262e  ldr r1, [pc, #0x84]
 *   0x081d2630  ldr r0, [pc, #0x64]
 *   0x081d2632  movs r2, #0
 *   0x081d2634  bl #0x8309260
 *   0x081d2638  movs r2, #0
 *   0x081d263a  movw r1, #0xffff
 *   0x081d263e  mov.w r0, #0x10a
 *   0x081d2642  bl #0x81d11ec
 *   0x081d2646  movs r2, #0
 *   0x081d2648  str r0, [sp, #0x30]
 *   0x081d264a  movw r1, #0xffff
 *   0x081d264e  mov.w r0, #0x11a
 *   0x081d2652  bl #0x81d11ec
 *   0x081d2656  movs r2, #0
 *   0x081d2658  mov r4, r0
 *   0x081d265a  movw r1, #0xffff
 *   0x081d265e  mov.w r0, #0x200
 *   0x081d2662  bl #0x81d11ec
 *   0x081d2666  movs r2, #0
 *   0x081d2668  mov r5, r0
 *   0x081d266a  movw r1, #0xffff
 *   0x081d266e  mov.w r0, #0x204
 *   0x081d2672  bl #0x81d11ec
 *   0x081d2676  ldr r3, [sp, #0x30]
 *   0x081d2678  ldr r1, [pc, #0x3c]
 *   0x081d267a  str r4, [sp]
 *   0x081d267c  strd r5, r0, [sp, #4]
 *   0x081d2680  movs r2, #4
 *   0x081d2682  ldr r0, [pc, #0x14]
 *   0x081d2684  bl #0x8309260
 *   0x081d2688  add sp, #0x44
 *   0x081d268a  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x081d268e  movs r0, #1
 *   0x081d2690  b #0x81d24ac
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d104c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d134c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1498(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1b78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1f6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d20bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d341c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4910(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4922(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d492e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4978(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0cd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0d2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081d235c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d235c;
L081d235c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_081d1498(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_081d134c(r0, r1, r2, r3);
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r0 & 0x000000FFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d238c;
L081d2374:
    r0 = ext_081d341c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081d238c;
L081d237c:
    r2 = r0;
    r1 = 0x06005941u;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081d20bc(r0, r1, r2, r3);
L081d238c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000094u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000094u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x0000001Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000082u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r3;
    r0 = 0x0000009Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000009Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000328u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000032Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000032Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000010Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000011Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x0000001Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000116u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000A0u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000011Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000019Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000019Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000019Au;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000018Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x14206D64u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081d1b78(r0, r1, r2, r3);
    r3 = 0x14206D62u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081d1b78(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d4978(r0, r1, r2, r3);
    r0 = ext_081d341c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d268e;
L081d24aa:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d24ac:
    r0 = ext_081d4922(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d492e(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d4910(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r0 = ext_081d1f6c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000102u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000112u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000182u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0xFFFFu;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r1 = 0xFFFFu;
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r1 = 0xFFFFu;
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r1 = 0xFFFFu;
    r0 = 0x00000082u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r1 = 0xFFFFu;
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0xFFFFu;
    r0 = 0x0000009Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000324u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000102u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000112u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000182u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    r1 = 0xFFFFu;
    r0 = 0x0606u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000608u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r0;
    r1 = 0xFFFFu;
    r0 = 0x060Cu;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 968));
    r1 = 0x0600599Bu;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 960)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 936)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r6;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 952)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r10;
    *(volatile uint32_t *)((_frame + 944)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081d104c(r0, r1, r2, r3);
    r1 = 0x081D104Bu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e0cd4(r0, r1, r2, r3);
    r1 = 0x081D1049u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e0d2c(r0, r1, r2, r3);
    r3 = 0x14209ADCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0xFFFFu;
    r0 = 0x00000084u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_081d1fdc(r0, r1, r2, r3);
    r1 = 0x06005A7Du;
    r0 = 0x08339318u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0xFFFFu;
    r0 = 0x0000010Au;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r1 = 0xFFFFu;
    r0 = 0x0000011Au;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000200u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000204u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    r1 = 0x06005AD2u;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 924)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 924)) + 4) = r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d268e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d24ac;
    return r0;
}
