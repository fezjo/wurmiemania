// 0086aad8 FUN_0086aad8 size=54

void FUN_0086aad8(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  param_1[2] = param_1[2] + 2;
  while (param_1[3] < param_1[2]) {
    (**(code **)(*param_1 + 0x1c))(param_1,param_1[3] + param_1[4]);
  }
  puVar1 = (undefined4 *)(param_1[9] + -8 + param_1[2] * 4);
  *puVar1 = param_2;
  puVar1[1] = param_3;
  return;
}

