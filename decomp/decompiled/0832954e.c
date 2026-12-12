/* Ghidra decompilation of flash 0x0832954E (FUN_0832954e) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void FUN_0832954e(uint param_1,int param_2,uint param_3)

{
  undefined1 uVar1;
  undefined2 uVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint unaff_r5;
  int iVar8;
  code *UNRECOVERED_JUMPTABLE;
  int unaff_r8;
  uint unaff_r9;
  
  uVar4 = uRam083296d0;
  param_1 = (int)param_1 >> (param_1 & 0xff);
  *(char *)(param_1 + param_2) = (char)param_2;
  param_2 = param_2 + unaff_r8;
  *(char *)(param_1 + param_2) = (char)param_2;
  *(uint *)(param_3 + param_2) = param_3;
  *(char *)(param_1 * 3) = (char)param_1 * '\x02';
  *(char *)(param_1 * 4) = (char)uVar4;
  iVar6 = param_1 * 2;
  uVar1 = (undefined1)iVar6;
  *(undefined1 *)(param_1 * 3) = uVar1;
  uVar2 = (undefined2)unaff_r5;
  *(undefined2 *)(unaff_r5 + param_1) = uVar2;
  uVar3 = uRam0832968c;
  param_1 = (int)param_1 >> (param_1 & 0xff);
  *(undefined2 *)(param_1 + unaff_r5) = uVar2;
  *(undefined1 *)(param_1 + iVar6) = uVar1;
  uVar5 = (int)param_1 >> (param_1 & 0xff);
  *(undefined2 *)(uVar5 + iVar6) = uVar2;
  *(undefined1 *)(uVar5 + iVar6) = uVar1;
  iVar8 = unaff_r5 + iVar6 +
          (uint)(0x53 < unaff_r5 + param_1 * 2 + (uint)(0x53 < unaff_r5) + (uint)(unaff_r9 <= uVar3)
                ) + uVar5 + (uint)((param_3 & 0x80000000) != 0);
  iVar6 = iVar6 + unaff_r8;
  *(char *)(uVar5 + iVar6) = (char)iVar6;
  *(short *)(param_3 * 4 + iVar8) = (short)uVar5;
  iVar7 = *(int *)(param_3 * 4 + iVar6);
  *(char *)(uVar5 + iVar6) = (char)iVar6;
  *(short *)(iVar8 + iVar7) = (short)iVar8;
  iVar6 = (int)uVar5 >> (uVar5 & 0xff);
  UNRECOVERED_JUMPTABLE = *(code **)(iVar6 + iRam08329708);
  iVar7 = iRam08329708 + unaff_r8;
  *(char *)(iVar6 + iVar7) = (char)iVar7;
                    /* WARNING: Could not recover jumptable at 0x083295e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(iVar6,iVar7,param_3 << 3);
  return;
}

