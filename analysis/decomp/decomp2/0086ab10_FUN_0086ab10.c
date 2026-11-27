// 0086ab10 FUN_0086ab10 size=70

void FUN_0086ab10(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  
  param_1[2] = param_1[2] + 3;
  while (param_1[3] < param_1[2]) {
    (**(code **)(*param_1 + 0x1c))(param_1,param_1[3] + param_1[4]);
  }
  puVar1 = (undefined4 *)(param_1[9] + -0xc + param_1[2] * 4);
  *puVar1 = param_2;
  puVar1[1] = param_3;
  puVar1[2] = param_4;
  return;
}

