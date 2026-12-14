/*
 * func_08299854 — S865 CM4 image, flash 0x08299854, 692 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08299854  push {r4, lr}
 *   0x08299856  ldr r2, [pc, #0x2b0]
 *   0x08299858  ldr r4, [pc, #0x2b0]
 *   0x0829985a  ldr r3, [r2]
 *   0x0829985c  ldr r0, [pc, #0x2b0]
 *   0x0829985e  ands r3, r4
 *   0x08299860  orr r3, r3, #0x370000
 *   0x08299864  str r3, [r2]
 *   0x08299866  ldr r1, [r2]
 *   0x08299868  ldr r3, [pc, #0x2a8]
 *   0x0829986a  ands r1, r0
 *   0x0829986c  orr r1, r1, #0x57
 *   0x08299870  str r1, [r2]
 *   0x08299872  ldr r1, [r3]
 *   0x08299874  ands r1, r4
 *   0x08299876  orr r1, r1, #0x1fa0000
 *   0x0829987a  str r1, [r3]
 *   0x0829987c  ldr r1, [r3]
 *   0x0829987e  ands r1, r0
 *   0x08299880  orr r1, r1, #0x16
 *   0x08299884  str r1, [r3]
 *   0x08299886  ldr r1, [pc, #0x290]
 *   0x08299888  ldr r2, [r1]
 *   0x0829988a  ands r2, r4
 *   0x0829988c  orr r2, r2, #0x870000
 *   0x08299890  str r2, [r1]
 *   0x08299892  ldr r3, [r1]
 *   0x08299894  ands r3, r0
 *   0x08299896  orr r3, r3, #0x76
 *   0x0829989a  str r3, [r1]
 *   0x0829989c  ldr r3, [pc, #0x27c]
 *   0x0829989e  ldr r2, [r3]
 *   0x082998a0  bic r2, r2, #0xff000000
 *   0x082998a4  orr r2, r2, #0x90000000
 *   0x082998a8  str r2, [r3]
 *   0x082998aa  ldr r2, [r3]
 *   0x082998ac  bic r2, r2, #0xff0000
 *   0x082998b0  orr r2, r2, #0x7b0000
 *   0x082998b4  str r2, [r3]
 *   0x082998b6  ldr r2, [r3]
 *   0x082998b8  bic r2, r2, #0xff00
 *   0x082998bc  orr r2, r2, #0x3500
 *   0x082998c0  str r2, [r3]
 *   0x082998c2  ldr r2, [r3]
 *   0x082998c4  bic r2, r2, #0xff
 *   0x082998c8  orr r2, r2, #0x5a
 *   0x082998cc  str r2, [r3]
 *   0x082998ce  ldr.w r2, [r3, #0x130]
 *   0x082998d2  bic r2, r2, #0xff000000
 *   0x082998d6  orr r2, r2, #0x90000000
 *   0x082998da  str.w r2, [r3, #0x130]
 *   0x082998de  ldr.w r2, [r3, #0x130]
 *   0x082998e2  bic r2, r2, #0xff0000
 *   0x082998e6  orr r2, r2, #0x7b0000
 *   0x082998ea  str.w r2, [r3, #0x130]
 *   0x082998ee  ldr.w r2, [r3, #0x130]
 *   0x082998f2  bic r2, r2, #0xff00
 *   0x082998f6  orr r2, r2, #0x5a00
 *   0x082998fa  str.w r2, [r3, #0x130]
 *   0x082998fe  ldr.w r2, [r3, #0x130]
 *   0x08299902  bic r2, r2, #0xff
 *   0x08299906  orr r2, r2, #0x7b
 *   0x0829990a  str.w r2, [r3, #0x130]
 *   0x0829990e  ldr r2, [pc, #0x210]
 *   0x08299910  ldr r3, [r2]
 *   0x08299912  bic r3, r3, #0xff
 *   0x08299916  orr r3, r3, #0xb3
 *   0x0829991a  str r3, [r2]
 *   0x0829991c  ldr r3, [pc, #0x204]
 *   0x0829991e  ldr r2, [r3]
 *   0x08299920  bic r2, r2, #0xff000000
 *   0x08299924  orr r2, r2, #0x7c000000
 *   0x08299928  str r2, [r3]
 *   0x0829992a  ldr r2, [r3]
 *   0x0829992c  bic r2, r2, #0xff0000
 *   0x08299930  orr r2, r2, #0x6b0000
 *   0x08299934  str r2, [r3]
 *   0x08299936  ldr r2, [r3]
 *   0x08299938  bic r2, r2, #0xff00
 *   0x0829993c  orr r2, r2, #0x2500
 *   0x08299940  str r2, [r3]
 *   0x08299942  ldr r2, [r3]
 *   0x08299944  bic r2, r2, #0xff
 *   0x08299948  orr r2, r2, #0x44
 *   0x0829994c  str r2, [r3]
 *   0x0829994e  ldr.w r2, [r3, #0x150]
 *   0x08299952  bic r2, r2, #0xff000000
 *   0x08299956  orr r2, r2, #0x7b000000
 *   0x0829995a  str.w r2, [r3, #0x150]
 *   0x0829995e  ldr.w r2, [r3, #0x150]
 *   0x08299962  bic r2, r2, #0xff0000
 *   0x08299966  orr r2, r2, #0x6b0000
 *   0x0829996a  str.w r2, [r3, #0x150]
 *   0x0829996e  ldr.w r2, [r3, #0x150]
 *   0x08299972  bic r2, r2, #0xff00
 *   0x08299976  orr r2, r2, #0x4400
 *   0x0829997a  str.w r2, [r3, #0x150]
 *   0x0829997e  ldr.w r2, [r3, #0x150]
 *   0x08299982  bic r2, r2, #0xff
 *   0x08299986  orr r2, r2, #0x25
 *   0x0829998a  str.w r2, [r3, #0x150]
 *   0x0829998e  ldr r2, [pc, #0x198]
 *   0x08299990  ldr r3, [r2]
 *   0x08299992  bic r3, r3, #0xff0000
 *   0x08299996  orr r3, r3, #0x9f0000
 *   0x0829999a  str r3, [r2]
 *   0x0829999c  ldr r3, [r2]
 *   0x0829999e  bic r3, r3, #0xff
 *   0x082999a2  orr r3, r3, #0xb3
 *   0x082999a6  str r3, [r2]
 *   0x082999a8  ldr r3, [pc, #0x180]
 *   0x082999aa  ldr r2, [r3]
 *   0x082999ac  bic r2, r2, #0x1f0000
 *   0x082999b0  str r2, [r3]
 *   0x082999b2  ldr r2, [r3]
 *   0x082999b4  bic r2, r2, #0x7c00
 *   0x082999b8  str r2, [r3]
 *   0x082999ba  ldr r2, [r3]
 *   0x082999bc  bic r2, r2, #0x3e0
 *   0x082999c0  orr r2, r2, #0x220
 *   0x082999c4  str r2, [r3]
 *   0x082999c6  ldr r2, [r3]
 *   0x082999c8  bic r2, r2, #0x1f
 *   0x082999cc  str r2, [r3]
 *   0x082999ce  ldr r2, [r3, #4]
 *   0x082999d0  bic r2, r2, #0x3e00000
 *   0x082999d4  orr r2, r2, #0x2800000
 *   0x082999d8  str r2, [r3, #4]
 *   0x082999da  ldr r2, [r3, #4]
 *   0x082999dc  bic r2, r2, #0x1f0000
 *   0x082999e0  orr r2, r2, #0x140000
 *   0x082999e4  str r2, [r3, #4]
 *   0x082999e6  ldr r2, [r3, #4]
 *   0x082999e8  bic r2, r2, #0x7c00
 *   0x082999ec  orr r2, r2, #0x5000
 *   0x082999f0  str r2, [r3, #4]
 *   0x082999f2  ldr r2, [r3, #4]
 *   0x082999f4  bic r2, r2, #0x3e0
 *   0x082999f8  orr r2, r2, #0x280
 *   0x082999fc  str r2, [r3, #4]
 *   0x082999fe  ldr r2, [r3, #4]
 *   0x08299a00  bic r2, r2, #0x1f
 *   0x08299a04  orr r2, r2, #0x14
 *   0x08299a08  str r2, [r3, #4]
 *   0x08299a0a  ldr r2, [pc, #0x124]
 *   0x08299a0c  ldr r3, [r2]
 *   0x08299a0e  bic r3, r3, #0x7f0000
 *   0x08299a12  orr r3, r3, #0x460000
 *   0x08299a16  str r3, [r2]
 *   0x08299a18  ldr r3, [pc, #0x118]
 *   0x08299a1a  ldr r2, [r3]
 *   0x08299a1c  bic r2, r2, #0xff000000
 *   0x08299a20  orr r2, r2, #0x90000000
 *   0x08299a24  str r2, [r3]
 *   0x08299a26  ldr r2, [r3]
 *   0x08299a28  bic r2, r2, #0xff0000
 *   0x08299a2c  orr r2, r2, #0x7b0000
 *   0x08299a30  str r2, [r3]
 *   0x08299a32  ldr r2, [r3]
 *   0x08299a34  bic r2, r2, #0xff00
 *   0x08299a38  orr r2, r2, #0x3500
 *   0x08299a3c  str r2, [r3]
 *   0x08299a3e  ldr r2, [r3]
 *   0x08299a40  bic r2, r2, #0xff
 *   0x08299a44  orr r2, r2, #0x5a
 *   0x08299a48  str r2, [r3]
 *   0x08299a4a  ldr r2, [r3, #4]
 *   0x08299a4c  bic r2, r2, #0xff000000
 *   0x08299a50  orr r2, r2, #0x7c000000
 *   0x08299a54  str r2, [r3, #4]
 *   0x08299a56  ldr r2, [r3, #4]
 *   0x08299a58  bic r2, r2, #0xff0000
 *   0x08299a5c  orr r2, r2, #0x6b0000
 *   0x08299a60  str r2, [r3, #4]
 *   0x08299a62  ldr r2, [r3, #4]
 *   0x08299a64  bic r2, r2, #0xff00
 *   0x08299a68  orr r2, r2, #0x2500
 *   0x08299a6c  str r2, [r3, #4]
 *   0x08299a6e  ldr r2, [r3, #4]
 *   0x08299a70  bic r2, r2, #0xff
 *   0x08299a74  orr r2, r2, #0x44
 *   0x08299a78  str r2, [r3, #4]
 *   0x08299a7a  ldr r2, [r3, #8]
 *   0x08299a7c  bic r2, r2, #0xff000000
 *   0x08299a80  orr r2, r2, #0x90000000
 *   0x08299a84  str r2, [r3, #8]
 *   0x08299a86  ldr r2, [r3, #8]
 *   0x08299a88  bic r2, r2, #0xff0000
 *   0x08299a8c  orr r2, r2, #0x7b0000
 *   0x08299a90  str r2, [r3, #8]
 *   0x08299a92  ldr r2, [r3, #8]
 *   0x08299a94  bic r2, r2, #0xff00
 *   0x08299a98  orr r2, r2, #0x5a00
 *   0x08299a9c  str r2, [r3, #8]
 *   0x08299a9e  ldr r2, [r3, #8]
 *   0x08299aa0  bic r2, r2, #0xff
 *   0x08299aa4  orr r2, r2, #0x7b
 *   0x08299aa8  str r2, [r3, #8]
 *   0x08299aaa  ldr r2, [pc, #0x8c]
 *   0x08299aac  adds r3, #4
 *   0x08299aae  ldr r3, [r2]
 *   0x08299ab0  bic r3, r3, #0xff
 *   0x08299ab4  orr r3, r3, #0xb3
 *   0x08299ab8  str r3, [r2]
 *   0x08299aba  ldr r3, [pc, #0x80]
 *   0x08299abc  ldr r2, [r3]
 *   0x08299abe  bic r2, r2, #0xff000000
 *   0x08299ac2  orr r2, r2, #0x7b000000
 *   0x08299ac6  str r2, [r3]
 *   0x08299ac8  ldr r2, [r3]
 *   0x08299aca  bic r2, r2, #0xff0000
 *   0x08299ace  orr r2, r2, #0x6b0000
 *   0x08299ad2  str r2, [r3]
 *   0x08299ad4  ldr r2, [r3]
 *   0x08299ad6  bic r2, r2, #0xff00
 *   0x08299ada  orr r2, r2, #0x4400
 *   0x08299ade  str r2, [r3]
 *   0x08299ae0  ldr r2, [r3]
 *   0x08299ae2  bic r2, r2, #0xff
 *   0x08299ae6  orr r2, r2, #0x25
 *   0x08299aea  str r2, [r3]
 *   0x08299aec  ldr r2, [pc, #0x50]
 *   0x08299aee  ldr r3, [r2]
 *   0x08299af0  bic r3, r3, #0xff0000
 *   0x08299af4  orr r3, r3, #0x9f0000
 *   0x08299af8  str r3, [r2]
 *   0x08299afa  ldr r3, [r2]
 *   0x08299afc  bic r3, r3, #0xff
 *   0x08299b00  orr r3, r3, #0xb3
 *   0x08299b04  str r3, [r2]
 *   0x08299b06  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08299854(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    uint32_t t4;
    uint32_t t5;
    uint32_t t6;
    uint32_t t7;
    uint32_t t8;
    uint32_t t9;
    uint32_t t10;
    uint32_t t11;
    uint32_t t12;
    uint32_t t13;
    uint32_t t14;
    uint32_t t15;
    uint32_t t16;
    uint32_t t17;
    uint32_t t18;
    uint32_t t19;
    uint32_t t20;
    uint32_t t21;
    uint32_t t22;
    uint32_t t23;
    uint32_t t24;
    uint32_t t25;
    uint32_t t26;
    uint32_t t27;
    uint32_t t28;
    uint32_t t29;
    uint32_t t30;
    uint32_t t31;
    uint32_t t32;
    uint32_t t33;
    uint32_t t34;
    uint32_t t35;
    uint32_t t36;
    uint32_t t37;
    uint32_t t38;
    uint32_t t39;
    uint32_t t40;
    uint32_t t41;
    uint32_t t42;
    uint32_t t43;
    uint32_t t44;
    uint32_t t45;
    uint32_t t46;
    uint32_t t47;
    uint32_t t48;
    uint32_t t49;
    uint32_t t50;
    uint32_t t51;
    uint32_t t52;
    uint32_t t53;
    uint32_t t54;
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000010u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000010u)) = (uint32_t)((t1 & 0xFE00FFFFu) | 0x00370000u);
    t2 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000010u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000010u)) = (uint32_t)((t2 & 0xFFFFFE00u) | 0x00000057u);
    t3 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000014u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000014u)) = (uint32_t)((t3 & 0xFE00FFFFu) | 0x01FA0000u);
    t4 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000014u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000014u)) = (uint32_t)((t4 & 0xFFFFFE00u) | 0x00000016u);
    t5 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000144u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000144u)) = (uint32_t)((t5 & 0xFE00FFFFu) | 0x00870000u);
    t6 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000144u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000144u)) = (uint32_t)((t6 & 0xFFFFFE00u) | 0x00000076u);
    t7 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u)) = (uint32_t)((t7 & ~0xFF000000u) | 0x90000000u);
    t8 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u)) = (uint32_t)((t8 & ~0x00FF0000u) | 0x007B0000u);
    t9 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u)) = (uint32_t)((t9 & ~0x0000FF00u) | 0x00003500u);
    t10 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u)) = (uint32_t)((t10 & ~0x000000FFu) | 0x0000005Au);
    t11 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304)) = (uint32_t)((t11 & ~0xFF000000u) | 0x90000000u);
    t12 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304)) = (uint32_t)((t12 & ~0x00FF0000u) | 0x007B0000u);
    t13 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304)) = (uint32_t)((t13 & ~0x0000FF00u) | 0x00005A00u);
    t14 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000018u + 304)) = (uint32_t)((t14 & ~0x000000FFu) | 0x0000007Bu);
    t15 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000168u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000168u)) = (uint32_t)((t15 & ~0x000000FFu) | 0x000000B3u);
    t16 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu)) = (uint32_t)((t16 & ~0xFF000000u) | 0x7C000000u);
    t17 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu)) = (uint32_t)((t17 & ~0x00FF0000u) | 0x006B0000u);
    t18 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu)) = (uint32_t)((t18 & ~0x0000FF00u) | 0x00002500u);
    t19 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu)) = (uint32_t)((t19 & ~0x000000FFu) | 0x00000044u);
    t20 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu + 336));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu + 336)) = (uint32_t)((t20 & ~0xFF000000u) | 0x7B000000u);
    t21 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu + 336));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu + 336)) = (uint32_t)((t21 & ~0x00FF0000u) | 0x006B0000u);
    t22 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu + 336));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu + 336)) = (uint32_t)((t22 & ~0x0000FF00u) | 0x00004400u);
    t23 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu + 336));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100001Cu + 336)) = (uint32_t)((t23 & ~0x000000FFu) | 0x00000025u);
    t24 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000184u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000184u)) = (uint32_t)((t24 & ~0x00FF0000u) | 0x009F0000u);
    t25 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000184u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000184u)) = (uint32_t)((t25 & ~0x000000FFu) | 0x000000B3u);
    t26 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u)) = (uint32_t)(t26 & ~0x001F0000u);
    t27 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u)) = (uint32_t)(t27 & ~0x00007C00u);
    t28 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u)) = (uint32_t)((t28 & ~0x000003E0u) | 0x00000220u);
    t29 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u)) = (uint32_t)(t29 & ~0x0000001Fu);
    t30 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4)) = (uint32_t)((t30 & ~0x03E00000u) | 0x02800000u);
    t31 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4)) = (uint32_t)((t31 & ~0x001F0000u) | 0x00140000u);
    t32 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4)) = (uint32_t)((t32 & ~0x00007C00u) | 0x00005000u);
    t33 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4)) = (uint32_t)((t33 & ~0x000003E0u) | 0x00000280u);
    t34 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000160u + 4)) = (uint32_t)((t34 & ~0x0000001Fu) | 0x00000014u);
    t35 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000178u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000178u)) = (uint32_t)((t35 & ~0x007F0000u) | 0x00460000u);
    t36 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu)) = (uint32_t)((t36 & ~0xFF000000u) | 0x90000000u);
    t37 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu)) = (uint32_t)((t37 & ~0x00FF0000u) | 0x007B0000u);
    t38 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu)) = (uint32_t)((t38 & ~0x0000FF00u) | 0x00003500u);
    t39 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu)) = (uint32_t)((t39 & ~0x000000FFu) | 0x0000005Au);
    t40 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 4)) = (uint32_t)((t40 & ~0xFF000000u) | 0x7C000000u);
    t41 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 4)) = (uint32_t)((t41 & ~0x00FF0000u) | 0x006B0000u);
    t42 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 4)) = (uint32_t)((t42 & ~0x0000FF00u) | 0x00002500u);
    t43 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 4)) = (uint32_t)((t43 & ~0x000000FFu) | 0x00000044u);
    t44 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 8));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 8)) = (uint32_t)((t44 & ~0xFF000000u) | 0x90000000u);
    t45 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 8));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 8)) = (uint32_t)((t45 & ~0x00FF0000u) | 0x007B0000u);
    t46 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 8));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 8)) = (uint32_t)((t46 & ~0x0000FF00u) | 0x00005A00u);
    t47 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 8));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB100033Cu + 8)) = (uint32_t)((t47 & ~0x000000FFu) | 0x0000007Bu);
    t48 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000350u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000350u)) = (uint32_t)((t48 & ~0x000000FFu) | 0x000000B3u);
    t49 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000354u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000354u)) = (uint32_t)((t49 & ~0xFF000000u) | 0x7B000000u);
    t50 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000354u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000354u)) = (uint32_t)((t50 & ~0x00FF0000u) | 0x006B0000u);
    t51 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000354u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000354u)) = (uint32_t)((t51 & ~0x0000FF00u) | 0x00004400u);
    t52 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000354u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000354u)) = (uint32_t)((t52 & ~0x000000FFu) | 0x00000025u);
    t53 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000358u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000358u)) = (uint32_t)((t53 & ~0x00FF0000u) | 0x009F0000u);
    t54 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000358u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xB1000358u)) = (uint32_t)((t54 & ~0x000000FFu) | 0x000000B3u);
    return 0xFFFFFE00u;
}
