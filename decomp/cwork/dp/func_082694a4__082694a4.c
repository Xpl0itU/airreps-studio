/*
 * func_082694a4 — S865 CM4 image, flash 0x082694A4, 4894 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082694a4  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082694a8  ldr r6, [pc, #0x28]
 *   0x082694aa  ldr r3, [r6]
 *   0x082694ac  mov r5, r0
 *   0x082694ae  lsls r0, r3, #0x1f
 *   0x082694b0  sub.w sp, sp, #0x25c
 *   0x082694b4  bmi.w #0x826a654
 *   0x082694b8  bl #0x81e50a0
 *   0x082694bc  ldr r0, [r5, #0x20]
 *   0x082694be  bl #0x81e4fc4
 *   0x082694c2  mov r4, r0
 *   0x082694c4  cbnz r0, #0x82694dc
 *   0x082694c6  ldr r0, [pc, #0x10]
 *   0x082694c8  bl #0x826774c
 *   0x082694cc  add.w sp, sp, #0x25c
 *   0x082694d0  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082694dc  ldr.w r3, [r0, #0x160]
 *   0x082694e0  cbz r3, #0x82694ee
 *   0x082694e2  ldr.w r2, [r0, #0x148]
 *   0x082694e6  str.w r2, [r0, #0x160]
 *   0x082694ea  str.w r3, [r0, #0x148]
 *   0x082694ee  ldr.w r3, [r4, #0x190]
 *   0x082694f2  cbz r3, #0x8269500
 *   0x082694f4  ldr.w r3, [r4, #0x148]
 *   0x082694f8  bic r3, r3, #0x10
 *   0x082694fc  str.w r3, [r4, #0x148]
 *   0x08269500  ldr r3, [r6]
 *   0x08269502  lsls r1, r3, #0x1e
 *   0x08269504  bmi #0x826950e
 *   0x08269506  ldr r3, [r6]
 *   0x08269508  lsls r2, r3, #0x1d
 *   0x0826950a  bpl.w #0x8269ba4
 *   0x0826950e  bl #0x81e50a0
 *   0x08269512  cmp r4, #0
 *   0x08269514  beq.w #0x8269ba4
 *   0x08269518  ldr r1, [r5, #4]
 *   0x0826951a  ldr r0, [pc, #0x310]
 *   0x0826951c  bl #0x826774c
 *   0x08269520  ldr r1, [r4]
 *   0x08269522  ldr r0, [pc, #0x30c]
 *   0x08269524  bl #0x826774c
 *   0x08269528  ldr r1, [r4, #4]
 *   0x0826952a  ldr r0, [pc, #0x308]
 *   0x0826952c  bl #0x826774c
 *   0x08269530  ldr r1, [r4, #8]
 *   0x08269532  ldr r0, [pc, #0x304]
 *   0x08269534  bl #0x826774c
 *   0x08269538  ldr r1, [r4, #0xc]
 *   0x0826953a  ldr r0, [pc, #0x300]
 *   0x0826953c  bl #0x826774c
 *   0x08269540  ldr r1, [r4, #0x10]
 *   0x08269542  ldr r0, [pc, #0x2fc]
 *   0x08269544  bl #0x826774c
 *   0x08269548  ldr r1, [r4, #0x14]
 *   0x0826954a  ldr r0, [pc, #0x2f8]
 *   0x0826954c  bl #0x826774c
 *   0x08269550  ldr r1, [r4, #0x18]
 *   0x08269552  ldr r0, [pc, #0x2f4]
 *   0x08269554  bl #0x826774c
 *   0x08269558  ldr r1, [r4, #0x1c]
 *   0x0826955a  ldr r0, [pc, #0x2f0]
 *   0x0826955c  bl #0x826774c
 *   0x08269560  ldr r1, [r4, #0x20]
 *   0x08269562  ldr r0, [pc, #0x2ec]
 *   0x08269564  bl #0x826774c
 *   0x08269568  ldr r1, [r4, #0x24]
 *   0x0826956a  ldr r0, [pc, #0x2e8]
 *   0x0826956c  bl #0x826774c
 *   0x08269570  ldr r1, [r4, #0x28]
 *   0x08269572  ldr r0, [pc, #0x2e4]
 *   0x08269574  bl #0x826774c
 *   0x08269578  ldr r1, [r4, #0x2c]
 *   0x0826957a  ldr r0, [pc, #0x2e0]
 *   0x0826957c  bl #0x826774c
 *   0x08269580  ldr r1, [r4, #0x30]
 *   0x08269582  ldr r0, [pc, #0x2dc]
 *   0x08269584  bl #0x826774c
 *   0x08269588  ldr r1, [r4, #0x34]
 *   0x0826958a  ldr r0, [pc, #0x2d8]
 *   0x0826958c  bl #0x826774c
 *   0x08269590  ldr r1, [r4, #0x38]
 *   0x08269592  ldr r0, [pc, #0x2d4]
 *   0x08269594  bl #0x826774c
 *   0x08269598  ldr r1, [r4, #0x3c]
 *   0x0826959a  ldr r0, [pc, #0x2d0]
 *   0x0826959c  bl #0x826774c
 *   0x082695a0  ldr r1, [r4, #0x40]
 *   0x082695a2  ldr r0, [pc, #0x2cc]
 *   0x082695a4  bl #0x826774c
 *   0x082695a8  ldr r1, [r4, #0x44]
 *   0x082695aa  ldr r0, [pc, #0x2c8]
 *   0x082695ac  bl #0x826774c
 *   0x082695b0  ldr r1, [r4, #0x48]
 *   0x082695b2  ldr r0, [pc, #0x2c4]
 *   0x082695b4  bl #0x826774c
 *   0x082695b8  ldr r1, [r4, #0x4c]
 *   0x082695ba  ldr r0, [pc, #0x2c0]
 *   0x082695bc  bl #0x826774c
 *   0x082695c0  ldr r1, [r4, #0x50]
 *   0x082695c2  ldr r0, [pc, #0x2bc]
 *   0x082695c4  bl #0x826774c
 *   0x082695c8  ldr r1, [r4, #0x54]
 *   0x082695ca  ldr r0, [pc, #0x2b8]
 *   0x082695cc  bl #0x826774c
 *   0x082695d0  ldr r1, [r4, #0x58]
 *   0x082695d2  ldr r0, [pc, #0x2b4]
 *   0x082695d4  bl #0x826774c
 *   0x082695d8  ldr r1, [r4, #0x5c]
 *   0x082695da  ldr r0, [pc, #0x2b0]
 *   0x082695dc  bl #0x826774c
 *   0x082695e0  ldr r1, [r4, #0x60]
 *   0x082695e2  ldr r0, [pc, #0x2ac]
 *   0x082695e4  bl #0x826774c
 *   0x082695e8  ldr r1, [r4, #0x64]
 *   0x082695ea  ldr r0, [pc, #0x2a8]
 *   0x082695ec  bl #0x826774c
 *   0x082695f0  ldr r1, [r4, #0x68]
 *   0x082695f2  ldr r0, [pc, #0x2a4]
 *   0x082695f4  bl #0x826774c
 *   0x082695f8  ldr r1, [r4, #0x6c]
 *   0x082695fa  ldr r0, [pc, #0x2a0]
 *   0x082695fc  bl #0x826774c
 *   0x08269600  ldr r1, [r4, #0x70]
 *   0x08269602  ldr r0, [pc, #0x29c]
 *   0x08269604  bl #0x826774c
 *   0x08269608  ldr r1, [r4, #0x74]
 *   0x0826960a  ldr r0, [pc, #0x298]
 *   0x0826960c  bl #0x826774c
 *   0x08269610  ldr r1, [r4, #0x78]
 *   0x08269612  ldr r0, [pc, #0x294]
 *   0x08269614  bl #0x826774c
 *   0x08269618  ldr r1, [r4, #0x7c]
 *   0x0826961a  ldr r0, [pc, #0x290]
 *   0x0826961c  bl #0x826774c
 *   0x08269620  ldr.w r1, [r4, #0x80]
 *   0x08269624  ldr r0, [pc, #0x288]
 *   0x08269626  bl #0x826774c
 *   0x0826962a  ldr.w r1, [r4, #0x84]
 *   0x0826962e  ldr r0, [pc, #0x284]
 *   0x08269630  bl #0x826774c
 *   0x08269634  ldr.w r1, [r4, #0x88]
 *   0x08269638  ldr r0, [pc, #0x27c]
 *   0x0826963a  bl #0x826774c
 *   0x0826963e  ldr.w r1, [r4, #0x8c]
 *   0x08269642  ldr r0, [pc, #0x278]
 *   0x08269644  bl #0x826774c
 *   0x08269648  ldr.w r1, [r4, #0x90]
 *   0x0826964c  ldr r0, [pc, #0x270]
 *   0x0826964e  bl #0x826774c
 *   0x08269652  ldr.w r1, [r4, #0x94]
 *   0x08269656  ldr r0, [pc, #0x26c]
 *   0x08269658  bl #0x826774c
 *   0x0826965c  ldr.w r1, [r4, #0x98]
 *   0x08269660  ldr r0, [pc, #0x264]
 *   0x08269662  bl #0x826774c
 *   0x08269666  ldr.w r1, [r4, #0x9c]
 *   0x0826966a  ldr r0, [pc, #0x260]
 *   0x0826966c  bl #0x826774c
 *   0x08269670  ldr.w r1, [r4, #0xa0]
 *   0x08269674  ldr r0, [pc, #0x258]
 *   0x08269676  bl #0x826774c
 *   0x0826967a  ldr.w r1, [r4, #0xa4]
 *   0x0826967e  ldr r0, [pc, #0x254]
 *   0x08269680  bl #0x826774c
 *   0x08269684  ldr.w r1, [r4, #0xa8]
 *   0x08269688  ldr r0, [pc, #0x24c]
 *   0x0826968a  bl #0x826774c
 *   0x0826968e  ldr.w r1, [r4, #0xac]
 *   0x08269692  ldr r0, [pc, #0x248]
 *   0x08269694  bl #0x826774c
 *   0x08269698  ldr.w r1, [r4, #0xb0]
 *   0x0826969c  ldr r0, [pc, #0x240]
 *   0x0826969e  bl #0x826774c
 *   0x082696a2  ldr.w r1, [r4, #0xb4]
 *   0x082696a6  ldr r0, [pc, #0x23c]
 *   0x082696a8  bl #0x826774c
 *   0x082696ac  ldr.w r1, [r4, #0xb8]
 *   0x082696b0  ldr r0, [pc, #0x234]
 *   0x082696b2  bl #0x826774c
 *   0x082696b6  ldr.w r1, [r4, #0xbc]
 *   0x082696ba  ldr r0, [pc, #0x230]
 *   0x082696bc  bl #0x826774c
 *   0x082696c0  ldr.w r1, [r4, #0xc0]
 *   0x082696c4  ldr r0, [pc, #0x228]
 *   0x082696c6  bl #0x826774c
 *   0x082696ca  ldr.w r1, [r4, #0xc4]
 *   0x082696ce  ldr r0, [pc, #0x224]
 *   0x082696d0  bl #0x826774c
 *   0x082696d4  ldr.w r1, [r4, #0xc8]
 *   0x082696d8  ldr r0, [pc, #0x21c]
 *   0x082696da  bl #0x826774c
 *   0x082696de  ldr.w r1, [r4, #0xcc]
 *   0x082696e2  ldr r0, [pc, #0x218]
 *   0x082696e4  bl #0x826774c
 *   0x082696e8  ldr.w r1, [r4, #0xd0]
 *   0x082696ec  ldr r0, [pc, #0x210]
 *   0x082696ee  bl #0x826774c
 *   0x082696f2  ldr.w r1, [r4, #0xd4]
 *   0x082696f6  ldr r0, [pc, #0x20c]
 *   0x082696f8  bl #0x826774c
 *   0x082696fc  ldr.w r1, [r4, #0xd8]
 *   0x08269700  ldr r0, [pc, #0x204]
 *   0x08269702  bl #0x826774c
 *   0x08269706  ldr.w r1, [r4, #0xdc]
 *   0x0826970a  ldr r0, [pc, #0x200]
 *   0x0826970c  bl #0x826774c
 *   0x08269710  ldr.w r1, [r4, #0xe0]
 *   0x08269714  ldr r0, [pc, #0x1f8]
 *   0x08269716  bl #0x826774c
 *   0x0826971a  ldr.w r1, [r4, #0xe4]
 *   0x0826971e  ldr r0, [pc, #0x1f4]
 *   0x08269720  bl #0x826774c
 *   0x08269724  ldr.w r1, [r4, #0xe8]
 *   0x08269728  ldr r0, [pc, #0x1ec]
 *   0x0826972a  bl #0x826774c
 *   0x0826972e  ldr.w r1, [r4, #0xec]
 *   0x08269732  ldr r0, [pc, #0x1e8]
 *   0x08269734  bl #0x826774c
 *   0x08269738  ldr.w r1, [r4, #0xf0]
 *   0x0826973c  ldr r0, [pc, #0x1e0]
 *   0x0826973e  bl #0x826774c
 *   0x08269742  ldr.w r1, [r4, #0xf4]
 *   0x08269746  ldr r0, [pc, #0x1dc]
 *   0x08269748  bl #0x826774c
 *   0x0826974c  ldr.w r1, [r4, #0xf8]
 *   0x08269750  ldr r0, [pc, #0x1d4]
 *   0x08269752  bl #0x826774c
 *   0x08269756  ldr.w r1, [r4, #0xfc]
 *   0x0826975a  ldr r0, [pc, #0x1d0]
 *   0x0826975c  bl #0x826774c
 *   0x08269760  ldr.w r1, [r4, #0x100]
 *   0x08269764  ldr r0, [pc, #0x1c8]
 *   0x08269766  bl #0x826774c
 *   0x0826976a  ldr.w r1, [r4, #0x104]
 *   0x0826976e  ldr r0, [pc, #0x1c4]
 *   0x08269770  bl #0x826774c
 *   0x08269774  ldr.w r1, [r4, #0x108]
 *   0x08269778  ldr r0, [pc, #0x1bc]
 *   0x0826977a  bl #0x826774c
 *   0x0826977e  ldr.w r1, [r4, #0x10c]
 *   0x08269782  ldr r0, [pc, #0x1b8]
 *   0x08269784  bl #0x826774c
 *   0x08269788  ldr.w r1, [r4, #0x110]
 *   0x0826978c  ldr r0, [pc, #0x1b0]
 *   0x0826978e  bl #0x826774c
 *   0x08269792  ldr.w r1, [r4, #0x114]
 *   0x08269796  ldr r0, [pc, #0x1ac]
 *   0x08269798  bl #0x826774c
 *   0x0826979c  ldr.w r1, [r4, #0x118]
 *   0x082697a0  ldr r0, [pc, #0x1a4]
 *   0x082697a2  bl #0x826774c
 *   0x082697a6  ldr.w r1, [r4, #0x11c]
 *   0x082697aa  ldr r0, [pc, #0x1a0]
 *   0x082697ac  bl #0x826774c
 *   0x082697b0  ldr.w r1, [r4, #0x120]
 *   0x082697b4  ldr r0, [pc, #0x198]
 *   0x082697b6  bl #0x826774c
 *   0x082697ba  ldr.w r1, [r4, #0x124]
 *   0x082697be  ldr r0, [pc, #0x194]
 *   0x082697c0  bl #0x826774c
 *   0x082697c4  ldr.w r1, [r4, #0x128]
 *   0x082697c8  ldr r0, [pc, #0x18c]
 *   0x082697ca  bl #0x826774c
 *   0x082697ce  ldr.w r1, [r4, #0x12c]
 *   0x082697d2  ldr r0, [pc, #0x188]
 *   0x082697d4  bl #0x826774c
 *   0x082697d8  ldr.w r1, [r4, #0x130]
 *   0x082697dc  ldr r0, [pc, #0x180]
 *   0x082697de  bl #0x826774c
 *   0x082697e2  ldr.w r1, [r4, #0x134]
 *   0x082697e6  ldr r0, [pc, #0x17c]
 *   0x082697e8  bl #0x826774c
 *   0x082697ec  ldr.w r1, [r4, #0x138]
 *   0x082697f0  ldr r0, [pc, #0x174]
 *   0x082697f2  bl #0x826774c
 *   0x082697f6  ldr.w r1, [r4, #0x13c]
 *   0x082697fa  ldr r0, [pc, #0x170]
 *   0x082697fc  bl #0x826774c
 *   0x08269800  ldr.w r1, [r4, #0x140]
 *   0x08269804  ldr r0, [pc, #0x168]
 *   0x08269806  bl #0x826774c
 *   0x0826980a  ldr.w r1, [r4, #0x144]
 *   0x0826980e  ldr r0, [pc, #0x164]
 *   0x08269810  bl #0x826774c
 *   0x08269814  ldr.w r1, [r4, #0x148]
 *   0x08269818  ldr r0, [pc, #0x15c]
 *   0x0826981a  bl #0x826774c
 *   0x0826981e  ldr.w r1, [r4, #0x14c]
 *   0x08269822  ldr r0, [pc, #0x158]
 *   0x08269824  bl #0x826774c
 *   0x08269828  b #0x8269980
 *   0x08269980  ldr.w r1, [r4, #0x150]
 *   0x08269984  ldr r0, [pc, #0x338]
 *   0x08269986  bl #0x826774c
 *   0x0826998a  ldr.w r1, [r4, #0x154]
 *   0x0826998e  ldr r0, [pc, #0x334]
 *   0x08269990  bl #0x826774c
 *   0x08269994  ldr.w r1, [r4, #0x158]
 *   0x08269998  ldr r0, [pc, #0x32c]
 *   0x0826999a  bl #0x826774c
 *   0x0826999e  ldr.w r1, [r4, #0x15c]
 *   0x082699a2  ldr r0, [pc, #0x328]
 *   0x082699a4  bl #0x826774c
 *   0x082699a8  ldr.w r1, [r4, #0x160]
 *   0x082699ac  ldr r0, [pc, #0x320]
 *   0x082699ae  bl #0x826774c
 *   0x082699b2  ldr.w r1, [r4, #0x164]
 *   0x082699b6  ldr r0, [pc, #0x31c]
 *   0x082699b8  bl #0x826774c
 *   0x082699bc  ldr.w r1, [r4, #0x168]
 *   0x082699c0  ldr r0, [pc, #0x314]
 *   0x082699c2  bl #0x826774c
 *   0x082699c6  ldr.w r1, [r4, #0x16c]
 *   0x082699ca  ldr r0, [pc, #0x310]
 *   0x082699cc  bl #0x826774c
 *   0x082699d0  ldr.w r1, [r4, #0x170]
 *   0x082699d4  ldr r0, [pc, #0x308]
 *   0x082699d6  bl #0x826774c
 *   0x082699da  ldr.w r1, [r4, #0x174]
 *   0x082699de  ldr r0, [pc, #0x304]
 *   0x082699e0  bl #0x826774c
 *   0x082699e4  ldr.w r1, [r4, #0x178]
 *   0x082699e8  ldr r0, [pc, #0x2fc]
 *   0x082699ea  bl #0x826774c
 *   0x082699ee  ldr.w r1, [r4, #0x17c]
 *   0x082699f2  ldr r0, [pc, #0x2f8]
 *   0x082699f4  bl #0x826774c
 *   0x082699f8  ldr.w r1, [r4, #0x180]
 *   0x082699fc  ldr r0, [pc, #0x2f0]
 *   0x082699fe  bl #0x826774c
 *   0x08269a02  ldr.w r1, [r4, #0x184]
 *   0x08269a06  ldr r0, [pc, #0x2ec]
 *   0x08269a08  bl #0x826774c
 *   0x08269a0c  ldr.w r1, [r4, #0x188]
 *   0x08269a10  ldr r0, [pc, #0x2e4]
 *   0x08269a12  bl #0x826774c
 *   0x08269a16  ldr.w r1, [r4, #0x18c]
 *   0x08269a1a  ldr r0, [pc, #0x2e0]
 *   0x08269a1c  bl #0x826774c
 *   0x08269a20  ldr.w r1, [r4, #0x190]
 *   0x08269a24  ldr r0, [pc, #0x2d8]
 *   0x08269a26  bl #0x826774c
 *   0x08269a2a  ldr.w r1, [r4, #0x194]
 *   0x08269a2e  ldr r0, [pc, #0x2d4]
 *   0x08269a30  bl #0x826774c
 *   0x08269a34  ldr.w r1, [r4, #0x198]
 *   0x08269a38  ldr r0, [pc, #0x2cc]
 *   0x08269a3a  bl #0x826774c
 *   0x08269a3e  ldr.w r1, [r4, #0x19c]
 *   0x08269a42  ldr r0, [pc, #0x2c8]
 *   0x08269a44  bl #0x826774c
 *   0x08269a48  ldr.w r1, [r4, #0x1a0]
 *   0x08269a4c  ldr r0, [pc, #0x2c0]
 *   0x08269a4e  bl #0x826774c
 *   0x08269a52  ldr.w r1, [r4, #0x1a4]
 *   0x08269a56  ldr r0, [pc, #0x2bc]
 *   0x08269a58  bl #0x826774c
 *   0x08269a5c  ldr.w r1, [r4, #0x1a8]
 *   0x08269a60  ldr r0, [pc, #0x2b4]
 *   0x08269a62  bl #0x826774c
 *   0x08269a66  ldr.w r1, [r4, #0x1ac]
 *   0x08269a6a  ldr r0, [pc, #0x2b0]
 *   0x08269a6c  bl #0x826774c
 *   0x08269a70  ldr.w r1, [r4, #0x1b0]
 *   0x08269a74  ldr r0, [pc, #0x2a8]
 *   0x08269a76  bl #0x826774c
 *   0x08269a7a  ldr.w r1, [r4, #0x1b4]
 *   0x08269a7e  ldr r0, [pc, #0x2a4]
 *   0x08269a80  bl #0x826774c
 *   0x08269a84  ldr.w r1, [r4, #0x1b8]
 *   0x08269a88  ldr r0, [pc, #0x29c]
 *   0x08269a8a  bl #0x826774c
 *   0x08269a8e  ldr.w r1, [r4, #0x1bc]
 *   0x08269a92  ldr r0, [pc, #0x298]
 *   0x08269a94  bl #0x826774c
 *   0x08269a98  ldr.w r1, [r4, #0x1c0]
 *   0x08269a9c  ldr r0, [pc, #0x290]
 *   0x08269a9e  bl #0x826774c
 *   0x08269aa2  ldr.w r1, [r4, #0x1c4]
 *   0x08269aa6  ldr r0, [pc, #0x28c]
 *   0x08269aa8  bl #0x826774c
 *   0x08269aac  ldr.w r1, [r4, #0x1c8]
 *   0x08269ab0  ldr r0, [pc, #0x284]
 *   0x08269ab2  bl #0x826774c
 *   0x08269ab6  ldr.w r1, [r4, #0x1cc]
 *   0x08269aba  ldr r0, [pc, #0x280]
 *   0x08269abc  bl #0x826774c
 *   0x08269ac0  ldr.w r1, [r4, #0x1d0]
 *   0x08269ac4  ldr r0, [pc, #0x278]
 *   0x08269ac6  bl #0x826774c
 *   0x08269aca  ldr.w r1, [r4, #0x1d4]
 *   0x08269ace  ldr r0, [pc, #0x274]
 *   0x08269ad0  bl #0x826774c
 *   0x08269ad4  ldr.w r1, [r4, #0x1d8]
 *   0x08269ad8  ldr r0, [pc, #0x26c]
 *   0x08269ada  bl #0x826774c
 *   0x08269ade  ldr.w r1, [r4, #0x1dc]
 *   0x08269ae2  ldr r0, [pc, #0x268]
 *   0x08269ae4  bl #0x826774c
 *   0x08269ae8  ldr.w r1, [r4, #0x1e0]
 *   0x08269aec  ldr r0, [pc, #0x260]
 *   0x08269aee  bl #0x826774c
 *   0x08269af2  ldr.w r1, [r4, #0x1e4]
 *   0x08269af6  ldr r0, [pc, #0x25c]
 *   0x08269af8  bl #0x826774c
 *   0x08269afc  ldr.w r1, [r4, #0x1e8]
 *   0x08269b00  ldr r0, [pc, #0x254]
 *   0x08269b02  bl #0x826774c
 *   0x08269b06  ldr.w r1, [r4, #0x1ec]
 *   0x08269b0a  ldr r0, [pc, #0x250]
 *   0x08269b0c  bl #0x826774c
 *   0x08269b10  ldr.w r1, [r4, #0x1f0]
 *   0x08269b14  ldr r0, [pc, #0x248]
 *   0x08269b16  bl #0x826774c
 *   0x08269b1a  ldr.w r1, [r4, #0x1f4]
 *   0x08269b1e  ldr r0, [pc, #0x244]
 *   0x08269b20  bl #0x826774c
 *   0x08269b24  ldr.w r1, [r4, #0x1f8]
 *   0x08269b28  ldr r0, [pc, #0x23c]
 *   0x08269b2a  bl #0x826774c
 *   0x08269b2e  ldr.w r1, [r4, #0x1fc]
 *   0x08269b32  ldr r0, [pc, #0x238]
 *   0x08269b34  bl #0x826774c
 *   0x08269b38  ldr.w r1, [r4, #0x200]
 *   0x08269b3c  ldr r0, [pc, #0x230]
 *   0x08269b3e  bl #0x826774c
 *   0x08269b42  ldr.w r1, [r4, #0x204]
 *   0x08269b46  ldr r0, [pc, #0x22c]
 *   0x08269b48  bl #0x826774c
 *   0x08269b4c  ldr.w r1, [r4, #0x208]
 *   0x08269b50  ldr r0, [pc, #0x224]
 *   0x08269b52  bl #0x826774c
 *   0x08269b56  ldr.w r1, [r4, #0x20c]
 *   0x08269b5a  ldr r0, [pc, #0x220]
 *   0x08269b5c  bl #0x826774c
 *   0x08269b60  ldr.w r1, [r4, #0x210]
 *   0x08269b64  ldr r0, [pc, #0x218]
 *   0x08269b66  bl #0x826774c
 *   0x08269b6a  ldr.w r1, [r4, #0x214]
 *   0x08269b6e  ldr r0, [pc, #0x214]
 *   0x08269b70  bl #0x826774c
 *   0x08269b74  ldr.w r1, [r4, #0x218]
 *   0x08269b78  ldr r0, [pc, #0x20c]
 *   0x08269b7a  bl #0x826774c
 *   0x08269b7e  ldr.w r1, [r4, #0x21c]
 *   0x08269b82  ldr r0, [pc, #0x208]
 *   0x08269b84  bl #0x826774c
 *   0x08269b88  ldr.w r1, [r4, #0x220]
 *   0x08269b8c  ldr r0, [pc, #0x200]
 *   0x08269b8e  bl #0x826774c
 *   0x08269b92  ldr.w r1, [r4, #0x224]
 *   0x08269b96  ldr r0, [pc, #0x1fc]
 *   0x08269b98  bl #0x826774c
 *   0x08269b9c  ldr r1, [r5, #4]
 *   0x08269b9e  ldr r0, [pc, #0x1f8]
 *   0x08269ba0  bl #0x826774c
 *   0x08269ba4  ldr r3, [r6]
 *   0x08269ba6  lsls r3, r3, #0x1c
 *   0x08269ba8  bpl.w #0x82694cc
 *   0x08269bac  ldr.w r8, [pc, #0x1fc]
 *   0x08269bb0  bl #0x81e50a0
 *   0x08269bb4  ldr.w r3, [r8]
 *   0x08269bb8  cmp r3, #0
 *   0x08269bba  beq.w #0x82694cc
 *   0x08269bbe  cmp r4, #0
 *   0x08269bc0  beq.w #0x82694cc
 *   0x08269bc4  movs r7, #0
 *   0x08269bc6  movs r2, #0x1c
 *   0x08269bc8  mov r1, r7
 *   0x08269bca  add r0, sp, #0x3c
 *   0x08269bcc  str r7, [sp, #0x38]
 *   0x08269bce  bl #0x82665c0
 *   0x08269bd2  ldr.w r3, [r4, #0x100]
 *   0x08269bd6  ldr r6, [pc, #0x1c4]
 *   0x08269bd8  ldr.w sb, [r5, #0x1f4]
 *   0x08269bdc  add.w r3, r4, r3, lsl #4
 *   0x08269be0  ldr r3, [r3, #4]
 *   0x08269be2  subs r3, #0x10
 *   0x08269be4  str r3, [r6, #0x30]
 *   0x08269be6  mov.w r3, #0xc00
 *   0x08269bea  str r3, [r6, #0x34]
 *   0x08269bec  ldr r3, [pc, #0x1b0]
 *   0x08269bee  cmp sb, r3
 *   0x08269bf0  beq #0x8269c26
 *   0x08269bf2  ldr.w r5, [r5, #0x1f8]
 *   0x08269bf6  cmp r5, r3
 *   0x08269bf8  beq #0x8269c26
 *   0x08269bfa  mov.w r2, #0x200
 *   0x08269bfe  mov r1, r7
 *   0x08269c00  add r0, sp, #0x58
 *   0x08269c02  bl #0x82665c0
 *   0x08269c06  ldr r2, [pc, #0x19c]
 *   0x08269c08  str r5, [sp]
 *   0x08269c0a  mov r3, sb
 *   0x08269c0c  movs r1, #0x2e
 *   0x08269c0e  add r0, sp, #0x58
 *   0x08269c10  bl #0x83062e0
 *   0x08269c14  add r0, sp, #0x58
 *   0x08269c16  bl #0x81cb184
 *   0x08269c1a  add r2, sp, #0x58
 *   0x08269c1c  mov r3, r0
 *   0x08269c1e  mov r1, r8
 *   0x08269c20  mov r0, r7
 *   0x08269c22  bl #0x826b74c
 *   0x08269c26  bl #0x81e50a0
 *   0x08269c2a  ldr r3, [pc, #0x17c]
 *   0x08269c2c  add r2, sp, #8
 *   0x08269c2e  add.w r7, r3, #0x10
 *   0x08269c32  ldr r0, [r3]
 *   0x08269c34  ldr r1, [r3, #4]
 *   0x08269c36  mov r5, r2
 *   0x08269c38  stm r5!, {r0, r1}
 *   0x08269c3a  adds r3, #8
 *   0x08269c3c  cmp r3, r7
 *   0x08269c3e  mov r2, r5
 *   0x08269c40  bne #0x8269c32
 *   0x08269c42  ldrh r1, [r3]
 *   0x08269c44  ldrb r3, [r3, #2]
 *   0x08269c46  strh r1, [r5]
 *   0x08269c48  strb r3, [r5, #2]
 *   0x08269c4a  add r0, sp, #8
 *   0x08269c4c  bl #0x81cb184
 *   0x08269c50  add r2, sp, #8
 *   0x08269c52  mov r3, r0
 *   0x08269c54  ldr r1, [pc, #0x154]
 *   0x08269c56  movs r0, #0
 *   0x08269c58  bl #0x826b74c
 *   0x08269c5c  ldr r3, [pc, #0x150]
 *   0x08269c5e  add r2, sp, #0x58
 *   0x08269c60  add.w r7, r3, #0x18
 *   0x08269c64  ldr r0, [r3]
 *   0x08269c66  ldr r1, [r3, #4]
 *   0x08269c68  mov r5, r2
 *   0x08269c6a  stm r5!, {r0, r1}
 *   0x08269c6c  adds r3, #8
 *   0x08269c6e  cmp r3, r7
 *   0x08269c70  mov r2, r5
 *   0x08269c72  bne #0x8269c64
 *   0x08269c74  ldrh r1, [r3]
 *   0x08269c76  ldrb r3, [r3, #2]
 *   0x08269c78  strh r1, [r5]
 *   0x08269c7a  strb r3, [r5, #2]
 *   0x08269c7c  add r0, sp, #0x58
 *   0x08269c7e  bl #0x81cb184
 *   0x08269c82  ldr r1, [pc, #0x128]
 *   0x08269c84  ldr r7, [pc, #0x12c]
 *   0x08269c86  ldr.w r8, [pc, #0x124]
 *   0x08269c8a  mov r3, r0
 *   0x08269c8c  add r2, sp, #0x58
 *   0x08269c8e  movs r0, #0
 *   0x08269c90  bl #0x826b74c
 *   0x08269c94  movs r5, #0
 *   0x08269c96  cmp r5, #0xa
 *   0x08269c98  bne.w #0x826a65a
 *   0x08269c9c  ldr r7, [pc, #0x114]
 *   0x08269c9e  ldr.w r8, [pc, #0x10c]
 *   0x08269ca2  cmp r5, #0x40
 *   0x08269ca4  bne.w #0x826a684
 *   0x08269ca8  ldr r0, [pc, #0x10c]
 *   0x08269caa  ldr.w r8, [pc, #0x114]
 *   0x08269cae  ldr.w sb, [pc, #0xfc]
 *   0x08269cb2  bl #0x81cb184
 *   0x08269cb6  ldr r2, [pc, #0x104]
 *   0x08269cb8  ldr.w r3, [r4, #0x100]
 *   0x08269cbc  b #0x8269dc4
 *   0x08269dc4  add.w r1, r0, #9
 *   0x08269dc8  add r0, sp, #0x38
 *   0x08269dca  bl #0x83062e0
 *   0x08269dce  ldr r0, [pc, #0x320]
 *   0x08269dd0  bl #0x81cb184
 *   0x08269dd4  add r3, sp, #0x38
 *   0x08269dd6  add r0, r3
 *   0x08269dd8  movs r5, #0xa
 *   0x08269dda  strb r5, [r0, #8]
 *   0x08269ddc  ldr r0, [pc, #0x310]
 *   0x08269dde  bl #0x81cb184
 *   0x08269de2  ldr r1, [pc, #0x310]
 *   0x08269de4  add.w r3, r0, #9
 *   0x08269de8  add r2, sp, #0x38
 *   0x08269dea  movs r0, #0
 *   0x08269dec  bl #0x826b74c
 *   0x08269df0  ldr r0, [pc, #0x304]
 *   0x08269df2  bl #0x81cb184
 *   0x08269df6  ldr r2, [pc, #0x304]
 *   0x08269df8  ldr.w r3, [r4, #0x104]
 *   0x08269dfc  add.w r1, r0, #9
 *   0x08269e00  add r0, sp, #0x38
 *   0x08269e02  bl #0x83062e0
 *   0x08269e06  ldr r0, [pc, #0x2f0]
 *   0x08269e08  bl #0x81cb184
 *   0x08269e0c  add r3, sp, #0x38
 *   0x08269e0e  add r0, r3
 *   0x08269e10  add.w r7, r4, #0x124
 *   0x08269e14  strb r5, [r0, #8]
 *   0x08269e16  ldr r0, [pc, #0x2e0]
 *   0x08269e18  bl #0x81cb184
 *   0x08269e1c  ldr r1, [pc, #0x2d4]
 *   0x08269e1e  add.w r3, r0, #9
 *   0x08269e22  add r2, sp, #0x38
 *   0x08269e24  movs r0, #0
 *   0x08269e26  bl #0x826b74c
 *   0x08269e2a  ldr r0, [pc, #0x2d4]
 *   0x08269e2c  bl #0x81cb184
 *   0x08269e30  ldr r2, [pc, #0x2d0]
 *   0x08269e32  ldr.w r3, [r4, #0x108]
 *   0x08269e36  add.w r1, r0, #9
 *   0x08269e3a  add r0, sp, #0x38
 *   0x08269e3c  bl #0x83062e0
 *   0x08269e40  ldr r0, [pc, #0x2bc]
 *   0x08269e42  bl #0x81cb184
 *   0x08269e46  add r3, sp, #0x38
 *   0x08269e48  add r0, r3
 *   0x08269e4a  strb r5, [r0, #8]
 *   0x08269e4c  ldr r0, [pc, #0x2b0]
 *   0x08269e4e  bl #0x81cb184
 *   0x08269e52  ldr r1, [pc, #0x2a0]
 *   0x08269e54  add.w r3, r0, #9
 *   0x08269e58  add r2, sp, #0x38
 *   0x08269e5a  movs r0, #0
 *   0x08269e5c  bl #0x826b74c
 *   0x08269e60  ldr r0, [pc, #0x2a4]
 *   0x08269e62  bl #0x81cb184
 *   0x08269e66  ldr r2, [pc, #0x2a4]
 *   0x08269e68  ldr.w r3, [r4, #0x10c]
 *   0x08269e6c  add.w r1, r0, #9
 *   0x08269e70  add r0, sp, #0x38
 *   0x08269e72  bl #0x83062e0
 *   0x08269e76  ldr r0, [pc, #0x290]
 *   0x08269e78  bl #0x81cb184
 *   0x08269e7c  add r3, sp, #0x38
 *   0x08269e7e  add r0, r3
 *   0x08269e80  strb r5, [r0, #8]
 *   0x08269e82  ldr r0, [pc, #0x284]
 *   0x08269e84  bl #0x81cb184
 *   0x08269e88  ldr r1, [pc, #0x268]
 *   0x08269e8a  add.w r3, r0, #9
 *   0x08269e8e  add r2, sp, #0x38
 *   0x08269e90  movs r0, #0
 *   0x08269e92  bl #0x826b74c
 *   0x08269e96  ldr r0, [pc, #0x278]
 *   0x08269e98  bl #0x81cb184
 *   0x08269e9c  ldr r2, [pc, #0x274]
 *   0x08269e9e  ldr.w r3, [r4, #0x110]
 *   0x08269ea2  add.w r1, r0, #9
 *   0x08269ea6  add r0, sp, #0x38
 *   0x08269ea8  bl #0x83062e0
 *   0x08269eac  ldr r0, [pc, #0x260]
 *   0x08269eae  bl #0x81cb184
 *   0x08269eb2  add r3, sp, #0x38
 *   0x08269eb4  add r0, r3
 *   0x08269eb6  strb r5, [r0, #8]
 *   0x08269eb8  ldr r0, [pc, #0x254]
 *   0x08269eba  bl #0x81cb184
 *   0x08269ebe  ldr r1, [pc, #0x234]
 *   0x08269ec0  add.w r3, r0, #9
 *   0x08269ec4  add r2, sp, #0x38
 *   0x08269ec6  movs r0, #0
 *   0x08269ec8  bl #0x826b74c
 *   0x08269ecc  ldr r0, [pc, #0x248]
 *   0x08269ece  bl #0x81cb184
 *   0x08269ed2  ldr r2, [pc, #0x248]
 *   0x08269ed4  ldr.w r3, [r4, #0x114]
 *   0x08269ed8  add.w r1, r0, #9
 *   0x08269edc  add r0, sp, #0x38
 *   0x08269ede  bl #0x83062e0
 *   0x08269ee2  ldr r0, [pc, #0x234]
 *   0x08269ee4  bl #0x81cb184
 *   0x08269ee8  add r3, sp, #0x38
 *   0x08269eea  add r0, r3
 *   0x08269eec  strb r5, [r0, #8]
 *   0x08269eee  ldr r0, [pc, #0x228]
 *   0x08269ef0  bl #0x81cb184
 *   0x08269ef4  ldr r1, [pc, #0x1fc]
 *   0x08269ef6  add.w r3, r0, #9
 *   0x08269efa  add r2, sp, #0x38
 *   0x08269efc  movs r0, #0
 *   0x08269efe  bl #0x826b74c
 *   0x08269f02  ldr r0, [pc, #0x21c]
 *   0x08269f04  bl #0x81cb184
 *   0x08269f08  ldr r2, [pc, #0x218]
 *   0x08269f0a  ldr.w r3, [r4, #0x118]
 *   0x08269f0e  add.w r1, r0, #9
 *   0x08269f12  add r0, sp, #0x38
 *   0x08269f14  bl #0x83062e0
 *   0x08269f18  ldr r0, [pc, #0x204]
 *   0x08269f1a  bl #0x81cb184
 *   0x08269f1e  add r3, sp, #0x38
 *   0x08269f20  add r0, r3
 *   0x08269f22  strb r5, [r0, #8]
 *   0x08269f24  ldr r0, [pc, #0x1f8]
 *   0x08269f26  bl #0x81cb184
 *   0x08269f2a  ldr r1, [pc, #0x1c8]
 *   0x08269f2c  add.w r3, r0, #9
 *   0x08269f30  add r2, sp, #0x38
 *   0x08269f32  movs r0, #0
 *   0x08269f34  bl #0x826b74c
 *   0x08269f38  ldr r0, [pc, #0x1ec]
 *   0x08269f3a  bl #0x81cb184
 *   0x08269f3e  ldr r2, [pc, #0x1ec]
 *   0x08269f40  ldr.w r3, [r4, #0x11c]
 *   0x08269f44  add.w r1, r0, #9
 *   0x08269f48  add r0, sp, #0x38
 *   0x08269f4a  bl #0x83062e0
 *   0x08269f4e  ldr r0, [pc, #0x1d8]
 *   0x08269f50  bl #0x81cb184
 *   0x08269f54  add r3, sp, #0x38
 *   0x08269f56  add r0, r3
 *   0x08269f58  strb r5, [r0, #8]
 *   0x08269f5a  ldr r0, [pc, #0x1cc]
 *   0x08269f5c  bl #0x81cb184
 *   0x08269f60  ldr r1, [pc, #0x190]
 *   0x08269f62  add.w r3, r0, #9
 *   0x08269f66  add r2, sp, #0x38
 *   0x08269f68  movs r0, #0
 *   0x08269f6a  bl #0x826b74c
 *   0x08269f6e  ldr r0, [pc, #0x1c0]
 *   0x08269f70  bl #0x81cb184
 *   0x08269f74  ldr r2, [pc, #0x1bc]
 *   0x08269f76  ldr.w r3, [r4, #0x120]
 *   0x08269f7a  add.w r1, r0, #9
 *   0x08269f7e  add r0, sp, #0x38
 *   0x08269f80  bl #0x83062e0
 *   0x08269f84  ldr r0, [pc, #0x1a8]
 *   0x08269f86  bl #0x81cb184
 *   0x08269f8a  add r3, sp, #0x38
 *   0x08269f8c  add r0, r3
 *   0x08269f8e  strb r5, [r0, #8]
 *   0x08269f90  ldr r0, [pc, #0x19c]
 *   0x08269f92  bl #0x81cb184
 *   0x08269f96  ldr r1, [pc, #0x15c]
 *   0x08269f98  add.w r3, r0, #9
 *   0x08269f9c  add r2, sp, #0x38
 *   0x08269f9e  movs r0, #0
 *   0x08269fa0  bl #0x826b74c
 *   0x08269fa4  ldr r0, [pc, #0x190]
 *   0x08269fa6  bl #0x81cb184
 *   0x08269faa  ldr r2, [pc, #0x190]
 *   0x08269fac  ldr.w r3, [r4, #0x124]
 *   0x08269fb0  add.w r1, r0, #9
 *   0x08269fb4  add r0, sp, #0x38
 *   0x08269fb6  bl #0x83062e0
 *   0x08269fba  ldr r0, [pc, #0x17c]
 *   0x08269fbc  bl #0x81cb184
 *   0x08269fc0  add r3, sp, #0x38
 *   0x08269fc2  add r0, r3
 *   0x08269fc4  strb r5, [r0, #8]
 *   0x08269fc6  ldr r0, [pc, #0x170]
 *   0x08269fc8  bl #0x81cb184
 *   0x08269fcc  ldr r1, [pc, #0x124]
 *   0x08269fce  add.w r3, r0, #9
 *   0x08269fd2  add r2, sp, #0x38
 *   0x08269fd4  movs r0, #0
 *   0x08269fd6  bl #0x826b74c
 *   0x08269fda  movs r5, #1
 *   0x08269fdc  cmp r5, #7
 *   0x08269fde  bne.w #0x826a6ae
 *   0x08269fe2  ldr r0, [pc, #0x15c]
 *   0x08269fe4  ldr.w r8, [pc, #0x180]
 *   0x08269fe8  ldr.w sb, [pc, #0x108]
 *   0x08269fec  bl #0x81cb184
 *   0x08269ff0  ldr r2, [pc, #0x150]
 *   0x08269ff2  ldr.w r3, [r4, #0x140]
 *   0x08269ff6  add.w r1, r0, #9
 *   0x08269ffa  add r0, sp, #0x38
 *   0x08269ffc  bl #0x83062e0
 *   0x0826a000  ldr r0, [pc, #0x13c]
 *   0x0826a002  bl #0x81cb184
 *   0x0826a006  add r3, sp, #0x38
 *   0x0826a008  add r0, r3
 *   0x0826a00a  movs r5, #0xa
 *   0x0826a00c  strb r5, [r0, #8]
 *   0x0826a00e  ldr r0, [pc, #0x130]
 *   0x0826a010  bl #0x81cb184
 *   0x0826a014  ldr r1, [pc, #0xdc]
 *   0x0826a016  add.w r3, r0, #9
 *   0x0826a01a  add r2, sp, #0x38
 *   0x0826a01c  movs r0, #0
 *   0x0826a01e  bl #0x826b74c
 *   0x0826a022  ldr r0, [pc, #0x124]
 *   0x0826a024  bl #0x81cb184
 *   0x0826a028  ldr r2, [pc, #0x120]
 *   0x0826a02a  ldr.w r3, [r4, #0x144]
 *   0x0826a02e  add.w r1, r0, #9
 *   0x0826a032  add r0, sp, #0x38
 *   0x0826a034  bl #0x83062e0
 *   0x0826a038  ldr r0, [pc, #0x10c]
 *   0x0826a03a  bl #0x81cb184
 *   0x0826a03e  add r3, sp, #0x38
 *   0x0826a040  add r0, r3
 *   0x0826a042  add.w r7, r4, #0x148
 *   0x0826a046  strb r5, [r0, #8]
 *   0x0826a048  ldr r0, [pc, #0xfc]
 *   0x0826a04a  bl #0x81cb184
 *   0x0826a04e  ldr r1, [pc, #0xa4]
 *   0x0826a050  add.w r3, r0, #9
 *   0x0826a054  add r2, sp, #0x38
 *   0x0826a056  movs r0, #0
 *   0x0826a058  bl #0x826b74c
 *   0x0826a05c  ldr r0, [pc, #0xf0]
 *   0x0826a05e  bl #0x81cb184
 *   0x0826a062  ldr r2, [pc, #0xf0]
 *   0x0826a064  ldr.w r3, [r4, #0x148]
 *   0x0826a068  add.w r1, r0, #9
 *   0x0826a06c  add r0, sp, #0x38
 *   0x0826a06e  bl #0x83062e0
 *   0x0826a072  ldr r0, [pc, #0xdc]
 *   0x0826a074  bl #0x81cb184
 *   0x0826a078  add r3, sp, #0x38
 *   0x0826a07a  add r0, r3
 *   0x0826a07c  strb r5, [r0, #8]
 *   0x0826a07e  ldr r0, [pc, #0xd0]
 *   0x0826a080  bl #0x81cb184
 *   0x0826a084  ldr r1, [pc, #0x6c]
 *   0x0826a086  add.w r3, r0, #9
 *   0x0826a08a  add r2, sp, #0x38
 *   0x0826a08c  movs r0, #0
 *   0x0826a08e  bl #0x826b74c
 *   0x0826a092  movs r5, #2
 *   0x0826a094  cmp r5, #7
 *   0x0826a096  bne.w #0x826a6d6
 *   0x0826a09a  ldr r0, [pc, #0xbc]
 *   0x0826a09c  ldr.w r8, [pc, #0xcc]
 *   0x0826a0a0  ldr.w sb, [pc, #0x50]
 *   0x0826a0a4  bl #0x81cb184
 *   0x0826a0a8  ldr.w r3, [r4, #0x160]
 *   0x0826a0ac  ldr r2, [pc, #0xac]
 *   0x0826a0ae  add.w r1, r0, #9
 *   0x0826a0b2  add r0, sp, #0x38
 *   0x0826a0b4  bl #0x83062e0
 *   0x0826a0b8  movs r3, #0xa
 *   0x0826a0ba  strb.w r3, [sp, #0x4b]
 *   0x0826a0be  ldr r1, [pc, #0x34]
 *   0x0826a0c0  movs r3, #0x14
 *   0x0826a0c2  add r2, sp, #0x38
 *   0x0826a0c4  movs r0, #0
 *   0x0826a0c6  bl #0x826b74c
 *   0x0826a0ca  add.w r7, r4, #0x160
 *   0x0826a0ce  movs r5, #1
 *   0x0826a0d0  cmp r5, #7
 *   0x0826a0d2  bne.w #0x826a6fe
 *   0x0826a0d6  ldr r0, [pc, #0x88]
 *   0x0826a0d8  ldr.w sb, [pc, #0x94]
 *   0x0826a0dc  ldr.w r8, [pc, #0x14]
 *   0x0826a0e0  ldr.w sl, [pc, #0x90]
 *   0x0826a0e4  bl #0x81cb184
 *   0x0826a0e8  ldr r2, [pc, #0x78]
 *   0x0826a0ea  ldr.w r3, [r4, #0x17c]
 *   0x0826a0ee  b #0x826a178
 *   0x0826a178  add.w r1, r0, #9
 *   0x0826a17c  add r0, sp, #0x38
 *   0x0826a17e  bl #0x83062e0
 *   0x0826a182  ldr r0, [pc, #0x318]
 *   0x0826a184  bl #0x81cb184
 *   0x0826a188  add r3, sp, #0x38
 *   0x0826a18a  add r0, r3
 *   0x0826a18c  movs r5, #0xa
 *   0x0826a18e  strb r5, [r0, #8]
 *   0x0826a190  ldr r0, [pc, #0x308]
 *   0x0826a192  bl #0x81cb184
 *   0x0826a196  ldr r1, [pc, #0x308]
 *   0x0826a198  add.w r3, r0, #9
 *   0x0826a19c  add r2, sp, #0x38
 *   0x0826a19e  movs r0, #0
 *   0x0826a1a0  bl #0x826b74c
 *   0x0826a1a4  ldr r0, [pc, #0x2fc]
 *   0x0826a1a6  bl #0x81cb184
 *   0x0826a1aa  ldr r2, [pc, #0x2fc]
 *   0x0826a1ac  ldr.w r3, [r4, #0x180]
 *   0x0826a1b0  add.w r1, r0, #9
 *   0x0826a1b4  add r0, sp, #0x38
 *   0x0826a1b6  bl #0x83062e0
 *   0x0826a1ba  ldr r0, [pc, #0x2f0]
 *   0x0826a1bc  bl #0x81cb184
 *   0x0826a1c0  add r3, sp, #0x38
 *   0x0826a1c2  add r0, r3
 *   0x0826a1c4  add.w r7, r4, #0x1a8
 *   0x0826a1c8  strb r5, [r0, #8]
 *   0x0826a1ca  ldr r0, [pc, #0x2e0]
 *   0x0826a1cc  bl #0x81cb184
 *   0x0826a1d0  ldr r1, [pc, #0x2cc]
 *   0x0826a1d2  add.w r3, r0, #9
 *   0x0826a1d6  add r2, sp, #0x38
 *   0x0826a1d8  movs r0, #0
 *   0x0826a1da  bl #0x826b74c
 *   0x0826a1de  ldr r0, [pc, #0x2d0]
 *   0x0826a1e0  bl #0x81cb184
 *   0x0826a1e4  ldr r2, [pc, #0x2cc]
 *   0x0826a1e6  ldr.w r3, [r4, #0x184]
 *   0x0826a1ea  add.w r1, r0, #9
 *   0x0826a1ee  add r0, sp, #0x38
 *   0x0826a1f0  bl #0x83062e0
 *   0x0826a1f4  ldr r0, [pc, #0x2b8]
 *   0x0826a1f6  bl #0x81cb184
 *   0x0826a1fa  add r3, sp, #0x38
 *   0x0826a1fc  add r0, r3
 *   0x0826a1fe  strb r5, [r0, #8]
 *   0x0826a200  ldr r0, [pc, #0x2ac]
 *   0x0826a202  bl #0x81cb184
 *   0x0826a206  ldr r1, [pc, #0x298]
 *   0x0826a208  add.w r3, r0, #9
 *   0x0826a20c  add r2, sp, #0x38
 *   0x0826a20e  movs r0, #0
 *   0x0826a210  bl #0x826b74c
 *   0x0826a214  ldr r0, [pc, #0x2a0]
 *   0x0826a216  bl #0x81cb184
 *   0x0826a21a  ldr r2, [pc, #0x2a0]
 *   0x0826a21c  ldr.w r3, [r4, #0x188]
 *   0x0826a220  add.w r1, r0, #9
 *   0x0826a224  add r0, sp, #0x38
 *   0x0826a226  bl #0x83062e0
 *   0x0826a22a  ldr r0, [pc, #0x28c]
 *   0x0826a22c  bl #0x81cb184
 *   0x0826a230  add r3, sp, #0x38
 *   0x0826a232  add r0, r3
 *   0x0826a234  strb r5, [r0, #8]
 *   0x0826a236  ldr r0, [pc, #0x280]
 *   0x0826a238  bl #0x81cb184
 *   0x0826a23c  ldr r1, [pc, #0x260]
 *   0x0826a23e  add.w r3, r0, #9
 *   0x0826a242  add r2, sp, #0x38
 *   0x0826a244  movs r0, #0
 *   0x0826a246  bl #0x826b74c
 *   0x0826a24a  ldr r0, [pc, #0x274]
 *   0x0826a24c  bl #0x81cb184
 *   0x0826a250  ldr r2, [pc, #0x270]
 *   0x0826a252  ldr.w r3, [r4, #0x18c]
 *   0x0826a256  add.w r1, r0, #9
 *   0x0826a25a  add r0, sp, #0x38
 *   0x0826a25c  bl #0x83062e0
 *   0x0826a260  ldr r0, [pc, #0x25c]
 *   0x0826a262  bl #0x81cb184
 *   0x0826a266  add r3, sp, #0x38
 *   0x0826a268  add r0, r3
 *   0x0826a26a  strb r5, [r0, #8]
 *   0x0826a26c  ldr r0, [pc, #0x250]
 *   0x0826a26e  bl #0x81cb184
 *   0x0826a272  ldr r1, [pc, #0x22c]
 *   0x0826a274  add.w r3, r0, #9
 *   0x0826a278  add r2, sp, #0x38
 *   0x0826a27a  movs r0, #0
 *   0x0826a27c  bl #0x826b74c
 *   0x0826a280  ldr r0, [pc, #0x244]
 *   0x0826a282  bl #0x81cb184
 *   0x0826a286  ldr r2, [pc, #0x244]
 *   0x0826a288  ldr.w r3, [r4, #0x190]
 *   0x0826a28c  add.w r1, r0, #9
 *   0x0826a290  add r0, sp, #0x38
 *   0x0826a292  bl #0x83062e0
 *   0x0826a296  ldr r0, [pc, #0x230]
 *   0x0826a298  bl #0x81cb184
 *   0x0826a29c  add r3, sp, #0x38
 *   0x0826a29e  add r0, r3
 *   0x0826a2a0  strb r5, [r0, #8]
 *   0x0826a2a2  ldr r0, [pc, #0x224]
 *   0x0826a2a4  bl #0x81cb184
 *   0x0826a2a8  ldr r1, [pc, #0x1f4]
 *   0x0826a2aa  add.w r3, r0, #9
 *   0x0826a2ae  add r2, sp, #0x38
 *   0x0826a2b0  movs r0, #0
 *   0x0826a2b2  bl #0x826b74c
 *   0x0826a2b6  ldr r0, [pc, #0x218]
 *   0x0826a2b8  bl #0x81cb184
 *   0x0826a2bc  ldr r2, [pc, #0x214]
 *   0x0826a2be  ldr.w r3, [r4, #0x194]
 *   0x0826a2c2  add.w r1, r0, #9
 *   0x0826a2c6  add r0, sp, #0x38
 *   0x0826a2c8  bl #0x83062e0
 *   0x0826a2cc  ldr r0, [pc, #0x200]
 *   0x0826a2ce  bl #0x81cb184
 *   0x0826a2d2  add r3, sp, #0x38
 *   0x0826a2d4  add r0, r3
 *   0x0826a2d6  strb r5, [r0, #8]
 *   0x0826a2d8  ldr r0, [pc, #0x1f4]
 *   0x0826a2da  bl #0x81cb184
 *   0x0826a2de  ldr r1, [pc, #0x1c0]
 *   0x0826a2e0  add.w r3, r0, #9
 *   0x0826a2e4  add r2, sp, #0x38
 *   0x0826a2e6  movs r0, #0
 *   0x0826a2e8  bl #0x826b74c
 *   0x0826a2ec  ldr r0, [pc, #0x1e8]
 *   0x0826a2ee  bl #0x81cb184
 *   0x0826a2f2  ldr r2, [pc, #0x1e8]
 *   0x0826a2f4  ldr.w r3, [r4, #0x198]
 *   0x0826a2f8  add.w r1, r0, #9
 *   0x0826a2fc  add r0, sp, #0x38
 *   0x0826a2fe  bl #0x83062e0
 *   0x0826a302  ldr r0, [pc, #0x1d4]
 *   0x0826a304  bl #0x81cb184
 *   0x0826a308  add r3, sp, #0x38
 *   0x0826a30a  add r0, r3
 *   0x0826a30c  strb r5, [r0, #8]
 *   0x0826a30e  ldr r0, [pc, #0x1c8]
 *   0x0826a310  bl #0x81cb184
 *   0x0826a314  ldr r1, [pc, #0x188]
 *   0x0826a316  add.w r3, r0, #9
 *   0x0826a31a  add r2, sp, #0x38
 *   0x0826a31c  movs r0, #0
 *   0x0826a31e  bl #0x826b74c
 *   0x0826a322  ldr r0, [pc, #0x1bc]
 *   0x0826a324  bl #0x81cb184
 *   0x0826a328  ldr r2, [pc, #0x1b8]
 *   0x0826a32a  ldr.w r3, [r4, #0x19c]
 *   0x0826a32e  add.w r1, r0, #9
 *   0x0826a332  add r0, sp, #0x38
 *   0x0826a334  bl #0x83062e0
 *   0x0826a338  ldr r0, [pc, #0x1a4]
 *   0x0826a33a  bl #0x81cb184
 *   0x0826a33e  add r3, sp, #0x38
 *   0x0826a340  add r0, r3
 *   0x0826a342  strb r5, [r0, #8]
 *   0x0826a344  ldr r0, [pc, #0x198]
 *   0x0826a346  bl #0x81cb184
 *   0x0826a34a  ldr r1, [pc, #0x154]
 *   0x0826a34c  add.w r3, r0, #9
 *   0x0826a350  add r2, sp, #0x38
 *   0x0826a352  movs r0, #0
 *   0x0826a354  bl #0x826b74c
 *   0x0826a358  ldr r0, [pc, #0x18c]
 *   0x0826a35a  bl #0x81cb184
 *   0x0826a35e  ldr r2, [pc, #0x18c]
 *   0x0826a360  ldr.w r3, [r4, #0x1a0]
 *   0x0826a364  add.w r1, r0, #9
 *   0x0826a368  add r0, sp, #0x38
 *   0x0826a36a  bl #0x83062e0
 *   0x0826a36e  ldr r0, [pc, #0x178]
 *   0x0826a370  bl #0x81cb184
 *   0x0826a374  add r3, sp, #0x38
 *   0x0826a376  add r0, r3
 *   0x0826a378  strb r5, [r0, #8]
 *   0x0826a37a  ldr r0, [pc, #0x16c]
 *   0x0826a37c  bl #0x81cb184
 *   0x0826a380  ldr r1, [pc, #0x11c]
 *   0x0826a382  add.w r3, r0, #9
 *   0x0826a386  add r2, sp, #0x38
 *   0x0826a388  movs r0, #0
 *   0x0826a38a  bl #0x826b74c
 *   0x0826a38e  ldr r0, [pc, #0x160]
 *   0x0826a390  bl #0x81cb184
 *   0x0826a394  ldr r2, [pc, #0x15c]
 *   0x0826a396  ldr.w r3, [r4, #0x1a4]
 *   0x0826a39a  add.w r1, r0, #9
 *   0x0826a39e  add r0, sp, #0x38
 *   0x0826a3a0  bl #0x83062e0
 *   0x0826a3a4  ldr r0, [pc, #0x148]
 *   0x0826a3a6  bl #0x81cb184
 *   0x0826a3aa  add r3, sp, #0x38
 *   0x0826a3ac  add r0, r3
 *   0x0826a3ae  strb r5, [r0, #8]
 *   0x0826a3b0  ldr r0, [pc, #0x13c]
 *   0x0826a3b2  bl #0x81cb184
 *   0x0826a3b6  ldr r1, [pc, #0xe8]
 *   0x0826a3b8  add.w r3, r0, #9
 *   0x0826a3bc  add r2, sp, #0x38
 *   0x0826a3be  movs r0, #0
 *   0x0826a3c0  bl #0x826b74c
 *   0x0826a3c4  ldr r0, [pc, #0x130]
 *   0x0826a3c6  bl #0x81cb184
 *   0x0826a3ca  ldr r2, [pc, #0x130]
 *   0x0826a3cc  ldr.w r3, [r4, #0x1a8]
 *   0x0826a3d0  add.w r1, r0, #9
 *   0x0826a3d4  add r0, sp, #0x38
 *   0x0826a3d6  bl #0x83062e0
 *   0x0826a3da  ldr r0, [pc, #0x11c]
 *   0x0826a3dc  bl #0x81cb184
 *   0x0826a3e0  add r3, sp, #0x38
 *   0x0826a3e2  add r0, r3
 *   0x0826a3e4  strb r5, [r0, #8]
 *   0x0826a3e6  ldr r0, [pc, #0x110]
 *   0x0826a3e8  bl #0x81cb184
 *   0x0826a3ec  ldr r1, [pc, #0xb0]
 *   0x0826a3ee  add.w r3, r0, #9
 *   0x0826a3f2  add r2, sp, #0x38
 *   0x0826a3f4  movs r0, #0
 *   0x0826a3f6  bl #0x826b74c
 *   0x0826a3fa  ldr r0, [pc, #0x104]
 *   0x0826a3fc  bl #0x81cb184
 *   0x0826a400  ldr r2, [pc, #0x100]
 *   0x0826a402  ldr.w r3, [r4, #0x1ac]
 *   0x0826a406  add.w r1, r0, #9
 *   0x0826a40a  add r0, sp, #0x38
 *   0x0826a40c  bl #0x83062e0
 *   0x0826a410  ldr r0, [pc, #0xec]
 *   0x0826a412  bl #0x81cb184
 *   0x0826a416  add r3, sp, #0x38
 *   0x0826a418  add r0, r3
 *   0x0826a41a  strb r5, [r0, #8]
 *   0x0826a41c  ldr r0, [pc, #0xe0]
 *   0x0826a41e  bl #0x81cb184
 *   0x0826a422  ldr r1, [pc, #0x7c]
 *   0x0826a424  add.w r3, r0, #9
 *   0x0826a428  add r2, sp, #0x38
 *   0x0826a42a  movs r0, #0
 *   0x0826a42c  bl #0x826b74c
 *   0x0826a430  movs r5, #0
 *   0x0826a432  cmp r5, #8
 *   0x0826a434  bne.w #0x826a726
 *   0x0826a438  ldr.w sb, [pc, #0xdc]
 *   0x0826a43c  ldr.w r8, [pc, #0x60]
 *   0x0826a440  ldr.w sl, [pc, #0xd8]
 *   0x0826a444  add.w r7, r4, #0x1e8
 *   0x0826a448  movs r5, #0
 *   0x0826a44a  cmp r5, #4
 *   0x0826a44c  bne.w #0x826a774
 *   0x0826a450  ldr r0, [pc, #0xb4]
 *   0x0826a452  bl #0x81cb184
 *   0x0826a456  ldr r2, [pc, #0xb4]
 *   0x0826a458  ldr.w r3, [r4, #0x210]
 *   0x0826a45c  add.w r1, r0, #9
 *   0x0826a460  add r0, sp, #0x38
 *   0x0826a462  bl #0x83062e0
 *   0x0826a466  ldr r0, [pc, #0xa0]
 *   0x0826a468  bl #0x81cb184
 *   0x0826a46c  add r3, sp, #0x38
 *   0x0826a46e  add r0, r3
 *   0x0826a470  movs r5, #0xa
 *   0x0826a472  strb r5, [r0, #8]
 *   0x0826a474  ldr r0, [pc, #0x90]
 *   0x0826a476  bl #0x81cb184
 *   0x0826a47a  ldr r1, [pc, #0x24]
 *   0x0826a47c  add.w r3, r0, #9
 *   0x0826a480  add r2, sp, #0x38
 *   0x0826a482  movs r0, #0
 *   0x0826a484  bl #0x826b74c
 *   0x0826a488  ldr r0, [pc, #0x84]
 *   0x0826a48a  bl #0x81cb184
 *   0x0826a48e  ldr r2, [pc, #0x84]
 *   0x0826a490  ldr.w r3, [r4, #0x214]
 *   0x0826a494  add.w r1, r0, #9
 *   0x0826a498  add r0, sp, #0x38
 *   0x0826a49a  b #0x826a520
 *   0x0826a520  bl #0x83062e0
 *   0x0826a524  ldr r0, [pc, #0x29c]
 *   0x0826a526  bl #0x81cb184
 *   0x0826a52a  add r3, sp, #0x38
 *   0x0826a52c  add r0, r3
 *   0x0826a52e  strb r5, [r0, #8]
 *   0x0826a530  ldr r0, [pc, #0x290]
 *   0x0826a532  bl #0x81cb184
 *   0x0826a536  ldr r1, [pc, #0x290]
 *   0x0826a538  add.w r3, r0, #9
 *   0x0826a53c  add r2, sp, #0x38
 *   0x0826a53e  movs r0, #0
 *   0x0826a540  bl #0x826b74c
 *   0x0826a544  ldr r0, [pc, #0x284]
 *   0x0826a546  bl #0x81cb184
 *   0x0826a54a  ldr r2, [pc, #0x284]
 *   0x0826a54c  ldr.w r3, [r4, #0x218]
 *   0x0826a550  add.w r1, r0, #9
 *   0x0826a554  add r0, sp, #0x38
 *   0x0826a556  bl #0x83062e0
 *   0x0826a55a  ldr r0, [pc, #0x270]
 *   0x0826a55c  bl #0x81cb184
 *   0x0826a560  add r3, sp, #0x38
 *   0x0826a562  add r0, r3
 *   0x0826a564  strb r5, [r0, #8]
 *   0x0826a566  ldr r0, [pc, #0x264]
 *   0x0826a568  bl #0x81cb184
 *   0x0826a56c  ldr r1, [pc, #0x258]
 *   0x0826a56e  add.w r3, r0, #9
 *   0x0826a572  add r2, sp, #0x38
 *   0x0826a574  movs r0, #0
 *   0x0826a576  bl #0x826b74c
 *   0x0826a57a  ldr r0, [pc, #0x258]
 *   0x0826a57c  bl #0x81cb184
 *   0x0826a580  ldr r2, [pc, #0x254]
 *   0x0826a582  ldr.w r3, [r4, #0x21c]
 *   0x0826a586  add.w r1, r0, #9
 *   0x0826a58a  add r0, sp, #0x38
 *   0x0826a58c  bl #0x83062e0
 *   0x0826a590  ldr r0, [pc, #0x240]
 *   0x0826a592  bl #0x81cb184
 *   0x0826a596  add r3, sp, #0x38
 *   0x0826a598  add r0, r3
 *   0x0826a59a  strb r5, [r0, #8]
 *   0x0826a59c  ldr r0, [pc, #0x234]
 *   0x0826a59e  bl #0x81cb184
 *   0x0826a5a2  ldr r1, [pc, #0x224]
 *   0x0826a5a4  add.w r3, r0, #9
 *   0x0826a5a8  add r2, sp, #0x38
 *   0x0826a5aa  movs r0, #0
 *   0x0826a5ac  bl #0x826b74c
 *   0x0826a5b0  ldr r0, [pc, #0x228]
 *   0x0826a5b2  bl #0x81cb184
 *   0x0826a5b6  ldr r2, [pc, #0x228]
 *   0x0826a5b8  ldr.w r3, [r4, #0x220]
 *   0x0826a5bc  add.w r1, r0, #9
 *   0x0826a5c0  add r0, sp, #0x38
 *   0x0826a5c2  bl #0x83062e0
 *   0x0826a5c6  ldr r0, [pc, #0x214]
 *   0x0826a5c8  bl #0x81cb184
 *   0x0826a5cc  add r3, sp, #0x38
 *   0x0826a5ce  add r0, r3
 *   0x0826a5d0  strb r5, [r0, #8]
 *   0x0826a5d2  ldr r0, [pc, #0x208]
 *   0x0826a5d4  bl #0x81cb184
 *   0x0826a5d8  ldr r1, [pc, #0x1ec]
 *   0x0826a5da  add.w r3, r0, #9
 *   0x0826a5de  add r2, sp, #0x38
 *   0x0826a5e0  movs r0, #0
 *   0x0826a5e2  bl #0x826b74c
 *   0x0826a5e6  ldr r0, [pc, #0x1fc]
 *   0x0826a5e8  bl #0x81cb184
 *   0x0826a5ec  ldr r2, [pc, #0x1f8]
 *   0x0826a5ee  ldr.w r3, [r4, #0x224]
 *   0x0826a5f2  add.w r1, r0, #9
 *   0x0826a5f6  add r0, sp, #0x38
 *   0x0826a5f8  bl #0x83062e0
 *   0x0826a5fc  ldr r0, [pc, #0x1e4]
 *   0x0826a5fe  bl #0x81cb184
 *   0x0826a602  add r3, sp, #0x38
 *   0x0826a604  add r0, r3
 *   0x0826a606  strb r5, [r0, #8]
 *   0x0826a608  ldr r0, [pc, #0x1d8]
 *   0x0826a60a  bl #0x81cb184
 *   0x0826a60e  add r2, sp, #0x38
 *   0x0826a610  add.w r3, r0, #9
 *   0x0826a614  ldr r1, [pc, #0x1b0]
 *   0x0826a616  movs r0, #0
 *   0x0826a618  bl #0x826b74c
 *   0x0826a61c  ldr r3, [pc, #0x1cc]
 *   0x0826a61e  add r2, sp, #0x1c
 *   0x0826a620  add.w r5, r3, #0x18
 *   0x0826a624  ldr r0, [r3]
 *   0x0826a626  ldr r1, [r3, #4]
 *   0x0826a628  mov r4, r2
 *   0x0826a62a  stm r4!, {r0, r1}
 *   0x0826a62c  adds r3, #8
 *   0x0826a62e  cmp r3, r5
 *   0x0826a630  mov r2, r4
 *   0x0826a632  bne #0x826a624
 *   0x0826a634  ldrb r3, [r3]
 *   0x0826a636  strb r3, [r4]
 *   0x0826a638  add r0, sp, #0x1c
 *   0x0826a63a  bl #0x81cb184
 *   0x0826a63e  ldr r1, [pc, #0x188]
 *   0x0826a640  mov r3, r0
 *   0x0826a642  add r2, sp, #0x1c
 *   0x0826a644  movs r0, #0
 *   0x0826a646  bl #0x826b74c
 *   0x0826a64a  mov.w r3, #0x228
 *   0x0826a64e  str r3, [r6, #0x2c]
 *   0x0826a650  b.w #0x82694cc
 *   0x0826a654  movs r4, #0
 *   0x0826a656  b.w #0x8269500
 *   0x0826a65a  ldr.w r3, [r4, r5, lsl #2]
 *   0x0826a65e  str r3, [sp]
 *   0x0826a660  mov r2, r7
 *   0x0826a662  mov r3, r5
 *   0x0826a664  movs r1, #0x11
 *   0x0826a666  add r0, sp, #0x38
 *   0x0826a668  bl #0x83062e0
 *   0x0826a66c  movs r3, #0xa
 *   0x0826a66e  strb.w r3, [sp, #0x48]
 *   0x0826a672  add r2, sp, #0x38
 *   0x0826a674  movs r3, #0x11
 *   0x0826a676  mov r1, r8
 *   0x0826a678  movs r0, #0
 *   0x0826a67a  bl #0x826b74c
 *   0x0826a67e  adds r5, #1
 *   0x0826a680  b.w #0x8269c96
 *   0x0826a684  ldr.w r3, [r4, r5, lsl #2]
 *   0x0826a688  str r3, [sp]
 *   0x0826a68a  mov r2, r7
 *   0x0826a68c  mov r3, r5
 *   0x0826a68e  movs r1, #0x12
 *   0x0826a690  add r0, sp, #0x38
 *   0x0826a692  bl #0x83062e0
 *   0x0826a696  movs r3, #0xa
 *   0x0826a698  strb.w r3, [sp, #0x49]
 *   0x0826a69c  add r2, sp, #0x38
 *   0x0826a69e  movs r3, #0x12
 *   0x0826a6a0  mov r1, r8
 *   0x0826a6a2  movs r0, #0
 *   0x0826a6a4  bl #0x826b74c
 *   0x0826a6a8  adds r5, #1
 *   0x0826a6aa  b.w #0x8269ca2
 *   0x0826a6ae  ldr r3, [r7, #4]!
 *   0x0826a6b2  str r3, [sp]
 *   0x0826a6b4  mov r2, r8
 *   0x0826a6b6  mov r3, r5
 *   0x0826a6b8  movs r1, #0x12
 *   0x0826a6ba  add r0, sp, #0x38
 *   0x0826a6bc  bl #0x83062e0
 *   0x0826a6c0  movs r3, #0xa
 *   0x0826a6c2  strb.w r3, [sp, #0x49]
 *   0x0826a6c6  add r2, sp, #0x38
 *   0x0826a6c8  movs r3, #0x12
 *   0x0826a6ca  mov r1, sb
 *   0x0826a6cc  movs r0, #0
 *   0x0826a6ce  bl #0x826b74c
 *   0x0826a6d2  adds r5, #1
 *   0x0826a6d4  b #0x8269fdc
 *   0x0826a6d6  ldr r3, [r7, #4]!
 *   0x0826a6da  str r3, [sp]
 *   0x0826a6dc  mov r2, r8
 *   0x0826a6de  mov r3, r5
 *   0x0826a6e0  movs r1, #0x12
 *   0x0826a6e2  add r0, sp, #0x38
 *   0x0826a6e4  bl #0x83062e0
 *   0x0826a6e8  movs r3, #0xa
 *   0x0826a6ea  strb.w r3, [sp, #0x49]
 *   0x0826a6ee  add r2, sp, #0x38
 *   0x0826a6f0  movs r3, #0x12
 *   0x0826a6f2  mov r1, sb
 *   0x0826a6f4  movs r0, #0
 *   0x0826a6f6  bl #0x826b74c
 *   0x0826a6fa  adds r5, #1
 *   0x0826a6fc  b #0x826a094
 *   0x0826a6fe  ldr r3, [r7, #4]!
 *   0x0826a702  str r3, [sp]
 *   0x0826a704  mov r2, r8
 *   0x0826a706  mov r3, r5
 *   0x0826a708  movs r1, #0x16
 *   0x0826a70a  add r0, sp, #0x38
 *   0x0826a70c  bl #0x83062e0
 *   0x0826a710  movs r3, #0xa
 *   0x0826a712  strb.w r3, [sp, #0x4d]
 *   0x0826a716  add r2, sp, #0x38
 *   0x0826a718  movs r3, #0x16
 *   0x0826a71a  mov r1, sb
 *   0x0826a71c  movs r0, #0
 *   0x0826a71e  bl #0x826b74c
 *   0x0826a722  adds r5, #1
 *   0x0826a724  b #0x826a0d0
 *   0x0826a726  ldr.w r3, [r4, #0x1b0]
 *   0x0826a72a  add r3, r5
 *   0x0826a72c  str r3, [sp]
 *   0x0826a72e  mov r2, sb
 *   0x0826a730  mov r3, r5
 *   0x0826a732  movs r1, #0x14
 *   0x0826a734  add r0, sp, #0x38
 *   0x0826a736  adds r7, #8
 *   0x0826a738  bl #0x83062e0
 *   0x0826a73c  mov.w fp, #0xa
 *   0x0826a740  movs r3, #0x14
 *   0x0826a742  add r2, sp, #0x38
 *   0x0826a744  mov r1, r8
 *   0x0826a746  movs r0, #0
 *   0x0826a748  strb.w fp, [sp, #0x4b]
 *   0x0826a74c  bl #0x826b74c
 *   0x0826a750  ldr r3, [r7, #4]
 *   0x0826a752  str r3, [sp]
 *   0x0826a754  mov r2, sl
 *   0x0826a756  mov r3, r5
 *   0x0826a758  movs r1, #0x14
 *   0x0826a75a  add r0, sp, #0x38
 *   0x0826a75c  bl #0x83062e0
 *   0x0826a760  movs r3, #0x14
 *   0x0826a762  add r2, sp, #0x38
 *   0x0826a764  mov r1, r8
 *   0x0826a766  movs r0, #0
 *   0x0826a768  strb.w fp, [sp, #0x4b]
 *   0x0826a76c  adds r5, #1
 *   0x0826a76e  bl #0x826b74c
 *   0x0826a772  b #0x826a432
 *   0x0826a774  ldr.w r3, [r4, #0x1f0]
 *   0x0826a778  add r3, r5
 *   0x0826a77a  str r3, [sp]
 *   0x0826a77c  mov r2, sb
 *   0x0826a77e  mov r3, r5
 *   0x0826a780  movs r1, #0x14
 *   0x0826a782  add r0, sp, #0x38
 *   0x0826a784  adds r7, #8
 *   0x0826a786  bl #0x83062e0
 *   0x0826a78a  mov.w fp, #0xa
 *   0x0826a78e  movs r3, #0x14
 *   0x0826a790  add r2, sp, #0x38
 *   0x0826a792  mov r1, r8
 *   0x0826a794  movs r0, #0
 *   0x0826a796  strb.w fp, [sp, #0x4b]
 *   0x0826a79a  bl #0x826b74c
 *   0x0826a79e  ldr r3, [r7, #4]
 *   0x0826a7a0  str r3, [sp]
 *   0x0826a7a2  mov r2, sl
 *   0x0826a7a4  mov r3, r5
 *   0x0826a7a6  movs r1, #0x14
 *   0x0826a7a8  add r0, sp, #0x38
 *   0x0826a7aa  bl #0x83062e0
 *   0x0826a7ae  movs r3, #0x14
 *   0x0826a7b0  add r2, sp, #0x38
 *   0x0826a7b2  mov r1, r8
 *   0x0826a7b4  movs r0, #0
 *   0x0826a7b6  strb.w fp, [sp, #0x4b]
 *   0x0826a7ba  adds r5, #1
 *   0x0826a7bc  bl #0x826b74c
 *   0x0826a7c0  b #0x826a44a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e4fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e50a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826774c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826b74c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082694a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082694a4;
L082694a4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x04024404u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = r0;
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0826a654;
L082694b8:
    r0 = ext_081e50a0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r0 = ext_081e4fc4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082694dc;
L082694c6:
    r0 = 0x0832AAB8u;
    r0 = ext_0826774c(r0, r1, r2, r3);
L082694cc:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082694dc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 352));
    if (r3 == 0) goto L082694ee;
L082694e2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 328));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 352)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 328)) = (uint32_t)r3;
L082694ee:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 400));
    if (r3 == 0) goto L08269500;
L082694f4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 328));
    r3 = (r3 & ~0x00000010u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 328)) = (uint32_t)r3;
L08269500:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = sh_lsl(r3, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0826950e;
L08269506:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = sh_lsl(r3, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08269ba4;
L0826950e:
    r0 = ext_081e50a0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08269ba4;
L08269518:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = 0x0832AADFu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = 0x0832AAFCu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = 0x0832AB0Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r0 = 0x0832AB1Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = 0x0832AB2Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = 0x0832AB3Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r0 = 0x0832AB4Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = 0x0832AB5Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = 0x0832AB6Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = 0x0832AB7Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r0 = 0x0832AB8Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r0 = 0x0832AB9Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r0 = 0x0832ABADu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = 0x0832ABBEu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r0 = 0x0832ABCFu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r0 = 0x0832ABE0u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r0 = 0x0832ABF1u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r0 = 0x0832AC02u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r0 = 0x0832AC13u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r0 = 0x0832AC24u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r0 = 0x0832AC35u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    r0 = 0x0832AC46u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    r0 = 0x0832AC57u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    r0 = 0x0832AC68u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92));
    r0 = 0x0832AC79u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    r0 = 0x0832AC8Au;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    r0 = 0x0832AC9Bu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    r0 = 0x0832ACACu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 108));
    r0 = 0x0832ACBDu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 112));
    r0 = 0x0832ACCEu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 116));
    r0 = 0x0832ACDFu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120));
    r0 = 0x0832ACF0u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 124));
    r0 = 0x0832AD01u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    r0 = 0x0832AD12u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    r0 = 0x0832AD23u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    r0 = 0x0832AD34u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    r0 = 0x0832AD45u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 144));
    r0 = 0x0832AD56u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 148));
    r0 = 0x0832AD67u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r0 = 0x0832AD78u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = 0x0832AD89u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 160));
    r0 = 0x0832AD9Au;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = 0x0832ADABu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 168));
    r0 = 0x0832ADBCu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r0 = 0x0832ADCDu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = 0x0832ADDEu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 180));
    r0 = 0x0832ADEFu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    r0 = 0x0832AE00u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188));
    r0 = 0x0832AE11u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 192));
    r0 = 0x0832AE22u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196));
    r0 = 0x0832AE33u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 200));
    r0 = 0x0832AE44u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 204));
    r0 = 0x0832AE55u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 208));
    r0 = 0x0832AE66u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r0 = 0x0832AE77u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    r0 = 0x0832AE88u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r0 = 0x0832AE99u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r0 = 0x0832AEAAu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228));
    r0 = 0x0832AEBBu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 232));
    r0 = 0x0832AECCu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 236));
    r0 = 0x0832AEDDu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 240));
    r0 = 0x0832AEEEu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 244));
    r0 = 0x0832AEFFu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 248));
    r0 = 0x0832AF10u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 252));
    r0 = 0x0832AF21u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r0 = 0x0832AF32u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    r0 = 0x0832AF49u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 264));
    r0 = 0x0832AF61u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 268));
    r0 = 0x0832AF72u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 272));
    r0 = 0x0832AF83u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 276));
    r0 = 0x0832B438u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280));
    r0 = 0x0832AF96u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r0 = 0x0832AFABu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 288));
    r0 = 0x0832AFC0u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292));
    r0 = 0x0832B050u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 296));
    r0 = 0x0832AFD5u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 300));
    r0 = 0x0832AFE6u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 304));
    r0 = 0x0832AFF7u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 308));
    r0 = 0x0832B008u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r0 = 0x0832B019u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 316));
    r0 = 0x0832B02Au;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 320));
    r0 = 0x0832B03Bu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 324));
    r0 = 0x0832B04Eu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 328));
    r0 = 0x0832B05Fu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 332));
    r0 = 0x0832B06Eu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    goto L08269980;
L08269980:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 336));
    r0 = 0x0832B07Fu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 340));
    r0 = 0x0832B090u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 344));
    r0 = 0x0832B0A1u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 348));
    r0 = 0x0832B0B2u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 352));
    r0 = 0x0832B0C3u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 356));
    r0 = 0x0832B0D6u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 360));
    r0 = 0x0832B0EBu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 364));
    r0 = 0x0832B100u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 368));
    r0 = 0x0832B115u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 372));
    r0 = 0x0832B12Au;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 376));
    r0 = 0x0832B13Fu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 380));
    r0 = 0x0832B154u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 384));
    r0 = 0x0832B16Bu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 388));
    r0 = 0x0832B181u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 392));
    r0 = 0x0832B197u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396));
    r0 = 0x0832B1A6u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 400));
    r0 = 0x0832B1BBu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 404));
    r0 = 0x0832B1D2u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 408));
    r0 = 0x0832B1EBu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r0 = 0x0832B200u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r0 = 0x0832B215u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 420));
    r0 = 0x0832B22Au;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 424));
    r0 = 0x0832B23Fu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 428));
    r0 = 0x0832B254u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 432));
    r0 = 0x0832B269u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 436));
    r0 = 0x0832B27Cu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 440));
    r0 = 0x0832B28Fu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 444));
    r0 = 0x0832B2A2u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 448));
    r0 = 0x0832B2B5u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 452));
    r0 = 0x0832B2C8u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 456));
    r0 = 0x0832B2DBu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 460));
    r0 = 0x0832B2EEu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 464));
    r0 = 0x0832B301u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 468));
    r0 = 0x0832B314u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 472));
    r0 = 0x0832B327u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 476));
    r0 = 0x0832B33Au;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 480));
    r0 = 0x0832B34Du;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 484));
    r0 = 0x0832B360u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 488));
    r0 = 0x0832B373u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 492));
    r0 = 0x0832B386u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 496));
    r0 = 0x0832B399u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 500));
    r0 = 0x0832B3ACu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 504));
    r0 = 0x0832B3BFu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 508));
    r0 = 0x0832B3D2u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r0 = 0x0832B3E5u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 516));
    r0 = 0x0832B3F8u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 520));
    r0 = 0x0832B40Bu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 524));
    r0 = 0x0832B41Eu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 528));
    r0 = 0x0832B431u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 532));
    r0 = 0x0832B448u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 536));
    r0 = 0x0832B45Fu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 540));
    r0 = 0x0832B47Bu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 544));
    r0 = 0x0832B490u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 548));
    r0 = 0x0832B4A7u;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = 0x0832B4BCu;
    r0 = ext_0826774c(r0, r1, r2, r3);
L08269ba4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082694cc;
L08269bac:
    r8 = 0x142412ACu;
    r0 = ext_081e50a0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082694cc;
L08269bbe:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082694cc;
L08269bc4:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x0000003Cu;
    *(volatile uint32_t *)((_frame + 440)) = (uint32_t)r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r6 = 0x142412D0u;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 500));
    r3 = r4 + sh_lsl(r3, 4u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 48)) = (uint32_t)r3;
    r3 = 0x00000C00u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 52)) = (uint32_t)r3;
    r3 = 0xDEADBEEFu;
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08269c26;
L08269bf2:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 504));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08269c26;
L08269bfa:
    r2 = 0x00000200u;
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000058u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x0832B9BCu;
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r5;
    r3 = r9;
    r1 = 0x0000002Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000058u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000058u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000058u;
    r3 = r0;
    r1 = r8;
    r0 = r7;
    r0 = ext_0826b74c(r0, r1, r2, r3);
L08269c26:
    r0 = ext_081e50a0(r0, r1, r2, r3);
    r3 = 0x0832B941u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000008u;
    r7 = r3 + 0x00000010u;
L08269c32:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r5 = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4) = r1;
    r5 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    if (!fZ) goto L08269c32;
L08269c42:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5)) = (uint16_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000008u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000008u;
    r3 = r0;
    r1 = 0x142412ACu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r3 = 0x0832B954u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000058u;
    r7 = r3 + 0x00000018u;
L08269c64:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r5 = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4) = r1;
    r5 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    if (!fZ) goto L08269c64;
L08269c74:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5)) = (uint16_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000058u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r7 = 0x0832B4D7u;
    r8 = 0x142412ACu;
    r3 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000058u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08269c96:
    { int64_t _d = (int64_t)(r5) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826a65a;
L08269c9c:
    r7 = 0x0832B4D7u;
    r8 = 0x142412ACu;
L08269ca2:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826a684;
L08269ca8:
    r0 = 0x0832B4E5u;
    r8 = 0x0832B5DBu;
    r9 = 0x142412ACu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B4F5u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    goto L08269dc4;
L08269dc4:
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B4E5u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    r5 = 0x0000000Au;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B4E5u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B509u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B51Au;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B509u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    r7 = r4 + 0x00000124u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B509u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B52Fu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B539u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 264));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B52Fu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B52Fu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B547u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B551u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 268));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B547u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B547u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B55Fu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B56Bu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 272));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B55Fu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B55Fu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B86Eu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B87Eu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 276));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B86Eu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B86Eu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B57Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B589u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B57Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B57Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B59Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B5A9u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B59Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B59Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B5BBu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B5C9u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 288));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B5BBu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B5BBu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B608u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B612u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B608u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B608u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08269fdc:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826a6ae;
L08269fe2:
    r0 = 0x0832B5EAu;
    r8 = 0x0832B632u;
    r9 = 0x142412ACu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B5F6u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 320));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B5EAu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    r5 = 0x0000000Au;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B5EAu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B606u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B610u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 324));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B606u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    r7 = r4 + 0x00000148u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B606u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B61Eu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B626u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 328));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B61Eu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B61Eu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826a094:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826a6d6;
L0826a09a:
    r0 = 0x0832B641u;
    r8 = 0x0832B65Du;
    r9 = 0x142412ACu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 352));
    r2 = 0x0832B64Du;
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 459)) = (uint8_t)r3;
    r1 = 0x142412ACu;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r7 = r4 + 0x00000160u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826a0d0:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826a6fe;
L0826a0d6:
    r0 = 0x0832B670u;
    r9 = 0x0832B823u;
    r8 = 0x142412ACu;
    r10 = 0x0832B834u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B680u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 380));
    goto L0826a178;
L0826a178:
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B670u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    r5 = 0x0000000Au;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B670u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B694u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B6A3u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 384));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B6B4u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    r7 = r4 + 0x000001A8u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B6B4u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B6C1u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B6D0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 388));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B6C1u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B6C1u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B6E3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B6EBu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 392));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B6E3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B6E3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B6F7u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B705u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B6F7u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B6F7u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B717u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B727u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 400));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B717u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B717u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B73Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B74Du;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 404));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B73Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B73Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B763u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B771u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 408));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B763u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B763u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B783u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B791u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B783u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B783u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B7A3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B7B1u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B7A3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B7A3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B7C3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B7D1u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 420));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B7C3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B7C3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B7E3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B7F1u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 424));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B7E3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B7E3u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B803u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B811u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 428));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B803u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B803u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826a432:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826a726;
L0826a438:
    r9 = 0x0832B845u;
    r8 = 0x142412ACu;
    r10 = 0x0832B856u;
    r7 = r4 + 0x000001E8u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826a44a:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826a774;
L0826a450:
    r0 = 0x0832B867u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B877u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 528));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B867u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    r5 = 0x0000000Au;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B867u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B88Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B89Bu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 532));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    goto L0826a520;
L0826a520:
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B88Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B88Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B8AFu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B8C4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 536));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B8AFu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B8AFu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B8DDu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B8EBu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 540));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B8DDu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B8DDu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B8FDu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B90Du;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 544));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B8FDu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B8FDu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0 + 0x00000009u;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r0 = 0x0832B921u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832B92Fu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 548));
    r1 = r0 + 0x00000009u;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = 0x0832B921u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = r0 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r5;
    r0 = 0x0832B921u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r3 = r0 + 0x00000009u;
    r1 = 0x142412ACu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r3 = 0x0832B96Fu;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x0000001Cu;
    r5 = r3 + 0x00000018u;
L0826a624:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    r4 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    if (!fZ) goto L0826a624;
L0826a634:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x0000001Cu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x0000001Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r3 = 0x00000228u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 44)) = (uint32_t)r3;
    goto L082694cc;
L0826a654:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08269500;
L0826a65a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r5 << 2)));
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r3;
    r2 = r7;
    r3 = r5;
    r1 = 0x00000011u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 456)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08269c96;
L0826a684:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r5 << 2)));
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r3;
    r2 = r7;
    r3 = r5;
    r1 = 0x00000012u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 457)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08269ca2;
L0826a6ae:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r7 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r3;
    r2 = r8;
    r3 = r5;
    r1 = 0x00000012u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 457)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08269fdc;
L0826a6d6:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r7 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r3;
    r2 = r8;
    r3 = r5;
    r1 = 0x00000012u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 457)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0826a094;
L0826a6fe:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r7 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r3;
    r2 = r8;
    r3 = r5;
    r1 = 0x00000016u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 461)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r3 = 0x00000016u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0826a0d0;
L0826a726:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 432));
    r3 = r3 + r5;
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r3;
    r2 = r9;
    r3 = r5;
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    { uint64_t _s = (uint64_t)(r7) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r11 = 0x0000000Au;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r1 = r8;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 459)) = (uint8_t)r11;
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r3;
    r2 = r10;
    r3 = r5;
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r1 = r8;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 459)) = (uint8_t)r11;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = ext_0826b74c(r0, r1, r2, r3);
    goto L0826a432;
L0826a774:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 496));
    r3 = r3 + r5;
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r3;
    r2 = r9;
    r3 = r5;
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    { uint64_t _s = (uint64_t)(r7) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r11 = 0x0000000Au;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r1 = r8;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 459)) = (uint8_t)r11;
    r0 = ext_0826b74c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)((_frame + 384)) = (uint32_t)r3;
    r2 = r10;
    r3 = r5;
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 384) + 0x00000038u;
    r1 = r8;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 459)) = (uint8_t)r11;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = ext_0826b74c(r0, r1, r2, r3);
    goto L0826a44a;
    return r0;
}
