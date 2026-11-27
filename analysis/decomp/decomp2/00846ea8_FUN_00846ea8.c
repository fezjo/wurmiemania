// 00846ea8 FUN_00846ea8 size=43

void FUN_00846ea8(int *param_1,HIMAGELIST param_2)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  FUN_00846f38(param_1);
  if (param_2 != (HIMAGELIST)0x0) {
    FUN_00846e70((int)param_1,param_2);
    param_1[0xf] = (int)param_2;
    FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
  }
  return;
}

