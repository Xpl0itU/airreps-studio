/* Ghidra decompilation of flash 0x082EB220 (FUN_082eb220) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 FUN_082eb220(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int *in_stack_00000004;
  
  iVar2 = *in_stack_00000004;
  if ((iVar2 < 1) || (*(int *)(*param_1 + 8) < iVar2)) {
    uVar1 = 0xffffffff;
  }
  else {
    param_1[7] = iVar2;
    uVar1 = 0;
  }
  return uVar1;
}

