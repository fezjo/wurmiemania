// 00819480 FUN_00819480 size=80

void FUN_00819480(int *param_1,int param_2,int param_3)

{
  int iVar1;
  
  if ((param_2 < 0) || (param_1[2] <= param_2)) {
    FUN_00819270(*param_1,(undefined4 *)PTR_PTR_008c3f74,param_2);
  }
  iVar1 = *(int *)(param_1[1] + param_2 * 4);
  if (param_3 != iVar1) {
    *(int *)(param_1[1] + param_2 * 4) = param_3;
    if (iVar1 != 0) {
      (**(code **)(*param_1 + 4))(param_1,iVar1,2);
    }
    if (param_3 != 0) {
      (**(code **)(*param_1 + 4))(param_1,param_3,0);
    }
  }
  return;
}

