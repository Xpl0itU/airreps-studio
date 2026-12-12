/* Ghidra decompilation of flash 0x08313788 (FUN_08313788) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void FUN_08313788(uint param_1,int param_2,undefined4 param_3,uint param_4)

{
  ushort uVar1;
  short sVar2;
  ushort *puVar3;
  int iVar4;
  ushort *unaff_r4;
  code *UNRECOVERED_JUMPTABLE;
  short unaff_r10;
  
  uVar1 = *unaff_r4;
  unaff_r4[0x20] = 0;
  unaff_r4[0x21] = 0;
  unaff_r4[0x20] = 0x2c;
  unaff_r4[0x21] = 0;
  unaff_r4[0x20] = 0x2c;
  unaff_r4[0x21] = 0;
  unaff_r4[0x20] = 0x2c;
  puVar3 = puRam083138f0;
  unaff_r4[0x21] = 0;
  param_1 = (int)param_1 >> (param_1 & 0xff);
  *(short *)(param_4 + (int)*(char *)(iRam083138d4 + param_1)) = (short)iRam083138d4;
  *(short *)((uint)uVar1 + param_2) = (short)puVar3;
  uVar1 = *puVar3;
  puVar3[0x20] = 0;
  puVar3[0x21] = 0;
  puVar3[0x20] = 0x2c;
  puVar3[0x21] = 0;
  param_1 = (int)param_1 >> (param_1 & 0xff);
  sVar2 = *(short *)((uint)uVar1 + (int)*(char *)(iRam083138fc + param_1));
  iVar4 = (int)param_1 >> (param_1 & 0xff);
  *(ushort *)(iRam08313910 + iVar4) =
       (short)*(char *)(iRam083138fc + param_1) + (short)iVar4 + (ushort)(0x53 < param_4) +
       unaff_r10;
                    /* WARNING: Could not recover jumptable at 0x083137ee. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(iVar4,param_2,(int)sVar2);
  return;
}

