/* Ghidra decompilation of flash 0x083138F8 (FUN_083138f8) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void FUN_083138f8(uint param_1,int param_2,int param_3,uint param_4)

{
  char cVar1;
  byte bVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int unaff_r4;
  int unaff_r5;
  int iVar9;
  int iVar10;
  int iVar11;
  int unaff_r10;
  code *UNRECOVERED_JUMPTABLE;
  
  param_1 = (int)param_1 >> (param_1 & 0xff);
  iVar9 = unaff_r5 + param_1 + (uint)(0x53 < param_4) + unaff_r10;
  *(int *)(iRam08313a28 + unaff_r4) = iVar9;
  iVar10 = iRam08313a88;
  iVar7 = *(int *)(param_3 + iVar9);
  *(char *)(param_1 + param_2) = (char)param_2;
  *(char *)(param_1 + iVar10) = (char)param_2;
  uVar4 = (undefined1)iRam08313a28;
  *(undefined1 *)(param_1 + iRam08313a28) = uVar4;
  *(undefined1 *)(param_1 + iVar10 + -0x4f) = uVar4;
  uVar4 = (undefined1)iRam08313a3c;
  *(undefined1 *)(param_1 + iRam08313a3c) = uVar4;
  *(undefined1 *)(param_1 + iVar10 + -0x9e) = uVar4;
  iVar11 = iRam08313a84;
  iVar6 = iRam08313a50;
  iVar9 = iRam08313a48;
  uVar5 = (int)param_1 >> (param_1 & 0xff);
  iVar10 = iVar10 + -0xed + uVar5 + (uint)(0x53 < *(ushort *)(param_1 + iVar10 + -0xed)) + unaff_r10
  ;
  *(short *)(iRam08313a74 + iRam08313a48) = (short)iVar10;
  uVar3 = *(undefined2 *)(iVar7 + iVar10);
  cVar1 = *(char *)(iVar7 + iVar10);
  *(int *)(uVar5 + iVar6) = iVar6;
  *(undefined2 *)(cVar1 + iVar6) = uVar3;
  iVar6 = iVar6 * iVar6;
  uVar5 = (int)uVar5 >> (uVar5 & 0xff);
  iVar10 = iRam08313ad8 + uVar5 + (uint)(0x53 < (uint)(int)cVar1) + unaff_r10;
  *(short *)(iRam08313a8c + iVar9) = (short)iVar10;
  bVar2 = *(byte *)(iVar7 + iVar10);
  *(int *)(uVar5 + iVar6) = iVar6;
  uVar5 = (int)uVar5 >> (uVar5 & 0xff);
  iVar9 = iRam08313af0 + uVar5 + (uint)(0x53 < bVar2) + unaff_r10;
  *(short *)(iRam08313aa4 + iRam08313af0) = (short)iVar9;
  cVar1 = *(char *)(iVar7 + iVar9);
  *(int *)(uVar5 + iVar6 * iVar6) = iVar6 * iVar6;
  uVar8 = (int)cVar1 + 0x5f;
  *(int *)(iVar11 + 0x44) = iVar7;
  iVar9 = iRam08313b30;
  uVar5 = (int)uVar5 >> (uVar5 & 0xff);
  iVar11 = uVar5 * ((int)(iRam08313b0c + uVar5 + (uint)(0x53 < uVar8) + unaff_r10) >>
                   (uRam08313ac0 & 0xff));
  iVar6 = (int)uVar5 >> (uVar5 & 0xff);
  iVar10 = iVar6 * ((int)(iVar11 + iVar6 + (uint)(0x53 < uVar8) + unaff_r10) >>
                   (uRam08313ad4 & 0xff));
  iVar11 = (int)*(short *)(*(short *)(iVar7 + iVar11) + iVar10);
  uVar4 = (undefined1)iRam08313ac8;
  *(undefined1 *)(iVar6 + iRam08313ac8) = uVar4;
  *(undefined1 *)(iVar6 + iVar10) = uVar4;
  uVar5 = uRam08313ad4;
  *(short *)(uRam08313ad4 * 2) = (short)iVar9;
  iVar9 = iVar9 * 2;
  uVar4 = (undefined1)uVar5;
  *(undefined1 *)(iVar6 + uVar5) = uVar4;
  *(undefined1 *)(iVar6 + iVar9) = uVar4;
                    /* WARNING: Could not recover jumptable at 0x083139e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(iVar6,uRam08313aec,iVar11,(int)*(char *)(iVar11 + iVar9 + -0x4f));
  return;
}

