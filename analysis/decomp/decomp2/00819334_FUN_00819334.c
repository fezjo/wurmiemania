// 00819334 FUN_00819334 size=39

undefined4 FUN_00819334(undefined4 *param_1,int param_2)

{
  if ((param_2 < 0) || ((int)param_1[2] <= param_2)) {
    FUN_00819270(*param_1,(undefined4 *)PTR_PTR_008c3f74,param_2);
  }
  return *(undefined4 *)(param_1[1] + param_2 * 4);
}

