// 008537d8 FUN_008537d8 size=231

int FUN_008537d8(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  
  iVar1 = FUN_00840888(param_1);
  iVar2 = (**(code **)PTR_DAT_008c3d8c)();
  iVar3 = FUN_0085724c(DAT_008c5be0);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      iVar4 = FUN_00857238(DAT_008c5be0,iVar6);
      if (iVar2 == *(int *)(iVar4 + 4)) {
        iVar1 = FUN_00857238(DAT_008c5be0,iVar6);
        return iVar1;
      }
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  iVar3 = FUN_0085724c(DAT_008c5be0);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      piVar5 = (int *)FUN_00819334(*(undefined4 **)(DAT_008c5be0 + 0x58),iVar6);
      FUN_00803b84(piVar5);
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  (**(code **)(**(int **)(DAT_008c5be0 + 0x58) + 8))();
  (**(code **)PTR_DAT_008c3e04)();
  iVar3 = FUN_0085724c(DAT_008c5be0);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      iVar4 = FUN_00857238(DAT_008c5be0,iVar6);
      if (iVar2 == *(int *)(iVar4 + 4)) {
        iVar1 = FUN_00857238(DAT_008c5be0,iVar6);
        return iVar1;
      }
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return iVar1;
}

