// 008390f8 FUN_008390f8 size=100

undefined4 FUN_008390f8(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  
  iVar2 = FUN_00803d34(*(int **)(param_1 + 0x10),(int)PTR_PTR_00845b1c);
  iVar1 = *(int *)(param_1 + 0x18);
  uVar4 = *(int *)(iVar2 + 0x74) == *(int *)(iVar1 + 0x158);
  if ((bool)uVar4) {
    FUN_00803d34(*(int **)(param_1 + 0x10),(int)PTR_PTR_00845b1c);
    FUN_00804d40(*(uint **)(iVar1 + 0x154),*(uint **)(iVar2 + 0x78));
    if ((bool)uVar4) {
      uVar3 = FUN_00803d34(*(int **)(param_1 + 0x10),(int)PTR_PTR_00845b1c);
      if (*(char *)(iVar2 + 0x70) == *(char *)(iVar1 + 0x150)) {
        return CONCAT31((int3)((uint)uVar3 >> 8),1);
      }
    }
  }
  return 0;
}

