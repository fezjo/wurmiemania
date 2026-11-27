// 0087cdf8 FUN_0087cdf8 size=62

void FUN_0087cdf8(int *param_1)

{
  int *piVar1;
  
  FUN_0087cda4(param_1);
  if (param_1[0x17] != 0) {
    FUN_00880d38(param_1[0x17],param_1);
  }
  if (param_1[0x18] != 0) {
    while (0 < *(int *)(param_1[0x18] + 0xc)) {
      piVar1 = (int *)FUN_008691d4(param_1[0x18]);
      piVar1[0x16] = 0;
      FUN_00803b84(piVar1);
    }
  }
  return;
}

