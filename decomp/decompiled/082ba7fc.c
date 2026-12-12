/* Ghidra decompilation of flash 0x082BA7FC (FUN_082ba7fc) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined1 FUN_082ba7fc(uint param_1,uint param_2,int param_3,int param_4,char param_5)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  
  iVar3 = 0x3fb;
  if (param_5 != -0x80) {
    iVar3 = 0xfb;
  }
  if (param_3 == 0) {
    uVar2 = 0;
  }
  else if (param_4 == 0) {
    iVar1 = param_1 - param_2 * (param_1 / param_2);
    if (iVar1 != 0) {
      func_0x08267dd4(uRam082ba86c,uRam082ba868,0x6d,iVar1,0);
    }
    uVar2 = (undefined1)((param_1 * ((param_3 + iVar3 + -1) / iVar3)) / param_2);
  }
  else {
    uVar2 = (undefined1)
            (((((param_1 * 3 + (param_2 - 1)) / param_2 & 0xffff) - 3) +
              ((param_1 * param_3 + (param_2 - 1)) / param_2 & 0xffff) + iVar3) / (iVar3 - 2U));
  }
  return uVar2;
}

