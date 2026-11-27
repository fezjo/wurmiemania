// 0086de98 FUN_0086de98 size=122

void FUN_0086de98(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_18;
  int local_14;
  
  local_14 = *(int *)(*(int *)(param_1 + 0x30) + 8);
  if (-1 < local_14 + -1) {
    local_18 = 0;
    do {
      iVar1 = FUN_00819334(*(undefined4 **)(param_1 + 0x30),local_18);
      if (param_1 != iVar1) {
        iVar2 = FUN_00819334(*(undefined4 **)(param_1 + 0x30),local_18);
        (**(code **)(**(int **)(iVar2 + 0x30) + 8))();
        iVar1 = *(int *)(*(int *)(param_1 + 0x30) + 8);
        if (-1 < iVar1 + -1) {
          iVar4 = 0;
          do {
            iVar3 = FUN_00819334(*(undefined4 **)(param_1 + 0x30),iVar4);
            FUN_00819188(*(int **)(iVar2 + 0x30),iVar3);
            iVar4 = iVar4 + 1;
            iVar1 = iVar1 + -1;
          } while (iVar1 != 0);
        }
      }
      local_18 = local_18 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  return;
}

