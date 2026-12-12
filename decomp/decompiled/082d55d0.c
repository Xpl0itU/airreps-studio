/* Ghidra decompilation of flash 0x082D55D0 (FUN_082d55d0) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

uint FUN_082d55d0(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  for (uVar2 = (param_2 ^ param_1) & 0x1f; uVar2 != 0; uVar2 = uVar2 >> 1) {
    uVar1 = uVar1 + (uVar2 & 1) & 0xff;
  }
  return uVar1;
}

