// 0086ac04 FUN_0086ac04 size=49

int FUN_0086ac04(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = param_1[2];
  if (iVar1 == param_1[3]) {
    (**(code **)(*param_1 + 0x1c))(param_1,param_1[3] + param_1[4]);
  }
  *(undefined4 *)(param_1[9] + iVar1 * 4) = param_4;
  param_1[2] = param_1[2] + 1;
  return iVar1;
}

