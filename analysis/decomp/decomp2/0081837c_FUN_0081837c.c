// 0081837c FUN_0081837c size=199

void FUN_0081837c(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int local_1c;
  int local_18;
  
  iVar1 = FUN_00818264(param_1,param_3);
  if (iVar1 == 0) {
    FUN_008182ec();
  }
  FUN_00817d88(iVar1,param_2);
  local_1c = *(int *)(*(int *)(param_1 + 4) + 8);
  if (-1 < local_1c + -1) {
    local_18 = 0;
    do {
      iVar2 = FUN_00819334(*(undefined4 **)(param_1 + 4),local_18);
      if ((iVar2 != iVar1) && (iVar6 = *(int *)(*(int *)(iVar2 + 4) + 8) + -1, -1 < iVar6)) {
        do {
          iVar3 = FUN_00819334(*(undefined4 **)(iVar2 + 4),iVar6);
          uVar4 = thunk_FUN_00803db4(iVar3,param_2);
          if ((char)uVar4 != '\0') {
            iVar5 = FUN_00818264(param_1,iVar3);
            if (iVar5 == iVar1) {
              FUN_008191d4(*(int **)(iVar2 + 4),iVar6);
              FUN_00819188(*(int **)(iVar1 + 4),iVar3);
            }
          }
          iVar6 = iVar6 + -1;
        } while (iVar6 != -1);
      }
      local_18 = local_18 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  return;
}

