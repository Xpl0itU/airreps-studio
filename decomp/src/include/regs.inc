@ regs.inc — shared assembler equates for proven hardware addresses
@ in the S865 CM4 app.
@
@ An equate emits no bytes, so using one in an asm-exact leaf cannot
@ change its section's bytes; tools/pipeline.py compiles with
@ -I src/include so future tranches may .include this file. The
@ current 441-leaf set contains no literal-pool loads (that class
@ was excluded from the tranche — see decomp/COVERAGE.md), so no
@ leaf body references these addresses yet; the equates are the
@ recovered definitions, ready for the tranches that do.
@
@ Evidence per line; see also include/ccni.h (C form of the CCNI
@ definitions).

@ --- ARM core (proven: s865-app-map.md reset path, decoded) -------
SCB_VTOR        = 0xE000ED08    @ set to 0x04000000 by pre-main
SCB_CPACR       = 0xE000ED88    @ FPU bits set by pre-main

@ --- CCNI (proven: dsp-emu/docs/cm4-dsp-boundary-cm4side.md) -----
CCNI_CM4_BASE   = 0xA2200000    @ CM4-originated CCNI block
CCNI_DSP0_BASE  = 0xA2210000    @ DSP0-originated CCNI block
CCNI_TX_PAYLOAD = 0x0428FC5C    @ 8 ch x 8 B
CCNI_RX_PAYLOAD = 0x0428FC9C    @ 8 ch x 8 B

@ --- Chip configuration (proven as decoded: s865-app-map.md §2) --
@ Block written by the reset code before scatter-load; module
@ identity is tentative in the app map (Airoha config/cache
@ control), the address and the unlock magic are proven.
CHIP_CFG_BASE   = 0xA2090000
CHIP_CFG_UNLOCK = 0x1456789A
