/*
 * fn_08256620 — S865 CM4 image, flash 0x08256620, 886 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08256620  push {r4, r5, r6, lr}
 *   0x08256622  ldr r6, [pc, #0x298]
 *   0x08256624  ldrb r3, [r6]
 *   0x08256626  sub sp, #0x20
 *   0x08256628  mov r5, r0
 *   0x0825662a  mov r4, r1
 *   0x0825662c  cbz r3, #0x8256668
 *   0x0825662e  mov r3, r0
 *   0x08256630  ldr r1, [pc, #0x28c]
 *   0x08256632  ldr r0, [pc, #0x290]
 *   0x08256634  movs r2, #1
 *   0x08256636  subs r5, #1
 *   0x08256638  bl #0x8309260
 *   0x0825663c  cmp r5, #0xe
 *   0x0825663e  bhi #0x8256668
 *   0x08256640  tbh [pc, r5, lsl #1]
 *   0x08256662  mov r0, r4
 *   0x08256664  bl #0x82564c4
 *   0x08256668  add sp, #0x20
 *   0x0825666a  pop {r4, r5, r6, pc}
 *   0x0825666c  cbnz r4, #0x825667c
 *   0x0825666e  ldr r1, [pc, #0x258]
 *   0x08256670  mov.w r2, #0x220
 *   0x08256674  add.w r0, r1, #0x53
 *   0x08256678  bl #0x8267e20
 *   0x0825667c  ldrh r0, [r4, #0x10]
 *   0x0825667e  bl #0x82571dc
 *   0x08256682  cbnz r0, #0x825668c
 *   0x08256684  mov r0, r4
 *   0x08256686  bl #0x8309e90
 *   0x0825668a  b #0x8256668
 *   0x0825668c  ldr r2, [r4]
 *   0x0825668e  ldr r3, [r0]
 *   0x08256690  cmp r2, r3
 *   0x08256692  bne #0x8256684
 *   0x08256694  ldr r3, [r4, #0xc]
 *   0x08256696  str r3, [r0, #0x14]
 *   0x08256698  ldrh r3, [r4, #4]
 *   0x0825669a  strh r3, [r0, #6]
 *   0x0825669c  ldrh r3, [r4, #6]
 *   0x0825669e  strh r3, [r0, #8]
 *   0x082566a0  ldr r3, [r4, #8]
 *   0x082566a2  str r3, [r0, #0xc]
 *   0x082566a4  b #0x8256684
 *   0x082566a6  bl #0x8257204
 *   0x082566aa  mov r5, r0
 *   0x082566ac  cbnz r4, #0x82566bc
 *   0x082566ae  ldr r1, [pc, #0x21c]
 *   0x082566b0  movw r2, #0x252
 *   0x082566b4  add.w r0, r1, #0x53
 *   0x082566b8  bl #0x8267e20
 *   0x082566bc  ldrb r3, [r4, #9]
 *   0x082566be  str r3, [sp, #8]
 *   0x082566c0  ldrb r3, [r4, #8]
 *   0x082566c2  str r3, [sp, #4]
 *   0x082566c4  ldr r3, [r4, #4]
 *   0x082566c6  str r3, [sp]
 *   0x082566c8  ldrh r3, [r4]
 *   0x082566ca  ldr r1, [pc, #0x204]
 *   0x082566cc  ldr r0, [pc, #0x1f4]
 *   0x082566ce  movs r2, #4
 *   0x082566d0  bl #0x8309260
 *   0x082566d4  cmp r5, #0
 *   0x082566d6  beq #0x8256684
 *   0x082566d8  ldrb r6, [r4, #8]
 *   0x082566da  cbz r6, #0x82566e6
 *   0x082566dc  ldrb r1, [r4, #9]
 *   0x082566de  ldr r0, [r4, #4]
 *   0x082566e0  bl #0x8257c64
 *   0x082566e4  b #0x8256684
 *   0x082566e6  ldrh r0, [r4]
 *   0x082566e8  subs r3, r0, #1
 *   0x082566ea  uxth r3, r3
 *   0x082566ec  movw r2, #0xfffc
 *   0x082566f0  cmp r3, r2
 *   0x082566f2  bls #0x8256726
 *   0x082566f4  ldr r3, [r4, #4]
 *   0x082566f6  str r3, [sp]
 *   0x082566f8  ldr r3, [r5]
 *   0x082566fa  ldr r0, [pc, #0x1c8]
 *   0x082566fc  ldr r1, [pc, #0x1d4]
 *   0x082566fe  movs r2, #2
 *   0x08256700  bl #0x8309260
 *   0x08256704  ldr r0, [r4, #4]
 *   0x08256706  ldr r3, [r5]
 *   0x08256708  cmp r3, r0
 *   0x0825670a  beq #0x8256712
 *   0x0825670c  bl #0x82570e8
 *   0x08256710  b #0x8256684
 *   0x08256712  mov r0, r3
 *   0x08256714  bl #0x82570ee
 *   0x08256718  ldrb r3, [r4, #9]
 *   0x0825671a  mov r2, r6
 *   0x0825671c  mov r1, r5
 *   0x0825671e  mov r0, r6
 *   0x08256720  bl #0x8256094
 *   0x08256724  b #0x8256684
 *   0x08256726  add r1, sp, #0x1c
 *   0x08256728  bl #0x8257188
 *   0x0825672c  mov r5, r0
 *   0x0825672e  cmp r0, #0
 *   0x08256730  bne #0x8256684
 *   0x08256732  ldrh r0, [r4]
 *   0x08256734  bl #0x82571dc
 *   0x08256738  mov r1, r0
 *   0x0825673a  cmp r0, #0
 *   0x0825673c  beq #0x8256684
 *   0x0825673e  ldrb r3, [r4, #9]
 *   0x08256740  ldrb.w r0, [sp, #0x1c]
 *   0x08256744  mov r2, r5
 *   0x08256746  b #0x8256720
 *   0x08256748  bl #0x8257204
 *   0x0825674c  mov r4, r0
 *   0x0825674e  cmp r0, #0
 *   0x08256750  beq #0x8256668
 *   0x08256752  ldrh r3, [r0, #6]
 *   0x08256754  movs r0, #0
 *   0x08256756  ubfx r3, r3, #2, #1
 *   0x0825675a  str r3, [sp, #0x14]
 *   0x0825675c  bl #0x8257118
 *   0x08256760  movs r2, #0
 *   0x08256762  ldr r3, [sp, #0x14]
 *   0x08256764  mov r1, r4
 *   0x08256766  mov r0, r2
 *   0x08256768  bl #0x8256094
 *   0x0825676c  b #0x8256668
 *   0x0825676e  mov r0, r4
 *   0x08256770  bl #0x82564d8
 *   0x08256774  b #0x8256668
 *   0x08256776  bl #0x8257204
 *   0x0825677a  cbnz r0, #0x8256788
 *   0x0825677c  mov r2, r0
 *   0x0825677e  ldr r1, [pc, #0x158]
 *   0x08256780  ldr r0, [pc, #0x140]
 *   0x08256782  bl #0x8309e10
 *   0x08256786  b #0x8256668
 *   0x08256788  ldr r1, [r0]
 *   0x0825678a  ldr r0, [r0, #0x14]
 *   0x0825678c  movs r2, #2
 *   0x0825678e  bl #0x8255d3c
 *   0x08256792  b #0x8256668
 *   0x08256794  bl #0x8257204
 *   0x08256798  mov r4, r0
 *   0x0825679a  bl #0x8221b84
 *   0x0825679e  cbnz r4, #0x82567a6
 *   0x082567a0  bl #0x82578a8
 *   0x082567a4  b #0x8256668
 *   0x082567a6  ldrh r3, [r4, #6]
 *   0x082567a8  ands r5, r3, #0x20
 *   0x082567ac  beq #0x82567be
 *   0x082567ae  ands r5, r3, #4
 *   0x082567b2  beq #0x82567b8
 *   0x082567b4  cmp r0, #0x40
 *   0x082567b6  beq #0x82567f6
 *   0x082567b8  clz r5, r5
 *   0x082567bc  lsrs r5, r5, #5
 *   0x082567be  ldr r3, [r4]
 *   0x082567c0  str r3, [sp, #4]
 *   0x082567c2  ldrb r3, [r4, #0x18]
 *   0x082567c4  str r3, [sp]
 *   0x082567c6  ldr r1, [pc, #0x114]
 *   0x082567c8  ldr r0, [pc, #0xf8]
 *   0x082567ca  mov r3, r5
 *   0x082567cc  movs r2, #3
 *   0x082567ce  bl #0x8309260
 *   0x082567d2  cbz r5, #0x82567da
 *   0x082567d4  ldrb r3, [r4, #0x18]
 *   0x082567d6  cmp r3, #3
 *   0x082567d8  bls #0x82567fa
 *   0x082567da  ldr r1, [r4]
 *   0x082567dc  ldr r0, [r4, #0x14]
 *   0x082567de  movs r2, #0
 *   0x082567e0  bl #0x8255d3c
 *   0x082567e4  movs r0, #0
 *   0x082567e6  bl #0x8256fe4
 *   0x082567ea  movs r0, #1
 *   0x082567ec  bl #0x8255d18
 *   0x082567f0  bl #0x825644c
 *   0x082567f4  b #0x8256668
 *   0x082567f6  movs r5, #1
 *   0x082567f8  b #0x82567be
 *   0x082567fa  movs r0, #1
 *   0x082567fc  bl #0x8255d18
 *   0x08256800  ldrh r3, [r4, #6]
 *   0x08256802  lsls r5, r3, #0x1d
 *   0x08256804  bpl #0x825680c
 *   0x08256806  movs r0, #0x32
 *   0x08256808  bl #0x8309510
 *   0x0825680c  movs r1, #0
 *   0x0825680e  mov r0, r4
 *   0x08256810  bl #0x8255f08
 *   0x08256814  b #0x8256668
 *   0x08256816  cbnz r4, #0x8256826
 *   0x08256818  ldr r1, [pc, #0xc4]
 *   0x0825681a  movw r2, #0x23d
 *   0x0825681e  add.w r0, r1, #0x53
 *   0x08256822  bl #0x8267e20
 *   0x08256826  mov r0, r4
 *   0x08256828  bl #0x8257bec
 *   0x0825682c  b #0x8256684
 *   0x0825682e  mov r0, r4
 *   0x08256830  bl #0x825650c
 *   0x08256834  b #0x8256668
 *   0x08256836  mov r0, r4
 *   0x08256838  bl #0x8256570
 *   0x0825683c  b #0x8256668
 *   0x0825683e  mov r0, r4
 *   0x08256840  bl #0x82565b8
 *   0x08256844  b #0x8256668
 *   0x08256846  bl #0x8257204
 *   0x0825684a  mov r4, r0
 *   0x0825684c  bl #0x8257d4c
 *   0x08256850  cmp r4, #0
 *   0x08256852  beq.w #0x8256668
 *   0x08256856  ldrb r3, [r4, #0x18]
 *   0x08256858  str r3, [sp]
 *   0x0825685a  ldrb r3, [r6]
 *   0x0825685c  ldr r1, [pc, #0x84]
 *   0x0825685e  ldr r0, [pc, #0x64]
 *   0x08256860  movs r2, #2
 *   0x08256862  bl #0x8309260
 *   0x08256866  ldrb r3, [r4, #0x18]
 *   0x08256868  subs r2, r3, #1
 *   0x0825686a  cmp r2, #1
 *   0x0825686c  bhi #0x825688e
 *   0x0825686e  bl #0x825795c
 *   0x08256872  cmp r0, #7
 *   0x08256874  bne #0x825687e
 *   0x08256876  movs r0, #4
 *   0x08256878  bl #0x8255d18
 *   0x0825687c  b #0x8256668
 *   0x0825687e  ldrb r1, [r4, #0x18]
 *   0x08256880  subs r0, r1, #1
 *   0x08256882  rsbs r1, r0, #0
 *   0x08256884  adcs r1, r0
 *   0x08256886  mov r0, r4
 *   0x08256888  bl #0x8255e14
 *   0x0825688c  b #0x8256668
 *   0x0825688e  subs r3, #4
 *   0x08256890  cmp r3, #1
 *   0x08256892  bhi.w #0x8256668
 *   0x08256896  bl #0x825795c
 *   0x0825689a  cmp r0, #7
 *   0x0825689c  beq #0x8256876
 *   0x0825689e  ldrb r2, [r4, #0x18]
 *   0x082568a0  subs r1, r2, #5
 *   0x082568a2  rsbs r2, r1, #0
 *   0x082568a4  adcs r2, r1
 *   0x082568a6  movs r0, #0
 *   0x082568a8  mov r1, r4
 *   0x082568aa  bl #0x8256030
 *   0x082568ae  b #0x8256668
 *   0x082568b0  bl #0x8257204
 *   0x082568b4  mov r4, r0
 *   0x082568b6  cbnz r0, #0x82568e8
 *   0x082568b8  movs r0, #1
 *   0x082568ba  b #0x8256878
 *   0x082568e8  ldrb r3, [r0, #0x18]
 *   0x082568ea  str r3, [sp]
 *   0x082568ec  ldrb r3, [r6]
 *   0x082568ee  ldr r1, [pc, #0xa8]
 *   0x082568f0  ldr r0, [pc, #0xa8]
 *   0x082568f2  movs r2, #2
 *   0x082568f4  bl #0x8309260
 *   0x082568f8  ldrb r3, [r4, #0x18]
 *   0x082568fa  subs r2, r3, #1
 *   0x082568fc  cmp r2, #1
 *   0x082568fe  bhi #0x8256966
 *   0x08256900  ldr r1, [r4]
 *   0x08256902  ldr r0, [r4, #0x14]
 *   0x08256904  movs r2, #6
 *   0x08256906  bl #0x8255d3c
 *   0x0825690a  ldrh r3, [r4, #6]
 *   0x0825690c  ldr r1, [pc, #0x90]
 *   0x0825690e  ldr r0, [pc, #0x8c]
 *   0x08256910  movs r2, #1
 *   0x08256912  bl #0x8309260
 *   0x08256916  ldrh r1, [r4, #6]
 *   0x08256918  lsls r3, r1, #0x1c
 *   0x0825691a  bpl #0x8256934
 *   0x0825691c  movs r0, #0
 *   0x0825691e  bl #0x8256fe4
 *   0x08256922  movs r0, #1
 *   0x08256924  bl #0x8255d18
 *   0x08256928  movs r2, #0
 *   0x0825692a  movs r1, #0xc
 *   0x0825692c  mov r0, r2
 *   0x0825692e  bl #0x8255ca0
 *   0x08256932  b #0x8256668
 *   0x08256934  ands r1, r1, #0x20
 *   0x08256938  beq #0x825695e
 *   0x0825693a  add r1, sp, #0x1c
 *   0x0825693c  movs r0, #1
 *   0x0825693e  bl #0x830a0c0
 *   0x08256942  ldrb r3, [r4, #0x18]
 *   0x08256944  ldr r1, [sp, #0x1c]
 *   0x08256946  cmp r3, #2
 *   0x08256948  ittet eq
 *   0x0825694a  ldrh r3, [r4, #8]
 *   0x0825694c  mov.w r2, #0x3e8
 *   0x08256950  add.w r1, r1, #0x92000
 *   0x08256954  mla r1, r2, r3, r1
 *   0x08256958  it ne
 *   0x0825695a  add.w r1, r1, #0x7c0
 *   0x0825695e  mov r0, r4
 *   0x08256960  bl #0x8255d94
 *   0x08256964  b #0x8256668
 *   0x08256966  subs r3, #4
 *   0x08256968  cmp r3, #1
 *   0x0825696a  bhi.w #0x8256668
 *   0x0825696e  ldr r1, [r4]
 *   0x08256970  ldr r0, [r4, #0x14]
 *   0x08256972  movs r2, #7
 *   0x08256974  bl #0x8255d3c
 *   0x08256978  movs r2, #0
 *   0x0825697a  add.w r1, r4, #0x18
 *   0x0825697e  mov r0, r2
 *   0x08256980  bl #0x8255fd8
 *   0x08256984  b #0x8256668
 *   0x08256986  bl #0x8257d84
 *   0x0825698a  ldrb r3, [r6]
 *   0x0825698c  cmp r3, #4
 *   0x0825698e  bne.w #0x8256668
 *   0x08256992  movs r0, #5
 *   0x08256994  b #0x8256878
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255ca0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255d18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255d3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255d94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255e14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255f08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255fd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256094(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825644c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082564c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082564d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825650c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256570(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082565b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256fe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082570e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082570ee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257118(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257188(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082571dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257204(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082578a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825795c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257bec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257c64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257d4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257d84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309510(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08256620(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08256620;
L08256620:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x1423B048u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = r0;
    r4 = r1;
    if (r3 == 0) goto L08256668;
L0825662e:
    r3 = r0;
    r1 = 0x060B2198u;
    r0 = 0x08338F98u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Eu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08256668;
L08256640:
    switch (r5) {
    case 0: goto L08256662;
    case 1: goto L0825666c;
    case 2: goto L08256816;
    case 3: goto L082566a6;
    case 4: goto L08256748;
    case 5: goto L0825676e;
    case 6: goto L08256776;
    case 7: goto L08256794;
    case 8: goto L0825682e;
    case 9: goto L08256836;
    case 10: goto L0825683e;
    case 11: goto L082567f0;
    case 12: goto L08256846;
    case 13: goto L082568b0;
    case 14: goto L08256986;
    default: return r0; }
L08256662:
    r0 = r4;
    r0 = ext_082564c4(r0, r1, r2, r3);
L08256668:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825666c:
    if (r4 != 0) goto L0825667c;
L0825666e:
    r1 = 0x060B21CEu;
    r2 = 0x00000220u;
    r0 = r1 + 0x00000053u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0825667c:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = ext_082571dc(r0, r1, r2, r3);
    if (r0 != 0) goto L0825668c;
L08256684:
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L08256668;
L0825668c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08256684;
L08256694:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint32_t)r3;
    goto L08256684;
L082566a6:
    r0 = ext_08257204(r0, r1, r2, r3);
    r5 = r0;
    if (r4 != 0) goto L082566bc;
L082566ae:
    r1 = 0x060B2223u;
    r2 = 0x0252u;
    r0 = r1 + 0x00000053u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082566bc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060B2278u;
    r0 = 0x08338F98u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256684;
L082566d8:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r6 == 0) goto L082566e6;
L082566dc:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_08257c64(r0, r1, r2, r3);
    goto L08256684;
L082566e6:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    r2 = 0xFFFCu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08256726;
L082566f4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = 0x08338F98u;
    r1 = 0x060B22D2u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256712;
L0825670c:
    r0 = ext_082570e8(r0, r1, r2, r3);
    goto L08256684;
L08256712:
    r0 = r3;
    r0 = ext_082570ee(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r2 = r6;
    r1 = r5;
    r0 = r6;
L08256720:
    r0 = ext_08256094(r0, r1, r2, r3);
    goto L08256684;
L08256726:
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000001Cu;
    r0 = ext_08257188(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08256684;
L08256732:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082571dc(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256684;
L0825673e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r0 = *(volatile uint8_t *)((_frame + 1004));
    r2 = r5;
    goto L08256720;
L08256748:
    r0 = ext_08257204(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256668;
L08256752:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 >> 2) & 0x00000001u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = ext_08257118(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 996));
    r1 = r4;
    r0 = r2;
    r0 = ext_08256094(r0, r1, r2, r3);
    goto L08256668;
L0825676e:
    r0 = r4;
    r0 = ext_082564d8(r0, r1, r2, r3);
    goto L08256668;
L08256776:
    r0 = ext_08257204(r0, r1, r2, r3);
    if (r0 != 0) goto L08256788;
L0825677c:
    r2 = r0;
    r1 = 0x060B2314u;
    r0 = 0x08338F98u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L08256668;
L08256788:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d3c(r0, r1, r2, r3);
    goto L08256668;
L08256794:
    r0 = ext_08257204(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08221b84(r0, r1, r2, r3);
    if (r4 != 0) goto L082567a6;
L082567a0:
    r0 = ext_082578a8(r0, r1, r2, r3);
    goto L08256668;
L082567a6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r5 = (r3 & 0x00000020u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082567be;
L082567ae:
    r5 = (r3 & 0x00000004u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082567b8;
L082567b4:
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082567f6;
L082567b8:
    r5 = r5 ? (uint32_t)__builtin_clz(r5) : 32u;
    r5 = sh_lsr(r5, 0x00000005u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082567be:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x060B235Du;
    r0 = 0x08338F98u;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 == 0) goto L082567da;
L082567d4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082567fa;
L082567da:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d3c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08256fe4(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d18(r0, r1, r2, r3);
L082567f0:
    r0 = ext_0825644c(r0, r1, r2, r3);
    goto L08256668;
L082567f6:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082567be;
L082567fa:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d18(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r5 = sh_lsl(r3, 0x0000001Du);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0825680c;
L08256806:
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309510(r0, r1, r2, r3);
L0825680c:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08255f08(r0, r1, r2, r3);
    goto L08256668;
L08256816:
    if (r4 != 0) goto L08256826;
L08256818:
    r1 = 0x060B23B1u;
    r2 = 0x023Du;
    r0 = r1 + 0x00000053u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08256826:
    r0 = r4;
    r0 = ext_08257bec(r0, r1, r2, r3);
    goto L08256684;
L0825682e:
    r0 = r4;
    r0 = ext_0825650c(r0, r1, r2, r3);
    goto L08256668;
L08256836:
    r0 = r4;
    r0 = ext_08256570(r0, r1, r2, r3);
    goto L08256668;
L0825683e:
    r0 = r4;
    r0 = ext_082565b8(r0, r1, r2, r3);
    goto L08256668;
L08256846:
    r0 = ext_08257204(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08257d4c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256668;
L08256856:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x060B2406u;
    r0 = 0x08338F98u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825688e;
L0825686e:
    r0 = ext_0825795c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000007u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825687e;
L08256876:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08256878:
    r0 = ext_08255d18(r0, r1, r2, r3);
    goto L08256668;
L0825687e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r4;
    r0 = ext_08255e14(r0, r1, r2, r3);
    goto L08256668;
L0825688e:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08256668;
L08256896:
    r0 = ext_0825795c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000007u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256876;
L0825689e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r2) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_08256030(r0, r1, r2, r3);
    goto L08256668;
L082568b0:
    r0 = ext_08257204(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082568e8;
L082568b8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08256878;
L082568e8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x060B245Au;
    r0 = 0x08338F98u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08256966;
L08256900:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d3c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = 0x060B24AEu;
    r0 = 0x08338F98u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r3 = sh_lsl(r1, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08256934;
L0825691c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08256fe4(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d18(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r0 = ext_08255ca0(r0, r1, r2, r3);
    goto L08256668;
L08256934:
    r1 = (r1 & 0x00000020u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825695e;
L0825693a:
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000001Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    }
    if (fZ) {
        r2 = 0x000003E8u;
    }
    if (!fZ) {
        r1 = r1 + 0x00092000u;
    }
    if (fZ) {
        r1 = r2 * r3 + r1;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r1 + 0x000007C0u;
    }
L0825695e:
    r0 = r4;
    r0 = ext_08255d94(r0, r1, r2, r3);
    goto L08256668;
L08256966:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08256668;
L0825696e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d3c(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000018u;
    r0 = r2;
    r0 = ext_08255fd8(r0, r1, r2, r3);
    goto L08256668;
L08256986:
    r0 = ext_08257d84(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08256668;
L08256992:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08256878;
    return r0;
}
