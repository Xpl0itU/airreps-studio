/* Ghidra decompilation of flash 0x08245650 (FUN_08245650) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 FUN_08245650(int param_1,int param_2,uint param_3,uint param_4)

{
  char cVar1;
  int *piVar2;
  undefined1 *puVar3;
  int iVar4;
  ushort uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  uVar9 = (uint)*(byte *)(param_1 + 6);
  if (uVar9 == param_4) {
    uVar9 = (uint)*(byte *)(param_1 + 7);
    if (uVar9 == param_3) {
      return 0xffffffff;
    }
    if (*(char *)(param_1 + 8) == '\x01') {
      if (uVar9 < param_3) {
        cVar1 = '\x01';
code_r0x0824566e:
        param_3 = (uint)(byte)(*(byte *)(param_1 + 7) + cVar1);
      }
    }
    else if (param_3 < uVar9) {
      cVar1 = -1;
      goto code_r0x0824566e;
    }
    *(char *)(param_1 + 7) = (char)param_3;
    goto code_r0x08245672;
  }
  uVar5 = *(ushort *)(param_1 + 10);
  uVar6 = (uint)uVar5;
  cVar1 = *(char *)(param_1 + 8);
  if (*(char *)(param_1 + 9) == '\0') {
    uVar5 = uVar5 << 4;
  }
  else if (*(char *)(param_1 + 9) == cVar1) {
    if (uVar6 - 1 < 2) {
      iVar4 = (uVar6 + 1) * 0x10;
    }
    else {
      iVar4 = uVar6 * 0xb;
    }
    uVar5 = (ushort)iVar4;
    if (1 < uVar6 - 1) {
      uVar5 = (ushort)(iVar4 << 1);
    }
  }
  else {
    uVar5 = uVar5 * 0xb;
  }
  uVar6 = (uint)(uVar5 >> 4);
  if (uVar6 == 0) {
    uVar6 = 1;
  }
  if (7 < uVar6) {
    uVar6 = 8;
  }
  *(short *)(param_1 + 10) = (short)uVar6;
  uVar8 = param_4;
  if (cVar1 == '\x01') {
    if ((int)(uVar6 + uVar9) <= (int)param_4) {
      uVar8 = uVar6 + uVar9;
    }
code_r0x08245714:
    *(char *)(param_1 + 6) = (char)uVar8;
  }
  else if (cVar1 == '\x02') {
    uVar7 = param_4;
    if (uVar6 <= uVar9) {
      uVar7 = uVar9 - uVar6 & 0xff;
    }
    if (param_4 < uVar7) {
      uVar8 = uVar7;
    }
    goto code_r0x08245714;
  }
  *(char *)(param_1 + 9) = cVar1;
code_r0x08245672:
  puVar3 = puRam08245748;
  piVar2 = piRam08245744;
  iVar4 = func_0x08244f34(param_2,*(undefined1 *)(param_1 + 7),
                          *piRam08245744 == 0 || *piRam08245744 == 10,*puRam08245748,param_4);
  if (iVar4 == 0) {
    puVar3[param_2 * 0x18c + 0xa3] = *(undefined1 *)(param_1 + 7);
  }
  iVar4 = func_0x08244e84(param_2,*(undefined1 *)(param_1 + 6));
  if (iVar4 == 0) {
    puVar3[param_2 * 0x18c + 0xa2] = *(undefined1 *)(param_1 + 6);
  }
  func_0x08244ae2(puRam08245748,param_2,*(undefined1 *)((int)piVar2 + 0xb),
                  *(undefined1 *)((int)piVar2 + 0xd));
  return 0;
}

