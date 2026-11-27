// 0081b6ac FUN_0081b6ac size=64

void FUN_0081b6ac(int *param_1,int param_2,undefined4 param_3)

{
  if ((param_2 < 0) || (param_1[5] <= param_2)) {
    FUN_0081a784(param_1,(undefined4 *)PTR_PTR_008c3f74,param_2);
  }
  (**(code **)(*param_1 + 0x84))();
  *(undefined4 *)(param_1[4] + 4 + param_2 * 8) = param_3;
  (**(code **)(*param_1 + 0x80))();
  return;
}

