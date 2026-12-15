/*
 * func_081d20bc — S865 CM4 image, flash 0x081D20BC, 654 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081d20bc  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081d20c0  mov r4, r0
 *   0x081d20c2  sub sp, #0x44
 *   0x081d20c4  cbz r0, #0x81d20d0
 *   0x081d20c6  cmp r0, #1
 *   0x081d20c8  beq #0x81d2160
 *   0x081d20ca  add sp, #0x44
 *   0x081d20cc  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x081d20d0  mov r2, r0
 *   0x081d20d2  movw r1, #0xffff
 *   0x081d20d6  movs r0, #0x12
 *   0x081d20d8  bl #0x81d11ec
 *   0x081d20dc  mov r2, r4
 *   0x081d20de  str r0, [sp, #0x34]
 *   0x081d20e0  movw r1, #0xffff
 *   0x081d20e4  movs r0, #0x84
 *   0x081d20e6  bl #0x81d11ec
 *   0x081d20ea  mov r2, r4
 *   0x081d20ec  mov r5, r0
 *   0x081d20ee  movw r1, #0xffff
 *   0x081d20f2  movs r0, #0x92
 *   0x081d20f4  bl #0x81d11ec
 *   0x081d20f8  mov r2, r4
 *   0x081d20fa  mov r6, r0
 *   0x081d20fc  movw r1, #0xffff
 *   0x081d2100  movs r0, #0x9a
 *   0x081d2102  bl #0x81d11ec
 *   0x081d2106  mov r2, r4
 *   0x081d2108  mov r7, r0
 *   0x081d210a  movw r1, #0xffff
 *   0x081d210e  mov.w r0, #0x32c
 *   0x081d2112  bl #0x81d11ec
 *   0x081d2116  mov r2, r4
 *   0x081d2118  mov r8, r0
 *   0x081d211a  movw r1, #0xffff
 *   0x081d211e  mov.w r0, #0x608
 *   0x081d2122  bl #0x81d11ec
 *   0x081d2126  mov r2, r4
 *   0x081d2128  mov sb, r0
 *   0x081d212a  movw r1, #0xffff
 *   0x081d212e  movw r0, #0x60c
 *   0x081d2132  bl #0x81d11ec
 *   0x081d2136  ldr r3, [sp, #0x34]
 *   0x081d2138  ldr r1, [pc, #0x210]
 *   0x081d213a  strd sb, r0, [sp, #0x10]
 *   0x081d213e  movs r2, #7
 *   0x081d2140  strd r7, r8, [sp, #8]
 *   0x081d2144  strd r5, r6, [sp]
 *   0x081d2148  ldr r0, [pc, #0x204]
 *   0x081d214a  bl #0x8309260
 *   0x081d214e  movs r3, #1
 *   0x081d2150  mov r2, r4
 *   0x081d2152  mov r1, r3
 *   0x081d2154  movs r0, #0x86
 *   0x081d2156  add sp, #0x44
 *   0x081d2158  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081d215c  b.w #0x81d1588
 *   0x081d2160  mov r3, r0
 *   0x081d2162  mov r1, r0
 *   0x081d2164  movs r2, #7
 *   0x081d2166  mov.w r0, #0x328
 *   0x081d216a  bl #0x81d1588
 *   0x081d216e  mov r3, r4
 *   0x081d2170  movs r2, #0
 *   0x081d2172  mov r1, r4
 *   0x081d2174  mov.w r0, #0x32c
 *   0x081d2178  bl #0x81d1588
 *   0x081d217c  mov r3, r4
 *   0x081d217e  mov r2, r4
 *   0x081d2180  mov r1, r4
 *   0x081d2182  mov.w r0, #0x32c
 *   0x081d2186  bl #0x81d1588
 *   0x081d218a  mov r3, r4
 *   0x081d218c  mov r2, r4
 *   0x081d218e  mov r1, r4
 *   0x081d2190  movs r0, #0xe
 *   0x081d2192  bl #0x81d1588
 *   0x081d2196  movs r3, #0
 *   0x081d2198  mov r2, r3
 *   0x081d219a  movs r1, #3
 *   0x081d219c  mov.w r0, #0x19c
 *   0x081d21a0  bl #0x81d1588
 *   0x081d21a4  movs r3, #5
 *   0x081d21a6  mov r2, r3
 *   0x081d21a8  movs r1, #0x3f
 *   0x081d21aa  mov.w r0, #0x102
 *   0x081d21ae  bl #0x81d1588
 *   0x081d21b2  movs r3, #5
 *   0x081d21b4  mov r2, r3
 *   0x081d21b6  movs r1, #0x3f
 *   0x081d21b8  mov.w r0, #0x112
 *   0x081d21bc  bl #0x81d1588
 *   0x081d21c0  movs r3, #5
 *   0x081d21c2  mov r2, r3
 *   0x081d21c4  movs r1, #0x3f
 *   0x081d21c6  mov.w r0, #0x182
 *   0x081d21ca  bl #0x81d1588
 *   0x081d21ce  movs r2, #0
 *   0x081d21d0  mov r1, r4
 *   0x081d21d2  mov r3, r4
 *   0x081d21d4  movs r0, #0xc
 *   0x081d21d6  bl #0x81d1588
 *   0x081d21da  ldr r3, [pc, #0x178]
 *   0x081d21dc  ldrb r0, [r3]
 *   0x081d21de  bl #0x81d1f60
 *   0x081d21e2  movs r0, #0
 *   0x081d21e4  bl #0x81d40b0
 *   0x081d21e8  mov r0, r4
 *   0x081d21ea  bl #0x81d49c4
 *   0x081d21ee  cmp.w r0, #0xc80
 *   0x081d21f2  bls.w #0x81d231e
 *   0x081d21f6  mov r0, r4
 *   0x081d21f8  bl #0x81d4978
 *   0x081d21fc  mov r3, r4
 *   0x081d21fe  movs r2, #0
 *   0x081d2200  mov r1, r4
 *   0x081d2202  mov.w r0, #0x32c
 *   0x081d2206  bl #0x81d1588
 *   0x081d220a  mov r3, r4
 *   0x081d220c  mov r2, r4
 *   0x081d220e  mov r1, r4
 *   0x081d2210  mov.w r0, #0x32c
 *   0x081d2214  bl #0x81d1588
 *   0x081d2218  movs r0, #0
 *   0x081d221a  bl #0x81d492e
 *   0x081d221e  movs r0, #0
 *   0x081d2220  bl #0x81d4922
 *   0x081d2224  movs r3, #0
 *   0x081d2226  movs r2, #2
 *   0x081d2228  movs r1, #1
 *   0x081d222a  movs r0, #0x94
 *   0x081d222c  bl #0x81d1588
 *   0x081d2230  movs r3, #0
 *   0x081d2232  movs r2, #3
 *   0x081d2234  movs r1, #1
 *   0x081d2236  movs r0, #0x94
 *   0x081d2238  bl #0x81d1588
 *   0x081d223c  bl #0x81d208c
 *   0x081d2240  movs r2, #0
 *   0x081d2242  movw r1, #0xffff
 *   0x081d2246  movs r0, #0xc
 *   0x081d2248  bl #0x81d11ec
 *   0x081d224c  movs r2, #0
 *   0x081d224e  str r0, [sp, #0x3c]
 *   0x081d2250  movw r1, #0xffff
 *   0x081d2254  movs r0, #0xe
 *   0x081d2256  bl #0x81d11ec
 *   0x081d225a  movs r2, #0
 *   0x081d225c  str r0, [sp, #0x34]
 *   0x081d225e  movw r1, #0xffff
 *   0x081d2262  movs r0, #0x12
 *   0x081d2264  bl #0x81d11ec
 *   0x081d2268  movs r2, #0
 *   0x081d226a  str r0, [sp, #0x38]
 *   0x081d226c  movw r1, #0xffff
 *   0x081d2270  movs r0, #0x84
 *   0x081d2272  bl #0x81d11ec
 *   0x081d2276  movs r2, #0
 *   0x081d2278  mov r4, r0
 *   0x081d227a  movw r1, #0xffff
 *   0x081d227e  movs r0, #0x92
 *   0x081d2280  bl #0x81d11ec
 *   0x081d2284  movs r2, #0
 *   0x081d2286  mov r5, r0
 *   0x081d2288  movw r1, #0xffff
 *   0x081d228c  movs r0, #0x9a
 *   0x081d228e  bl #0x81d11ec
 *   0x081d2292  movs r2, #0
 *   0x081d2294  mov r6, r0
 *   0x081d2296  movw r1, #0xffff
 *   0x081d229a  mov.w r0, #0x102
 *   0x081d229e  bl #0x81d11ec
 *   0x081d22a2  movs r2, #0
 *   0x081d22a4  mov r7, r0
 *   0x081d22a6  movw r1, #0xffff
 *   0x081d22aa  mov.w r0, #0x112
 *   0x081d22ae  bl #0x81d11ec
 *   0x081d22b2  movs r2, #0
 *   0x081d22b4  mov r8, r0
 *   0x081d22b6  movw r1, #0xffff
 *   0x081d22ba  mov.w r0, #0x182
 *   0x081d22be  bl #0x81d11ec
 *   0x081d22c2  movs r2, #0
 *   0x081d22c4  mov sb, r0
 *   0x081d22c6  movw r1, #0xffff
 *   0x081d22ca  mov.w r0, #0x32c
 *   0x081d22ce  bl #0x81d11ec
 *   0x081d22d2  movs r2, #0
 *   0x081d22d4  mov sl, r0
 *   0x081d22d6  movw r1, #0xffff
 *   0x081d22da  mov.w r0, #0x608
 *   0x081d22de  bl #0x81d11ec
 *   0x081d22e2  movs r2, #0
 *   0x081d22e4  mov fp, r0
 *   0x081d22e6  movw r1, #0xffff
 *   0x081d22ea  movw r0, #0x60c
 *   0x081d22ee  bl #0x81d11ec
 *   0x081d22f2  ldr r3, [sp, #0x38]
 *   0x081d22f4  str r3, [sp, #4]
 *   0x081d22f6  ldr r3, [sp, #0x34]
 *   0x081d22f8  str r3, [sp]
 *   0x081d22fa  strd fp, r0, [sp, #0x24]
 *   0x081d22fe  ldr r3, [sp, #0x3c]
 *   0x081d2300  ldr r1, [pc, #0x54]
 *   0x081d2302  ldr r0, [pc, #0x4c]
 *   0x081d2304  str r4, [sp, #8]
 *   0x081d2306  movs r2, #0xc
 *   0x081d2308  strd sb, sl, [sp, #0x1c]
 *   0x081d230c  strd r7, r8, [sp, #0x14]
 *   0x081d2310  strd r5, r6, [sp, #0xc]
 *   0x081d2314  bl #0x8309260
 *   0x081d2318  movs r3, #1
 *   0x081d231a  mov r2, r3
 *   0x081d231c  b #0x81d2152
 *   0x081d231e  movs r0, #0
 *   0x081d2320  bl #0x81d4978
 *   0x081d2324  movs r3, #0
 *   0x081d2326  mov r2, r3
 *   0x081d2328  mov r1, r4
 *   0x081d232a  mov.w r0, #0x32c
 *   0x081d232e  bl #0x81d1588
 *   0x081d2332  movs r3, #0
 *   0x081d2334  mov r2, r4
 *   0x081d2336  mov r1, r4
 *   0x081d2338  mov.w r0, #0x32c
 *   0x081d233c  bl #0x81d1588
 *   0x081d2340  mov r0, r4
 *   0x081d2342  bl #0x81d492e
 *   0x081d2346  mov r0, r4
 *   0x081d2348  b #0x81d2220
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1f60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d208c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d40b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4922(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d492e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4978(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d49c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081d20bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d20bc;
L081d20bc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L081d20d0;
L081d20c6:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d2160;
L081d20ca:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d20d0:
    r2 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = r4;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r1 = 0xFFFFu;
    r0 = 0x00000084u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = r4;
    r5 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = r4;
    r6 = r0;
    r1 = 0xFFFFu;
    r0 = 0x0000009Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = r4;
    r7 = r0;
    r1 = 0xFFFFu;
    r0 = 0x0000032Cu;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = r4;
    r8 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000608u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = r4;
    r9 = r0;
    r1 = 0xFFFFu;
    r0 = 0x060Cu;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    r1 = 0x060057BFu;
    *(volatile uint32_t *)((_frame + 936)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r0;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r8;
    *(volatile uint32_t *)((_frame + 920)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r6;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
L081d2152:
    r1 = r3;
    r0 = 0x00000086u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081d1588(r0, r1, r2, r3);
L081d2160:
    r3 = r0;
    r1 = r0;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000328u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = r4;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x0000032Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = r4;
    r0 = 0x0000032Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = r4;
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000019Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000102u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000112u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000182u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r3 = r4;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x14209F05u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081d1f60(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d40b0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081d49c4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000C80u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000C80u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081d231e;
L081d21f6:
    r0 = r4;
    r0 = ext_081d4978(r0, r1, r2, r3);
    r3 = r4;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x0000032Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = r4;
    r0 = 0x0000032Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d492e(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d2220:
    r0 = ext_081d4922(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000094u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000094u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d1588(r0, r1, r2, r3);
    r0 = ext_081d208c(r0, r1, r2, r3);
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
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r1 = 0xFFFFu;
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r1 = 0xFFFFu;
    r0 = 0x00000084u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0xFFFFu;
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r1 = 0xFFFFu;
    r0 = 0x0000009Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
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
    r0 = 0x0000032Cu;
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
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 956)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r0;
    r3 = *(volatile uint32_t *)((_frame + 980));
    r1 = 0x0600585Du;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r4;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r10;
    *(volatile uint32_t *)((_frame + 940)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r8;
    *(volatile uint32_t *)((_frame + 932)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 932)) + 4) = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    goto L081d2152;
L081d231e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d4978(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r4;
    r0 = 0x0000032Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = r4;
    r0 = 0x0000032Cu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081d492e(r0, r1, r2, r3);
    r0 = r4;
    goto L081d2220;
    return r0;
}
