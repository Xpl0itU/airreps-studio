/*
 * func_082b7028 — S865 CM4 image, flash 0x082B7028, 692 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082b7028  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082b702c  vpush {d8}
 *   0x082b7030  ldr r3, [pc, #0x2a8]
 *   0x082b7032  ldr.w sl, [pc, #0x2b8]
 *   0x082b7036  ldr r5, [r3]
 *   0x082b7038  ldr.w fp, [pc, #0x2b4]
 *   0x082b703c  ldrb r3, [r5, #4]
 *   0x082b703e  ldr.w r6, [r5, #0x1b0]
 *   0x082b7042  vmov s17, r3
 *   0x082b7046  sub sp, #0xc
 *   0x082b7048  mov r7, r0
 *   0x082b704a  mov.w sb, #0
 *   0x082b704e  ldrb r0, [r5, #4]
 *   0x082b7050  mov r1, r7
 *   0x082b7052  bl #0x82d2d38
 *   0x082b7056  cmp r0, #0
 *   0x082b7058  beq.w #0x82b7178
 *   0x082b705c  ldrb r3, [r7]
 *   0x082b705e  cmp r3, #7
 *   0x082b7060  bhi.w #0x82b72ce
 *   0x082b7064  tbh [pc, r3, lsl #1]
 *   0x082b7078  add.w r3, r5, #0x190
 *   0x082b707c  movs r2, #3
 *   0x082b707e  movs r1, #0x1f
 *   0x082b7080  mov r0, r3
 *   0x082b7082  vmov s16, r3
 *   0x082b7086  bl #0x82d287c
 *   0x082b708a  mov r4, r0
 *   0x082b708c  cmp r0, #0
 *   0x082b708e  beq.w #0x82b71b2
 *   0x082b7092  ldrh r3, [r0]
 *   0x082b7094  adds r3, r0, r3
 *   0x082b7096  str r3, [sp, #4]
 *   0x082b7098  ldr.w r3, [r5, #0x1a8]
 *   0x082b709c  ldrh r2, [r3]
 *   0x082b709e  ldr r3, [sp, #4]
 *   0x082b70a0  movs r1, #1
 *   0x082b70a2  ldrb r0, [r3, #1]
 *   0x082b70a4  bl #0x82b5ae0
 *   0x082b70a8  mov r8, r0
 *   0x082b70aa  cbz r6, #0x82b70b8
 *   0x082b70ac  movw r2, #0x874
 *   0x082b70b0  mov r1, sl
 *   0x082b70b2  mov r0, fp
 *   0x082b70b4  bl #0x8267dd4
 *   0x082b70b8  cmp.w r8, #0xff
 *   0x082b70bc  bne #0x82b7112
 *   0x082b70be  movs r0, #1
 *   0x082b70c0  bl #0x82afe48
 *   0x082b70c4  cbz r0, #0x82b70f8
 *   0x082b70c6  movs r0, #1
 *   0x082b70c8  bl #0x82b5b2c
 *   0x082b70cc  ldr.w r3, [r5, #0x1a8]
 *   0x082b70d0  ldrh r3, [r3]
 *   0x082b70d2  strh r3, [r0, #0xa]
 *   0x082b70d4  mov r8, r0
 *   0x082b70d6  cmp.w r8, #0
 *   0x082b70da  beq #0x82b70f8
 *   0x082b70dc  movs r0, #1
 *   0x082b70de  bl #0x82d04f0
 *   0x082b70e2  cbz r0, #0x82b70f8
 *   0x082b70e4  mov r0, r8
 *   0x082b70e6  bl #0x82d03cc
 *   0x082b70ea  mov r6, r0
 *   0x082b70ec  cbz r0, #0x82b70f8
 *   0x082b70ee  mov r1, r0
 *   0x082b70f0  mov r0, r5
 *   0x082b70f2  bl #0x82d0364
 *   0x082b70f6  cbnz r0, #0x82b7142
 *   0x082b70f8  movs r3, #0
 *   0x082b70fa  str.w r3, [r5, #0x1b0]
 *   0x082b70fe  vmov r0, s17
 *   0x082b7102  movs r3, #0
 *   0x082b7104  movs r2, #0xd
 *   0x082b7106  movs r1, #0x1f
 *   0x082b7108  bl #0x82aeae2
 *   0x082b710c  cbz r0, #0x82b716e
 *   0x082b710e  movs r3, #6
 *   0x082b7110  b #0x82b715e
 *   0x082b7112  cmp.w r8, #1
 *   0x082b7116  bhi #0x82b70f8
 *   0x082b7118  ldr r0, [pc, #0x1c4]
 *   0x082b711a  ldr.w r3, [r5, #0x1a8]
 *   0x082b711e  sxth.w r8, r8
 *   0x082b7122  rsb r8, r8, r8, lsl #4
 *   0x082b7126  add.w r8, r0, r8, lsl #3
 *   0x082b712a  ldrh r3, [r3]
 *   0x082b712c  ldrh.w r2, [r8, #0xa]
 *   0x082b7130  cmp r2, r3
 *   0x082b7132  beq #0x82b70d6
 *   0x082b7134  movw r2, #0x87c
 *   0x082b7138  mov r1, sl
 *   0x082b713a  mov r0, fp
 *   0x082b713c  bl #0x8267dd4
 *   0x082b7140  b #0x82b70d6
 *   0x082b7142  movs r3, #4
 *   0x082b7144  strb.w r3, [r5, #0xf2]
 *   0x082b7148  ldr r0, [sp, #4]
 *   0x082b714a  str.w r6, [r5, #0x1b0]
 *   0x082b714e  mov r1, r6
 *   0x082b7150  bl #0x82b66f8
 *   0x082b7154  ldrb.w r3, [r8, #5]
 *   0x082b7158  cmp r3, #0x63
 *   0x082b715a  bhi #0x82b70fe
 *   0x082b715c  movs r3, #1
 *   0x082b715e  strb r3, [r7]
 *   0x082b7160  cmp r4, #0
 *   0x082b7162  beq.w #0x82b704e
 *   0x082b7166  mov r0, r4
 *   0x082b7168  bl #0x8309150
 *   0x082b716c  b #0x82b704e
 *   0x082b716e  vmov r0, s16
 *   0x082b7172  mov r1, r4
 *   0x082b7174  bl #0x83090a0
 *   0x082b7178  mov.w sb, #1
 *   0x082b717c  b #0x82b71b2
 *   0x082b717e  ldr r3, [pc, #0x164]
 *   0x082b7180  ldrb r3, [r3, #4]
 *   0x082b7182  lsls r2, r3, #0x1f
 *   0x082b7184  bpl #0x82b7190
 *   0x082b7186  ldr r3, [pc, #0x160]
 *   0x082b7188  ldrb.w r3, [r3, #0x96]
 *   0x082b718c  lsls r3, r3, #0x1e
 *   0x082b718e  bmi #0x82b719a
 *   0x082b7190  movs r3, #0x1a
 *   0x082b7192  strb r3, [r6, #0xe]
 *   0x082b7194  movs r3, #5
 *   0x082b7196  strb r3, [r7]
 *   0x082b7198  b #0x82b704e
 *   0x082b719a  mov r1, r6
 *   0x082b719c  mov r0, r5
 *   0x082b719e  bl #0x82b5e48
 *   0x082b71a2  cmp r0, #0
 *   0x082b71a4  beq #0x82b7178
 *   0x082b71a6  movs r1, #0x19
 *   0x082b71a8  mov r0, r5
 *   0x082b71aa  bl #0x82af3a6
 *   0x082b71ae  movs r3, #2
 *   0x082b71b0  strb r3, [r7]
 *   0x082b71b2  mov r0, sb
 *   0x082b71b4  add sp, #0xc
 *   0x082b71b6  vpop {d8}
 *   0x082b71ba  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082b71be  add.w r8, r5, #0x190
 *   0x082b71c2  movw r1, #0x2066
 *   0x082b71c6  mov r0, r8
 *   0x082b71c8  bl #0x82d2ac4
 *   0x082b71cc  mov r4, r0
 *   0x082b71ce  cbz r0, #0x82b71ea
 *   0x082b71d0  movs r0, #9
 *   0x082b71d2  bl #0x82cf654
 *   0x082b71d6  movw r2, #0x9c40
 *   0x082b71da  strh r0, [r7, #8]
 *   0x082b71dc  movs r1, #4
 *   0x082b71de  add.w r0, r7, #0x10
 *   0x082b71e2  bl #0x82d2e0c
 *   0x082b71e6  movs r3, #3
 *   0x082b71e8  b #0x82b715e
 *   0x082b71ea  movw r1, #0x2067
 *   0x082b71ee  mov r0, r8
 *   0x082b71f0  bl #0x82d2ac4
 *   0x082b71f4  mov r4, r0
 *   0x082b71f6  cmp r0, #0
 *   0x082b71f8  beq #0x82b71b2
 *   0x082b71fa  ldrh r3, [r0]
 *   0x082b71fc  add r3, r0
 *   0x082b71fe  ldrb r3, [r3, #5]
 *   0x082b7200  strb r3, [r6, #0xe]
 *   0x082b7202  movs r3, #5
 *   0x082b7204  b #0x82b715e
 *   0x082b7206  mov r0, r7
 *   0x082b7208  bl #0x82d2e18
 *   0x082b720c  mov r2, r6
 *   0x082b720e  mov r1, r5
 *   0x082b7210  bl #0x82b6610
 *   0x082b7214  add.w r0, r7, #0x10
 *   0x082b7218  bl #0x82d198a
 *   0x082b721c  movs r3, #5
 *   0x082b721e  strb.w r3, [r5, #0xf2]
 *   0x082b7222  movs r3, #4
 *   0x082b7224  b #0x82b71b0
 *   0x082b7226  add.w r8, r5, #0x190
 *   0x082b722a  movs r2, #3
 *   0x082b722c  movs r1, #0x21
 *   0x082b722e  mov r0, r8
 *   0x082b7230  bl #0x82d287c
 *   0x082b7234  mov r4, r0
 *   0x082b7236  cbz r0, #0x82b7252
 *   0x082b7238  ldrh r0, [r0]
 *   0x082b723a  mov r1, r6
 *   0x082b723c  add r0, r4
 *   0x082b723e  bl #0x82b6910
 *   0x082b7242  add.w r0, r7, #0x18
 *   0x082b7246  bl #0x82d1942
 *   0x082b724a  movs r3, #3
 *   0x082b724c  strb r3, [r6, #0xc]
 *   0x082b724e  movs r3, #7
 *   0x082b7250  b #0x82b715e
 *   0x082b7252  movs r1, #0x20
 *   0x082b7254  mov r0, r8
 *   0x082b7256  bl #0x82d2cc6
 *   0x082b725a  cbnz r0, #0x82b726c
 *   0x082b725c  movs r1, #0x1f
 *   0x082b725e  mov r0, r8
 *   0x082b7260  bl #0x82d2b0a
 *   0x082b7264  mov r4, r0
 *   0x082b7266  cmp r0, #0
 *   0x082b7268  beq #0x82b71b2
 *   0x082b726a  movs r0, #0x11
 *   0x082b726c  strb r0, [r6, #0xe]
 *   0x082b726e  add.w r0, r7, #0x18
 *   0x082b7272  bl #0x82d1942
 *   0x082b7276  b #0x82b710e
 *   0x082b7278  ldrb r2, [r6, #0xe]
 *   0x082b727a  ldrb r0, [r5, #4]
 *   0x082b727c  movs r3, #0
 *   0x082b727e  movs r1, #0x1f
 *   0x082b7280  bl #0x82aeae2
 *   0x082b7284  cmp r0, #0
 *   0x082b7286  beq.w #0x82b7178
 *   0x082b728a  movs r3, #6
 *   0x082b728c  b #0x82b7196
 *   0x082b728e  ldrb.w r3, [r5, #0x10a]
 *   0x082b7292  bic r3, r3, #1
 *   0x082b7296  strb.w r3, [r5, #0x10a]
 *   0x082b729a  cbz r6, #0x82b72b4
 *   0x082b729c  ldr r4, [r6, #0x58]
 *   0x082b729e  mov r0, r6
 *   0x082b72a0  bl #0x82d08a4
 *   0x082b72a4  mov r0, r6
 *   0x082b72a6  bl #0x82d0448
 *   0x082b72aa  ldrb r3, [r4, #4]
 *   0x082b72ac  cbnz r3, #0x82b72b4
 *   0x082b72ae  mov r0, r4
 *   0x082b72b0  bl #0x82b5b6c
 *   0x082b72b4  movs r3, #6
 *   0x082b72b6  strb.w r3, [r5, #0xf2]
 *   0x082b72ba  movs r3, #0
 *   0x082b72bc  str.w r3, [r5, #0x1b0]
 *   0x082b72c0  mov.w sb, #2
 *   0x082b72c4  b #0x82b71b2
 *   0x082b72c6  movs r3, #6
 *   0x082b72c8  strb.w r3, [r5, #0xf2]
 *   0x082b72cc  b #0x82b72c0
 *   0x082b72ce  movw r2, #0x925
 *   0x082b72d2  mov r1, sl
 *   0x082b72d4  mov r0, fp
 *   0x082b72d6  bl #0x8267dd4
 *   0x082b72da  b #0x82b71b2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aeae2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af3a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082afe48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5ae0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5b2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5b6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5e48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b6610(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b66f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b6910(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0364(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d03cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0448(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d04f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d08a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1942(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d198a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2b0a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2cc6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090a0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_082b7028(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082b7028;
L082b7028:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r3 = 0x14242404u;
    r10 = 0x0832FD93u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r11 = 0x0832E881u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 432));
    s17 = r3;
    r7 = r0;
    r9 = 0x00000000u;
L082b704e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = r7;
    r0 = ext_082d2d38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7178;
L082b705c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b72ce;
L082b7064:
    switch (r3) {
    case 0: goto L082b7078;
    case 1: goto L082b717e;
    case 2: goto L082b71be;
    case 3: goto L082b7206;
    case 4: goto L082b7226;
    case 5: goto L082b7278;
    case 6: goto L082b728e;
    case 7: goto L082b72c6;
    default: return r0; }
L082b7078:
    r3 = r5 + 0x00000190u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    s16 = r3;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b71b2;
L082b7092:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 424));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)((_frame + 972));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r0 = ext_082b5ae0(r0, r1, r2, r3);
    r8 = r0;
    if (r6 == 0) goto L082b70b8;
L082b70ac:
    r2 = 0x0874u;
    r1 = r10;
    r0 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b70b8:
    { int64_t _d = (int64_t)(r8) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x000000FFu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b7112;
L082b70be:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082afe48(r0, r1, r2, r3);
    if (r0 == 0) goto L082b70f8;
L082b70c6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082b5b2c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 424));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 10)) = (uint16_t)r3;
    r8 = r0;
L082b70d6:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b70f8;
L082b70dc:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d04f0(r0, r1, r2, r3);
    if (r0 == 0) goto L082b70f8;
L082b70e4:
    r0 = r8;
    r0 = ext_082d03cc(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082b70f8;
L082b70ee:
    r1 = r0;
    r0 = r5;
    r0 = ext_082d0364(r0, r1, r2, r3);
    if (r0 != 0) goto L082b7142;
L082b70f8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 432)) = (uint32_t)r3;
L082b70fe:
    r0 = s17;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082aeae2(r0, r1, r2, r3);
    if (r0 == 0) goto L082b716e;
L082b710e:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b715e;
L082b7112:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b70f8;
L082b7118:
    r0 = 0x1424281Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 424));
    r8 = (uint32_t)((int32_t)(r8 << 16) >> 16);
    r8 = sh_lsl(r8, 4u) - r8;
    r8 = r0 + sh_lsl(r8, 3u);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 10));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b70d6;
L082b7134:
    r2 = 0x087Cu;
    r1 = r10;
    r0 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b70d6;
L082b7142:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 432)) = (uint32_t)r6;
    r1 = r6;
    r0 = ext_082b66f8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000063u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000063u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b70fe;
L082b715c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b715e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b704e;
L082b7166:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b704e;
L082b716e:
    r0 = s16;
    r1 = r4;
    r0 = ext_083090a0(r0, r1, r2, r3);
L082b7178:
    r9 = 0x00000001u;
    goto L082b71b2;
L082b717e:
    r3 = 0x142423C4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082b7190;
L082b7186:
    r3 = 0x142422A4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 150));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b719a;
L082b7190:
    r3 = 0x0000001Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b7196:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    goto L082b704e;
L082b719a:
    r1 = r6;
    r0 = r5;
    r0 = ext_082b5e48(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7178;
L082b71a6:
    r1 = 0x00000019u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082af3a6(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b71b0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
L082b71b2:
    r0 = r9;
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b71be:
    r8 = r5 + 0x00000190u;
    r1 = 0x2066u;
    r0 = r8;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082b71ea;
L082b71d0:
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r2 = 0x9C40u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint16_t)r0;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7 + 0x00000010u;
    r0 = ext_082d2e0c(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b715e;
L082b71ea:
    r1 = 0x2067u;
    r0 = r8;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b71b2;
L082b71fa:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b715e;
L082b7206:
    r0 = r7;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = r6;
    r1 = r5;
    r0 = ext_082b6610(r0, r1, r2, r3);
    r0 = r7 + 0x00000010u;
    r0 = ext_082d198a(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b71b0;
L082b7226:
    r8 = r5 + 0x00000190u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000021u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082b7252;
L082b7238:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = r6;
    r0 = r0 + r4;
    r0 = ext_082b6910(r0, r1, r2, r3);
    r0 = r7 + 0x00000018u;
    r0 = ext_082d1942(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint8_t)r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b715e;
L082b7252:
    r1 = 0x00000020u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082d2cc6(r0, r1, r2, r3);
    if (r0 != 0) goto L082b726c;
L082b725c:
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082d2b0a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b71b2;
L082b726a:
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b726c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r0;
    r0 = r7 + 0x00000018u;
    r0 = ext_082d1942(r0, r1, r2, r3);
    goto L082b710e;
L082b7278:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082aeae2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7178;
L082b728a:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b7196;
L082b728e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 266));
    r3 = (r3 & ~0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 266)) = (uint8_t)r3;
    if (r6 == 0) goto L082b72b4;
L082b729c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 88));
    r0 = r6;
    r0 = ext_082d08a4(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082d0448(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r3 != 0) goto L082b72b4;
L082b72ae:
    r0 = r4;
    r0 = ext_082b5b6c(r0, r1, r2, r3);
L082b72b4:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 432)) = (uint32_t)r3;
L082b72c0:
    r9 = 0x00000002u;
    goto L082b71b2;
L082b72c6:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    goto L082b72c0;
L082b72ce:
    r2 = 0x0925u;
    r1 = r10;
    r0 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b71b2;
    return r0;
}
