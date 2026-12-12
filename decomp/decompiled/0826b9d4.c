/* Ghidra decompilation of flash 0x0826B9D4 (FUN_0826b9d4) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

uint FUN_0826b9d4(uint *param_1,short *param_2)

{
  uint uVar1;
  
  uVar1 = *param_1;
  if (uVar1 != 0) {
    uVar1 = (uint)(*(short *)(uVar1 + 0xc) == *param_2);
  }
  return uVar1;
}

