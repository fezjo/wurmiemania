// 0086e330 FUN_0086e330 size=61

undefined4 FUN_0086e330(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *(int *)(*(int *)(param_1 + 0x30) + 8);
  if (-1 < iVar4 + -1) {
    iVar3 = 0;
    do {
      iVar1 = FUN_00819334(*(undefined4 **)(param_1 + 0x30),iVar3);
      if (param_1 != iVar1) {
        uVar2 = FUN_00819334(*(undefined4 **)(param_1 + 0x30),iVar3);
        return uVar2;
      }
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  return 0;
}

