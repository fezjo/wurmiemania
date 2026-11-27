// 008022f8 FUN_008022f8 size=411

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_008022f8(int param_1)

{
  uint uVar1;
  char cVar2;
  uint *puVar3;
  undefined4 uVar4;
  uint uVar5;
  uint *puVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  
  DAT_008c55c4 = 0;
  if ((DAT_008c55c0 == '\0') && (cVar2 = FUN_00801a7c(), cVar2 == '\0')) {
    DAT_008c55c4 = 8;
    return 8;
  }
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (DAT_008c5049 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c55c8);
  }
  puVar6 = (uint *)(param_1 + -4);
  uVar5 = *puVar6;
  if ((uVar5 & 2) == 0) {
    DAT_008c55c4 = 9;
    goto LAB_00802461;
  }
  _DAT_008c55b0 = _DAT_008c55b0 + -1;
  _DAT_008c55b4 = _DAT_008c55b4 - ((uVar5 & 0x7ffffffc) - 4);
  if ((uVar5 & 1) != 0) {
    uVar1 = *(uint *)(param_1 + -8);
    if (((int)uVar1 < 0xc) || ((uVar1 & 0x80000003) != 0)) {
      DAT_008c55c4 = 10;
      goto LAB_00802461;
    }
    puVar6 = (uint *)((int)puVar6 - uVar1);
    if (uVar1 != puVar6[2]) {
      DAT_008c55c4 = 10;
      goto LAB_00802461;
    }
    uVar5 = uVar5 + uVar1;
    FUN_00801c20((int *)puVar6);
  }
  uVar5 = uVar5 & 0x7ffffffc;
  puVar3 = (uint *)((int)puVar6 + uVar5);
  if (puVar3 == DAT_008c561c) {
    DAT_008c561c = (uint *)((int)DAT_008c561c - uVar5);
    DAT_008c5618 = DAT_008c5618 + uVar5;
    if (0x3c00 < DAT_008c5618) {
      FUN_00801f10();
    }
    FUN_008043fc();
    return 0;
  }
  if ((*puVar3 & 2) == 0) {
    if (((puVar3[1] == 0) || (*puVar3 == 0)) || ((int)puVar3[2] < 0xc)) {
      DAT_008c55c4 = 0xb;
      goto LAB_00802461;
    }
    uVar5 = uVar5 + puVar3[2];
    FUN_00801c20((int *)puVar3);
  }
  else {
    if ((*puVar3 & 0x7ffffffc) < 4) {
      DAT_008c55c4 = 0xb;
      goto LAB_00802461;
    }
    *puVar3 = *puVar3 | 1;
  }
  FUN_00801e88(puVar6,uVar5);
LAB_00802461:
  uVar4 = 0;
  *in_FS_OFFSET = uStack_20;
  if (DAT_008c5049 != '\0') {
    uStack_20 = 0x802489;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_008c55c8);
  }
  return uVar4;
}

