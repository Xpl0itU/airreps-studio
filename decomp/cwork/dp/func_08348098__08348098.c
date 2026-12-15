/*
 * func_08348098 — S865 CM4 image, flash 0x08348098, 550 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08348098  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0834809c  ldr r3, [pc, #0x220]
 *   0x0834809e  ldr r4, [r3]
 *   0x083480a0  ldrb.w r2, [r4, #0x1ba]
 *   0x083480a4  cbnz r2, #0x83480b4
 *   0x083480a6  cmp r0, #2
 *   0x083480a8  ldr r6, [r4, #8]
 *   0x083480aa  beq #0x83480d0
 *   0x083480ac  cmp r0, #3
 *   0x083480ae  beq #0x83480b8
 *   0x083480b0  cmp r0, #1
 *   0x083480b2  beq #0x83481ae
 *   0x083480b4  movs r0, #2
 *   0x083480b6  b #0x83482b8
 *   0x083480b8  ldrb r0, [r6]
 *   0x083480ba  bl #0x834aef4
 *   0x083480be  ldrh r3, [r6, #0x16]
 *   0x083480c0  ldr r2, [r6, #0xc]
 *   0x083480c2  adds r3, #1
 *   0x083480c4  sub.w r0, r0, r3, lsl #2
 *   0x083480c8  bic r0, r0, #0xf0000000
 *   0x083480cc  str r0, [r2, #0x5c]
 *   0x083480ce  b #0x83480b4
 *   0x083480d0  ldrb.w r3, [r4, #0x29]
 *   0x083480d4  cmp r3, #0
 *   0x083480d6  bne.w #0x8348288
 *   0x083480da  ldr r3, [pc, #0x1e8]
 *   0x083480dc  ldrh.w r3, [r3, #0x608]
 *   0x083480e0  movw r2, #0x40c0
 *   0x083480e4  tst r2, r3
 *   0x083480e6  bne.w #0x83482b8
 *   0x083480ea  bl #0x835e5e4
 *   0x083480ee  ldrb.w r3, [r4, #0x188]
 *   0x083480f2  mov r5, r0
 *   0x083480f4  cmp r3, #0
 *   0x083480f6  beq #0x834818e
 *   0x083480f8  ldr.w r6, [r4, #0x184]
 *   0x083480fc  ldr r3, [r4, #0x14]
 *   0x083480fe  adds r3, #1
 *   0x08348100  bne #0x8348194
 *   0x08348102  add.w r3, r6, #0x140
 *   0x08348106  bic r3, r3, #0xf0000000
 *   0x0834810a  str r3, [r4, #0x18]
 *   0x0834810c  ldrb.w r3, [r4, #0x28]
 *   0x08348110  str r6, [r4, #0x14]
 *   0x08348112  adds r3, #1
 *   0x08348114  strb.w r3, [r4, #0x28]
 *   0x08348118  bic r3, r5, #1
 *   0x0834811c  adds r3, #4
 *   0x0834811e  ldr r2, [r4, #0x14]
 *   0x08348120  subs r3, r3, r6
 *   0x08348122  bic r3, r3, #0xf0000000
 *   0x08348126  subs r2, r6, r2
 *   0x08348128  adds r3, #3
 *   0x0834812a  ubfx r3, r3, #2, #8
 *   0x0834812e  ubfx r2, r2, #2, #8
 *   0x08348132  cmp r3, #3
 *   0x08348134  add.w r1, r2, #0x2a
 *   0x08348138  it hs
 *   0x0834813a  movs r3, #3
 *   0x0834813c  add r1, r4
 *   0x0834813e  movs r0, #0
 *   0x08348140  uxtb r5, r0
 *   0x08348142  cmp r3, r5
 *   0x08348144  bls #0x834816c
 *   0x08348146  adds r5, r2, r0
 *   0x08348148  cmp r5, #0x4f
 *   0x0834814a  ble #0x83481a2
 *   0x0834814c  ldrb.w r3, [r4, #0x2a]
 *   0x08348150  str r6, [r4, #0x14]
 *   0x08348152  adds r3, #1
 *   0x08348154  strb.w r3, [r4, #0x2a]
 *   0x08348158  ldrb.w r3, [r4, #0x28]
 *   0x0834815c  add.w r6, r6, #0x140
 *   0x08348160  bic r6, r6, #0xf0000000
 *   0x08348164  adds r3, #1
 *   0x08348166  str r6, [r4, #0x18]
 *   0x08348168  strb.w r3, [r4, #0x28]
 *   0x0834816c  ldrh r3, [r4, #0x20]
 *   0x0834816e  ldrb.w r2, [r4, #0x28]
 *   0x08348172  cmp r2, r3
 *   0x08348174  itttt hs
 *   0x08348176  movs r3, #1
 *   0x08348178  strb.w r3, [r4, #0x29]
 *   0x0834817c  movs r3, #0
 *   0x0834817e  strb.w r3, [r4, #0x16c]
 *   0x08348182  mov.w r2, #-1
 *   0x08348186  movs r3, #0
 *   0x08348188  strd r2, r3, [r4, #0x184]
 *   0x0834818c  b #0x83480b4
 *   0x0834818e  ldr.w r6, [r6, #0x180]
 *   0x08348192  b #0x83480fc
 *   0x08348194  ldr r0, [r4, #0x18]
 *   0x08348196  mov r1, r5
 *   0x08348198  bl #0x834aa1a
 *   0x0834819c  cmp r0, #0
 *   0x0834819e  bne #0x8348102
 *   0x083481a0  b #0x8348118
 *   0x083481a2  ldrb r5, [r1]
 *   0x083481a4  adds r5, #1
 *   0x083481a6  strb r5, [r1], #1
 *   0x083481aa  adds r0, #1
 *   0x083481ac  b #0x8348140
 *   0x083481ae  ldrb.w r3, [r4, #0x29]
 *   0x083481b2  cmp r3, #0
 *   0x083481b4  beq.w #0x83480b4
 *   0x083481b8  add.w r3, r4, #0x2a
 *   0x083481bc  movs r5, #0xff
 *   0x083481be  ldrb.w r8, [r4, #0x24]
 *   0x083481c2  ldrb.w sb, [r4, #0x22]
 *   0x083481c6  str r3, [sp, #4]
 *   0x083481c8  mov fp, r2
 *   0x083481ca  mov lr, r2
 *   0x083481cc  mov r6, r2
 *   0x083481ce  mov r3, r5
 *   0x083481d0  str r5, [sp]
 *   0x083481d2  mov r1, r2
 *   0x083481d4  ldr r7, [sp, #4]
 *   0x083481d6  cmp r0, #1
 *   0x083481d8  ldrb ip, [r7], #1
 *   0x083481dc  str r7, [sp, #4]
 *   0x083481de  bne #0x834829c
 *   0x083481e0  cmp r8, ip
 *   0x083481e2  bhi #0x8348232
 *   0x083481e4  cmp r3, #0xff
 *   0x083481e6  bne #0x83481ea
 *   0x083481e8  mov r3, r1
 *   0x083481ea  movs r0, #2
 *   0x083481ec  cmp r8, ip
 *   0x083481ee  bls #0x83482a6
 *   0x083481f0  ldr r7, [sp]
 *   0x083481f2  mov sl, r7
 *   0x083481f4  cmp r7, #0xff
 *   0x083481f6  it eq
 *   0x083481f8  mov sl, r1
 *   0x083481fa  cmp sb, ip
 *   0x083481fc  str.w sl, [sp]
 *   0x08348200  bls #0x834823c
 *   0x08348202  mov r5, r1
 *   0x08348204  movs r0, #3
 *   0x08348206  movs r7, #6
 *   0x08348208  mla sl, r7, r6, r4
 *   0x0834820c  lsls r5, r5, #2
 *   0x0834820e  strh.w r5, [sl, #0x7e]
 *   0x08348212  ldr r5, [sp]
 *   0x08348214  lsls r7, r3, #2
 *   0x08348216  adds r6, #1
 *   0x08348218  subs r3, r5, r3
 *   0x0834821a  movs r5, #0xff
 *   0x0834821c  sdiv r0, r3, r0
 *   0x08348220  strh.w r7, [sl, #0x7c]
 *   0x08348224  strb.w r0, [sl, #0x80]
 *   0x08348228  uxtb r6, r6
 *   0x0834822a  mov r3, r5
 *   0x0834822c  str r5, [sp]
 *   0x0834822e  movs r0, #1
 *   0x08348230  b #0x834823c
 *   0x08348232  cmp sb, ip
 *   0x08348234  bhi #0x834828c
 *   0x08348236  cmp r3, #0xff
 *   0x08348238  it eq
 *   0x0834823a  mov r3, r1
 *   0x0834823c  cmp r8, ip
 *   0x0834823e  itt ls
 *   0x08348240  add.w lr, lr, #1
 *   0x08348244  uxtb.w lr, lr
 *   0x08348248  adds r1, #1
 *   0x0834824a  cmp sb, ip
 *   0x0834824c  it ls
 *   0x0834824e  add.w ip, fp, #1
 *   0x08348252  uxtb r1, r1
 *   0x08348254  it ls
 *   0x08348256  uxtb.w fp, ip
 *   0x0834825a  cmp r1, #0x50
 *   0x0834825c  bne #0x83481d4
 *   0x0834825e  cmp.w fp, lr, lsl #1
 *   0x08348262  bgt #0x834826e
 *   0x08348264  cmp r2, #5
 *   0x08348266  bhi #0x834826e
 *   0x08348268  subs r3, r6, #2
 *   0x0834826a  cmp r3, #8
 *   0x0834826c  bls #0x83482ac
 *   0x0834826e  movs r3, #0
 *   0x08348270  strb.w r3, [r4, #0x26]
 *   0x08348274  ldrb.w r3, [r4, #0x27]
 *   0x08348278  adds r3, #1
 *   0x0834827a  strb.w r3, [r4, #0x27]
 *   0x0834827e  ldr r3, [pc, #0x48]
 *   0x08348280  ldrb r3, [r3]
 *   0x08348282  cbnz r3, #0x83482b4
 *   0x08348284  movs r3, #1
 *   0x08348286  strb r3, [r4, #4]
 *   0x08348288  movs r0, #3
 *   0x0834828a  b #0x83482b8
 *   0x0834828c  cmp r3, #0xff
 *   0x0834828e  beq #0x834823c
 *   0x08348290  add r2, r1
 *   0x08348292  subs r2, r2, r3
 *   0x08348294  and r2, r2, #0xff
 *   0x08348298  movs r3, #0xff
 *   0x0834829a  b #0x834823c
 *   0x0834829c  cmp r0, #2
 *   0x0834829e  beq #0x83481ec
 *   0x083482a0  cmp r0, #3
 *   0x083482a2  bne #0x834823c
 *   0x083482a4  b #0x8348206
 *   0x083482a6  movs r7, #0xff
 *   0x083482a8  str r7, [sp]
 *   0x083482aa  b #0x834823c
 *   0x083482ac  movs r3, #0
 *   0x083482ae  strh r3, [r4, #0x26]
 *   0x083482b0  strb.w r6, [r4, #0x16c]
 *   0x083482b4  movs r0, #3
 *   0x083482b6  strb r0, [r4, #4]
 *   0x083482b8  add sp, #0xc
 *   0x083482ba  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834aa1a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834aef4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e5e4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08348098(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08348098;
L08348098:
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
    r3 = 0x142450CCu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 442));
    if (r2 != 0) goto L083480b4;
L083480a6:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (fZ) goto L083480d0;
L083480ac:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083480b8;
L083480b0:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083481ae;
L083480b4:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083482b8;
L083480b8:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_0834aef4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 22));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r0 - sh_lsl(r3, 2u);
    r0 = (r0 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 92)) = (uint32_t)r0;
    goto L083480b4;
L083480d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08348288;
L083480da:
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r2 = 0x40C0u;
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083482b8;
L083480ea:
    r0 = ext_0835e5e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 392));
    r5 = r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834818e;
L083480f8:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 388));
L083480fc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L08348194;
L08348102:
    r3 = r6 + 0x00000140u;
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r6;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint8_t)r3;
L08348118:
    r3 = (r5 & ~0x00000001u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & ~0xF0000000u);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 >> 2) & 0x000000FFu;
    r2 = (r2 >> 2) & 0x000000FFu;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000002Au;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = 0x00000003u;
    }
    r1 = r1 + r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08348140:
    r5 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0834816c;
L08348146:
    { uint64_t _s = (uint64_t)(r2) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000004Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L083481a2;
L0834814c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r6;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r6 = r6 + 0x00000140u;
    r6 = (r6 & ~0xF0000000u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint8_t)r3;
L0834816c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = 0x00000001u;
    }
    if (fC) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    }
    if (fC) {
        r3 = 0x00000000u;
    }
    if (fC) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 364)) = (uint8_t)r3;
    }
    r2 = 0xFFFFFFFFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 388)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 388)) + 4) = r3;
    goto L083480b4;
L0834818e:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 384));
    goto L083480fc;
L08348194:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = r5;
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08348102;
L083481a0:
    goto L08348118;
L083481a2:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r5;
    r1 += 1;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L08348140;
L083481ae:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083480b4;
L083481b8:
    r3 = r4 + 0x0000002Au;
    r5 = 0x000000FFu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r11 = r2;
    lr_ = r2;
    r6 = r2;
    r3 = r5;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r5;
    r1 = r2;
L083481d4:
    r7 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 1;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r7;
    if (!fZ) goto L0834829c;
L083481e0:
    { int64_t _d = (int64_t)(r8) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r12)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08348232;
L083481e4:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083481ea;
L083481e8:
    r3 = r1;
L083481ea:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L083481ec:
    { int64_t _d = (int64_t)(r8) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r12)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L083482a6;
L083481f0:
    r7 = *(volatile uint32_t *)((_frame + 976));
    r10 = r7;
    { int64_t _d = (int64_t)(r7) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x000000FFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r10 = r1;
    }
    { int64_t _d = (int64_t)(r9) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r12)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r10;
    if ((!fC || fZ)) goto L0834823c;
L08348202:
    r5 = r1;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08348206:
    r7 = 0x00000006u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r7 * r6 + r4;
    r5 = sh_lsl(r5, 0x00000002u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 126)) = (uint16_t)r5;
    r5 = *(volatile uint32_t *)((_frame + 976));
    r7 = sh_lsl(r3, 0x00000002u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r5 = 0x000000FFu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 124)) = (uint16_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 128)) = (uint8_t)r0;
    r6 = r6 & 0xFFu;
    r3 = r5;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834823c;
L08348232:
    { int64_t _d = (int64_t)(r9) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r12)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0834828c;
L08348236:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r1;
    }
L0834823c:
    { int64_t _d = (int64_t)(r8) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r12)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        lr_ = lr_ + 0x00000001u;
    }
    if ((!fC || fZ)) {
        lr_ = lr_ & 0xFFu;
    }
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r9) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r12)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r12 = r11 + 0x00000001u;
    }
    r1 = r1 & 0xFFu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r11 = r12 & 0xFFu;
    }
    { int64_t _d = (int64_t)(r1) - (0x00000050u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000050u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083481d4;
L0834825e:
    { int64_t _d = (int64_t)(r11) - (sh_lsl(lr_, 1u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (sh_lsl(lr_, 1u))) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L0834826e;
L08348264:
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0834826e;
L08348268:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L083482ac;
L0834826e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 38)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39)) = (uint8_t)r3;
    r3 = 0x142450C8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 != 0) goto L083482b4;
L08348284:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
L08348288:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083482b8;
L0834828c:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834823c;
L08348290:
    r2 = r2 + r1;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & 0x000000FFu);
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834823c;
L0834829c:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083481ec;
L083482a0:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834823c;
L083482a4:
    goto L08348206;
L083482a6:
    r7 = 0x000000FFu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r7;
    goto L0834823c;
L083482ac:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 38)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 364)) = (uint8_t)r6;
L083482b4:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r0;
L083482b8:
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
