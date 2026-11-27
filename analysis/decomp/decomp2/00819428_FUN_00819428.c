// 00819428 FUN_00819428 size=88

void FUN_00819428(int *param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  
  if (param_3 != param_2) {
    if ((param_3 < 0) || (param_1[2] <= param_3)) {
      FUN_00819270(*param_1,(undefined4 *)PTR_PTR_008c3f74,param_3);
    }
    uVar1 = FUN_00819334(param_1,param_2);
    *(undefined4 *)(param_1[1] + param_2 * 4) = 0;
    FUN_008191d4(param_1,param_2);
    FUN_008193b0(param_1,param_3,0);
    *(undefined4 *)(param_1[1] + param_3 * 4) = uVar1;
  }
  return;
}

