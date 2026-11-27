// 00802168 FUN_00802168 size=390

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * FUN_00802168(int param_1)

{
  uint *puVar1;
  char cVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  
  if (((DAT_008c55c0 == '\0') && (cVar2 = FUN_00801a7c(), cVar2 == '\0')) || (0x7ffffff8 < param_1))
  {
    return (uint *)0x0;
  }
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (DAT_008c5049 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c55c8);
  }
  puVar4 = DAT_008c561c;
  uVar5 = param_1 + 7U & 0xfffffffc;
  if ((int)uVar5 < 0xc) {
    uVar5 = 0xc;
  }
  if ((int)uVar5 < 0x1001) {
    uVar3 = uVar5;
    if ((int)uVar5 < 0) {
      uVar3 = uVar5 + 3;
    }
    puVar1 = *(uint **)(DAT_008c5620 + -0xc + ((int)uVar3 >> 2) * 4);
    if (puVar1 != (uint *)0x0) {
      *(uint *)((int)puVar1 + uVar5) = *(uint *)((int)puVar1 + uVar5) & 0xfffffffe;
      puVar4 = (uint *)puVar1[1];
      if (puVar1 == puVar4) {
        uVar3 = uVar5;
        if ((int)uVar5 < 0) {
          uVar3 = uVar5 + 3;
        }
        *(undefined4 *)(DAT_008c5620 + -0xc + ((int)uVar3 >> 2) * 4) = 0;
      }
      else {
        uVar3 = uVar5;
        if ((int)uVar5 < 0) {
          uVar3 = uVar5 + 3;
        }
        *(uint **)(DAT_008c5620 + -0xc + ((int)uVar3 >> 2) * 4) = puVar4;
        uVar3 = *puVar1;
        *(uint **)(uVar3 + 4) = puVar4;
        *puVar4 = uVar3;
      }
      *puVar1 = puVar1[2] | 2;
      _DAT_008c55b0 = _DAT_008c55b0 + 1;
      _DAT_008c55b4 = _DAT_008c55b4 + (uVar5 - 4);
      FUN_008043fc();
      return puVar1 + 1;
    }
  }
  if (DAT_008c5618 < (int)uVar5) {
    FUN_00802074(uVar5);
    puVar4 = (uint *)0x0;
    *in_FS_OFFSET = uStack_24;
    if (DAT_008c5049 != '\0') {
      uStack_24 = 0x8022e3;
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_008c55c8);
    }
    return puVar4;
  }
  DAT_008c5618 = DAT_008c5618 - uVar5;
  if (DAT_008c5618 < 0xc) {
    uVar5 = uVar5 + DAT_008c5618;
    DAT_008c5618 = 0;
  }
  DAT_008c561c = (uint *)((int)DAT_008c561c + uVar5);
  *puVar4 = uVar5 | 2;
  _DAT_008c55b0 = _DAT_008c55b0 + 1;
  _DAT_008c55b4 = _DAT_008c55b4 + (uVar5 - 4);
  FUN_008043fc();
  return puVar4 + 1;
}

