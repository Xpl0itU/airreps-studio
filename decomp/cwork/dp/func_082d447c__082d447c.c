/*
 * func_082d447c — S865 CM4 image, flash 0x082D447C, 1018 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d447c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082d4480  ldrh r3, [r0]
 *   0x082d4482  add r3, r0
 *   0x082d4484  mov r5, r0
 *   0x082d4486  sub sp, #0x14
 *   0x082d4488  ldrb r0, [r3, #-0x3]
 *   0x082d448c  bl #0x82d0ab0
 *   0x082d4490  ldrh.w r8, [r5]
 *   0x082d4494  add r8, r5
 *   0x082d4496  mov r6, r0
 *   0x082d4498  ldrb.w r3, [r8, #4]
 *   0x082d449c  cmp r3, #0x15
 *   0x082d449e  bhi #0x82d44ca
 *   0x082d44a0  cmp r3, #7
 *   0x082d44a2  bls #0x82d44d2
 *   0x082d44a4  subs r3, #8
 *   0x082d44a6  cmp r3, #0xd
 *   0x082d44a8  bhi #0x82d44d2
 *   0x082d44aa  tbh [pc, r3, lsl #1]
 *   0x082d44ca  cmp r3, #0x41
 *   0x082d44cc  bhi #0x82d44d6
 *   0x082d44ce  cmp r3, #0x3f
 *   0x082d44d0  bhi #0x82d44da
 *   0x082d44d2  movs r4, #0
 *   0x082d44d4  b #0x82d4670
 *   0x082d44d6  cmp r3, #0x87
 *   0x082d44d8  bne #0x82d44d2
 *   0x082d44da  ldrb.w r4, [r6, #0x251]
 *   0x082d44de  cmp r4, #0
 *   0x082d44e0  bne.w #0x82d4870
 *   0x082d44e4  ldr r1, [pc, #0x344]
 *   0x082d44e6  movs r2, #1
 *   0x082d44e8  mov r0, r4
 *   0x082d44ea  bl #0x81fd344
 *   0x082d44ee  ldrh r3, [r5]
 *   0x082d44f0  add r3, r5
 *   0x082d44f2  add.w r1, r6, #0x2b0
 *   0x082d44f6  ldrb r3, [r3, #4]
 *   0x082d44f8  cmp r3, #0x40
 *   0x082d44fa  bne.w #0x82d4800
 *   0x082d44fe  movs r0, #1
 *   0x082d4500  str r1, [sp, #0xc]
 *   0x082d4502  bl #0x81fd28a
 *   0x082d4506  ldr r1, [sp, #0xc]
 *   0x082d4508  movs r0, #0x4a
 *   0x082d450a  bl #0x82d2fdc
 *   0x082d450e  cmp r0, #0
 *   0x082d4510  bne.w #0x82d47ee
 *   0x082d4514  mov r2, r5
 *   0x082d4516  movs r1, #0x4a
 *   0x082d4518  mov r0, r6
 *   0x082d451a  bl #0x82d0d90
 *   0x082d451e  ldr r3, [pc, #0x310]
 *   0x082d4520  movs r2, #1
 *   0x082d4522  strb.w r2, [r3, #0x56]
 *   0x082d4526  b #0x82d44d2
 *   0x082d4528  ldr.w sb, [r0, #0x2ac]
 *   0x082d452c  cmp.w sb, #0
 *   0x082d4530  beq #0x82d453a
 *   0x082d4532  ldr r1, [pc, #0x300]
 *   0x082d4534  movs r2, #0
 *   0x082d4536  mov r0, r2
 *   0x082d4538  b #0x82d4570
 *   0x082d453a  ldr.w sl, [pc, #0x2f4]
 *   0x082d453e  ldrb.w r4, [sl, #0x81]
 *   0x082d4542  cmp r4, #1
 *   0x082d4544  bne #0x82d4564
 *   0x082d4546  ldr.w r3, [sl, #0x38]
 *   0x082d454a  movs r2, #0x13
 *   0x082d454c  ldrb r0, [r3, #4]
 *   0x082d454e  mov r1, sb
 *   0x082d4550  bl #0x829b564
 *   0x082d4554  cmp r0, #0
 *   0x082d4556  beq.w #0x82d4670
 *   0x082d455a  ldr r1, [pc, #0x2dc]
 *   0x082d455c  strb.w sb, [sl, #0x81]
 *   0x082d4560  mov r2, sb
 *   0x082d4562  b #0x82d4536
 *   0x082d4564  bl #0x82d068c
 *   0x082d4568  mov r7, r0
 *   0x082d456a  cbnz r0, #0x82d457c
 *   0x082d456c  ldr r1, [pc, #0x2cc]
 *   0x082d456e  mov r2, r0
 *   0x082d4570  bl #0x81fd344
 *   0x082d4574  mov r0, r5
 *   0x082d4576  bl #0x8309150
 *   0x082d457a  b #0x82d44d2
 *   0x082d457c  ldr.w fp, [pc, #0x2ec]
 *   0x082d4580  str r6, [r0, #4]
 *   0x082d4582  movs r4, #3
 *   0x082d4584  strb r4, [r0]
 *   0x082d4586  ldrb.w r3, [fp, #0x142]
 *   0x082d458a  str.w r0, [r6, #0x2ac]
 *   0x082d458e  str r3, [sp]
 *   0x082d4590  ldrh.w r3, [r8, #0x19]
 *   0x082d4594  ldr r1, [pc, #0x2a8]
 *   0x082d4596  movs r2, #2
 *   0x082d4598  mov r0, sb
 *   0x082d459a  bl #0x81fd344
 *   0x082d459e  ldrh.w r3, [r8, #0x19]
 *   0x082d45a2  strb.w r3, [fp, #0x142]
 *   0x082d45a6  mov r1, r4
 *   0x082d45a8  mov r0, r7
 *   0x082d45aa  bl #0x82d17e0
 *   0x082d45ae  str r0, [r7, #8]
 *   0x082d45b0  ldrh r3, [r0]
 *   0x082d45b2  strh.w r3, [sl, #0x36]
 *   0x082d45b6  ldr r3, [r7, #8]
 *   0x082d45b8  cbnz r3, #0x82d45c6
 *   0x082d45ba  ldr r1, [pc, #0x288]
 *   0x082d45bc  ldr r0, [pc, #0x288]
 *   0x082d45be  movw r2, #0x141
 *   0x082d45c2  bl #0x8267dd4
 *   0x082d45c6  movs r3, #1
 *   0x082d45c8  strb.w r3, [r7, #0x31]
 *   0x082d45cc  ldrb.w r3, [r8, #0x14]
 *   0x082d45d0  strb r3, [r7, #0x18]
 *   0x082d45d2  ldrb.w r3, [r8, #0xc]
 *   0x082d45d6  strb r3, [r7, #0xe]
 *   0x082d45d8  ldr.w r3, [r8, #8]
 *   0x082d45dc  str r3, [r7, #0x1c]
 *   0x082d45de  ldrb.w r3, [r8, #0x15]
 *   0x082d45e2  strb r3, [r7, #0xc]
 *   0x082d45e4  ldrb.w r3, [r8, #0xd]
 *   0x082d45e8  strb r3, [r7, #0x11]
 *   0x082d45ea  ldrh.w r3, [r8, #0x12]
 *   0x082d45ee  strh r3, [r7, #0x16]
 *   0x082d45f0  ldrb.w r3, [r8, #0x11]
 *   0x082d45f4  strb r3, [r7, #0x13]
 *   0x082d45f6  ldrh.w r3, [r8, #0xf]
 *   0x082d45fa  strh r3, [r7, #0x14]
 *   0x082d45fc  ldrb.w r3, [r8, #0xe]
 *   0x082d4600  strb r3, [r7, #0x12]
 *   0x082d4602  ldrb.w r3, [r8, #0x16]
 *   0x082d4606  strb r3, [r7, #0xd]
 *   0x082d4608  ldrb.w r3, [r8, #0x17]
 *   0x082d460c  strb r3, [r7, #0xf]
 *   0x082d460e  ldrb.w r3, [r8, #0x18]
 *   0x082d4612  strb r3, [r7, #0x10]
 *   0x082d4614  mov r8, r5
 *   0x082d4616  movs r3, #0xff
 *   0x082d4618  strb.w r3, [r7, #0x34]
 *   0x082d461c  movs r3, #0xc
 *   0x082d461e  strh r3, [r8], #0xc
 *   0x082d4622  movs r3, #0x2c
 *   0x082d4624  strb r3, [r5, #0xc]
 *   0x082d4626  movs r4, #0
 *   0x082d4628  movs r3, #0x11
 *   0x082d462a  strb.w r3, [r8, #1]
 *   0x082d462e  strb.w r4, [r8, #2]
 *   0x082d4632  ldr r3, [r7, #8]
 *   0x082d4634  movs r2, #6
 *   0x082d4636  ldrh r3, [r3]
 *   0x082d4638  strh.w r3, [r8, #3]
 *   0x082d463c  adds r1, r6, r2
 *   0x082d463e  add.w r0, r5, #0x11
 *   0x082d4642  bl #0x8309de0
 *   0x082d4646  movs r3, #2
 *   0x082d4648  strb.w r3, [r8, #0xb]
 *   0x082d464c  ldrb r3, [r7, #0xe]
 *   0x082d464e  strb.w r3, [r8, #0xc]
 *   0x082d4652  ldrb r3, [r7, #0x11]
 *   0x082d4654  strb.w r3, [r8, #0xd]
 *   0x082d4658  ldrh r3, [r7, #0x16]
 *   0x082d465a  strh.w r3, [r8, #0xe]
 *   0x082d465e  ldrh r3, [r7, #0x14]
 *   0x082d4660  strh.w r3, [r8, #0x10]
 *   0x082d4664  ldrb r3, [r7, #0x18]
 *   0x082d4666  strb.w r3, [r8, #0x12]
 *   0x082d466a  mov r0, r5
 *   0x082d466c  bl #0x82abc2c
 *   0x082d4670  mov r0, r4
 *   0x082d4672  add sp, #0x14
 *   0x082d4674  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082d4678  ldr.w sl, [r0, #0x2ac]
 *   0x082d467c  cmp.w sl, #0
 *   0x082d4680  bne.w #0x82d44d2
 *   0x082d4684  bl #0x82d068c
 *   0x082d4688  mov r7, r0
 *   0x082d468a  cmp r0, #0
 *   0x082d468c  beq.w #0x82d44d2
 *   0x082d4690  movs r4, #2
 *   0x082d4692  ldr.w sb, [pc, #0x1d8]
 *   0x082d4696  strb r4, [r0]
 *   0x082d4698  str r6, [r0, #4]
 *   0x082d469a  ldrb.w r3, [sb, #0x142]
 *   0x082d469e  str.w r0, [r6, #0x2ac]
 *   0x082d46a2  str r3, [sp]
 *   0x082d46a4  ldrh.w r3, [r8, #0x12]
 *   0x082d46a8  ldr r1, [pc, #0x1a0]
 *   0x082d46aa  mov r2, r4
 *   0x082d46ac  mov r0, sl
 *   0x082d46ae  bl #0x81fd344
 *   0x082d46b2  ldrh.w r3, [r8, #0x12]
 *   0x082d46b6  strb.w r3, [sb, #0x142]
 *   0x082d46ba  mov r1, r4
 *   0x082d46bc  mov r0, r7
 *   0x082d46be  bl #0x82d17e0
 *   0x082d46c2  str r0, [r7, #8]
 *   0x082d46c4  cbnz r0, #0x82d46d2
 *   0x082d46c6  ldr r1, [pc, #0x17c]
 *   0x082d46c8  ldr r0, [pc, #0x17c]
 *   0x082d46ca  movw r2, #0x17f
 *   0x082d46ce  bl #0x8267dd4
 *   0x082d46d2  ldr r3, [r7, #8]
 *   0x082d46d4  ldrh r2, [r3]
 *   0x082d46d6  ldr r3, [pc, #0x158]
 *   0x082d46d8  strh r2, [r3, #0x36]
 *   0x082d46da  movs r3, #1
 *   0x082d46dc  strb.w r3, [r7, #0x31]
 *   0x082d46e0  ldrb.w r3, [r8, #8]
 *   0x082d46e4  strb r3, [r7, #0xd]
 *   0x082d46e6  ldr.w r3, [r8, #0xb]
 *   0x082d46ea  str r3, [r7, #0x14]
 *   0x082d46ec  ldrb.w r3, [r8, #9]
 *   0x082d46f0  strb r3, [r7, #0x10]
 *   0x082d46f2  ldrb.w r3, [r8, #0xa]
 *   0x082d46f6  strb r3, [r7, #0x11]
 *   0x082d46f8  ldrb.w r3, [r8, #0xf]
 *   0x082d46fc  strb r3, [r7, #0xc]
 *   0x082d46fe  ldrb.w r3, [r8, #0x10]
 *   0x082d4702  strb r3, [r7, #0xe]
 *   0x082d4704  ldrb.w r3, [r8, #0x11]
 *   0x082d4708  strb r3, [r7, #0xf]
 *   0x082d470a  mov r8, r5
 *   0x082d470c  movs r3, #0xff
 *   0x082d470e  strb.w r3, [r7, #0x34]
 *   0x082d4712  movs r3, #0xc
 *   0x082d4714  strh r3, [r8], #0xc
 *   0x082d4718  movs r3, #0x2c
 *   0x082d471a  movs r4, #0
 *   0x082d471c  strb r3, [r5, #0xc]
 *   0x082d471e  movs r3, #0x11
 *   0x082d4720  strb.w r3, [r8, #1]
 *   0x082d4724  strb.w r4, [r8, #2]
 *   0x082d4728  ldr r3, [r7, #8]
 *   0x082d472a  movs r2, #6
 *   0x082d472c  ldrh r3, [r3]
 *   0x082d472e  strh.w r3, [r8, #3]
 *   0x082d4732  adds r1, r6, r2
 *   0x082d4734  add.w r0, r5, #0x11
 *   0x082d4738  bl #0x8309de0
 *   0x082d473c  strb.w r4, [r8, #0xb]
 *   0x082d4740  strb.w r4, [r8, #0xc]
 *   0x082d4744  strb.w r4, [r8, #0xd]
 *   0x082d4748  strb.w r4, [r8, #0xe]
 *   0x082d474c  strb.w r4, [r8, #0xf]
 *   0x082d4750  strb.w r4, [r8, #0x10]
 *   0x082d4754  strb.w r4, [r8, #0x11]
 *   0x082d4758  ldrb r3, [r7, #0x11]
 *   0x082d475a  b #0x82d4666
 *   0x082d475c  ldr.w r4, [r0, #0x2ac]
 *   0x082d4760  cbz r4, #0x82d47a8
 *   0x082d4762  movs r2, #0
 *   0x082d4764  ldr r1, [pc, #0xe8]
 *   0x082d4766  mov r0, r2
 *   0x082d4768  bl #0x81fd344
 *   0x082d476c  mov r3, r5
 *   0x082d476e  movs r2, #0xc
 *   0x082d4770  strh r2, [r3], #0xc
 *   0x082d4774  movs r2, #5
 *   0x082d4776  strb r2, [r5, #0xc]
 *   0x082d4778  movs r7, #0
 *   0x082d477a  movs r2, #4
 *   0x082d477c  strb r2, [r3, #1]
 *   0x082d477e  strb r7, [r3, #2]
 *   0x082d4780  ldr r2, [r4, #8]
 *   0x082d4782  ldrh r2, [r2]
 *   0x082d4784  strh.w r2, [r3, #3]
 *   0x082d4788  movs r2, #0x13
 *   0x082d478a  strb r2, [r3, #5]
 *   0x082d478c  mov r0, r5
 *   0x082d478e  bl #0x82abc2c
 *   0x082d4792  mov r0, r4
 *   0x082d4794  bl #0x82d06d8
 *   0x082d4798  ldr r3, [pc, #0xb8]
 *   0x082d479a  str.w r7, [r6, #0x2ac]
 *   0x082d479e  strb r7, [r3]
 *   0x082d47a0  ldr r3, [pc, #0xb4]
 *   0x082d47a2  movs r2, #0xff
 *   0x082d47a4  strb r2, [r3]
 *   0x082d47a6  b #0x82d44d2
 *   0x082d47a8  mov r0, r5
 *   0x082d47aa  bl #0x8309150
 *   0x082d47ae  ldr r1, [pc, #0xac]
 *   0x082d47b0  mov r2, r4
 *   0x082d47b2  mov r0, r4
 *   0x082d47b4  bl #0x81fd344
 *   0x082d47b8  b #0x82d4670
 *   0x082d47ba  ldrb.w r3, [r0, #0x251]
 *   0x082d47be  ldr r1, [pc, #0xa0]
 *   0x082d47c0  movs r2, #1
 *   0x082d47c2  movs r0, #0
 *   0x082d47c4  bl #0x81fd344
 *   0x082d47c8  ldrb.w r4, [r6, #0x251]
 *   0x082d47cc  cmp r4, #0
 *   0x082d47ce  bne.w #0x82d4574
 *   0x082d47d2  add.w r1, r6, #0x2b0
 *   0x082d47d6  movs r0, #0x4a
 *   0x082d47d8  bl #0x82d2fdc
 *   0x082d47dc  cmp r0, #0
 *   0x082d47de  beq.w #0x82d4574
 *   0x082d47e2  mov r2, r5
 *   0x082d47e4  mov r1, r4
 *   0x082d47e6  mov r0, r6
 *   0x082d47e8  bl #0x82d0d90
 *   0x082d47ec  b #0x82d4670
 *   0x082d47ee  mov r0, r4
 *   0x082d47f0  ldr r1, [pc, #0x70]
 *   0x082d47f2  mov r2, r4
 *   0x082d47f4  bl #0x81fd344
 *   0x082d47f8  mov r0, r5
 *   0x082d47fa  bl #0x8309150
 *   0x082d47fe  b #0x82d4670
 *   0x082d4800  movs r0, #0x4a
 *   0x082d4802  bl #0x82d2fdc
 *   0x082d4806  ldr r3, [pc, #0x28]
 *   0x082d4808  ldrb.w r3, [r3, #0x56]
 *   0x082d480c  orrs r0, r3
 *   0x082d480e  tst.w r0, #0xff
 *   0x082d4812  beq #0x82d4870
 *   0x082d4814  cbz r3, #0x82d4820
 *   0x082d4816  ldr r1, [pc, #0x50]
 *   0x082d4818  mov r2, r4
 *   0x082d481a  mov r0, r4
 *   0x082d481c  bl #0x81fd344
 *   0x082d4820  mov r2, r5
 *   0x082d4822  movs r1, #0
 *   0x082d4824  mov r0, r6
 *   0x082d4826  bl #0x82d0d90
 *   0x082d482a  b #0x82d44d2
 *   0x082d4870  ldr r1, [pc, #4]
 *   0x082d4872  movs r2, #0
 *   0x082d4874  b #0x82d4536
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd28a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d068c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d06d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d17e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082d447c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d447c;
L082d447c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r5 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3));
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r8 = r8 + r5;
    r6 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000015u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d44ca;
L082d44a0:
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d44d2;
L082d44a4:
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d44d2;
L082d44aa:
    switch (r3) {
    case 0: goto L082d47ba;
    case 1: goto L082d44d2;
    case 2: goto L082d44d2;
    case 3: goto L082d44d2;
    case 4: goto L082d44d2;
    case 5: goto L082d44d2;
    case 6: goto L082d44d2;
    case 7: goto L082d44d2;
    case 8: goto L082d4528;
    case 9: goto L082d475c;
    case 10: goto L082d44d2;
    case 11: goto L082d44d2;
    case 12: goto L082d4678;
    case 13: goto L082d475c;
    default: return r0; }
L082d44ca:
    { int64_t _d = (int64_t)(r3) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000041u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d44d6;
L082d44ce:
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d44da;
L082d44d2:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d4670;
L082d44d6:
    { int64_t _d = (int64_t)(r3) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000087u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d44d2;
L082d44da:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 593));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d4870;
L082d44e4:
    r1 = 0x060CB717u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = r3 + r5;
    r1 = r6 + 0x000002B0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d4800;
L082d44fe:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r0 = ext_081fd28a(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 980));
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d47ee;
L082d4514:
    r2 = r5;
    r1 = 0x0000004Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    r3 = 0x14242DCCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 86)) = (uint8_t)r2;
    goto L082d44d2;
L082d4528:
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 684));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d453a;
L082d4532:
    r1 = 0x060CB52Bu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d4536:
    r0 = r2;
    goto L082d4570;
L082d453a:
    r10 = 0x14242DCCu;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 129));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d4564;
L082d4546:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 56));
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = r9;
    r0 = ext_0829b564(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d4670;
L082d455a:
    r1 = 0x060CB586u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 129)) = (uint8_t)r9;
    r2 = r9;
    goto L082d4536;
L082d4564:
    r0 = ext_082d068c(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082d457c;
L082d456c:
    r1 = 0x060CB5E6u;
    r2 = r0;
L082d4570:
    r0 = ext_081fd344(r0, r1, r2, r3);
L082d4574:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082d44d2;
L082d457c:
    r11 = 0x14244B64u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r6;
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 322));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 25));
    r1 = 0x060CB61Fu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 322)) = (uint8_t)r3;
    r1 = r4;
    r0 = r7;
    r0 = ext_082d17e0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 54)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    if (r3 != 0) goto L082d45c6;
L082d45ba:
    r1 = 0x08330DC0u;
    r0 = 0x0832E881u;
    r2 = 0x0141u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d45c6:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 49)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 21));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 22)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 19)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 15));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 18)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 22));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 23));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 15)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 24));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint8_t)r3;
    r8 = r5;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 52)) = (uint8_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r3;
    r8 += 12;
    r3 = 0x0000002Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 3)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r5 + 0x00000011u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 11)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 12)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 14)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 20));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 16)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24));
L082d4666:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 18)) = (uint8_t)r3;
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
L082d4670:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d4678:
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 684));
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d44d2;
L082d4684:
    r0 = ext_082d068c(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d44d2;
L082d4690:
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x14244B64u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 322));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 18));
    r1 = 0x060CB658u;
    r2 = r4;
    r0 = r10;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 322)) = (uint8_t)r3;
    r1 = r4;
    r0 = r7;
    r0 = ext_082d17e0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint32_t)r0;
    if (r0 != 0) goto L082d46d2;
L082d46c6:
    r1 = 0x08330DC0u;
    r0 = 0x0832E881u;
    r2 = 0x017Fu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d46d2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x14242DCCu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 54)) = (uint16_t)r2;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 49)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 11));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 15)) = (uint8_t)r3;
    r8 = r5;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 52)) = (uint8_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r3;
    r8 += 12;
    r3 = 0x0000002Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 3)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r5 + 0x00000011u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 11)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 12)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 14)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 15)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 16)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17));
    goto L082d4666;
L082d475c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 684));
    if (r4 == 0) goto L082d47a8;
L082d4762:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060CB690u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = r5;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r3 += 12;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r2;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r7;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d06d8(r0, r1, r2, r3);
    r3 = 0x142423F3u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r7;
    r3 = 0x14208ADCu;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    goto L082d44d2;
L082d47a8:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r1 = 0x08330DD4u;
    r2 = r4;
    r0 = r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082d4670;
L082d47ba:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 593));
    r1 = 0x060CB6D7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 593));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d4574;
L082d47d2:
    r1 = r6 + 0x000002B0u;
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d4574;
L082d47e2:
    r2 = r5;
    r1 = r4;
    r0 = r6;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    goto L082d4670;
L082d47ee:
    r0 = r4;
    r1 = 0x060CB758u;
    r2 = r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082d4670;
L082d4800:
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    r3 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 86));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r0 & 0x000000FFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d4870;
L082d4814:
    if (r3 == 0) goto L082d4820;
L082d4816:
    r1 = 0x060CB7C5u;
    r2 = r4;
    r0 = r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082d4820:
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    goto L082d44d2;
L082d4870:
    r1 = 0x0605D86Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d4536;
    return r0;
}
