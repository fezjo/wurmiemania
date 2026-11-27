// 0086acd0 FUN_0086acd0 size=44

int FUN_0086acd0(int *param_1,undefined1 param_2)

{
  int iVar1;
  
  iVar1 = param_1[2];
  if (iVar1 == param_1[3]) {
    (**(code **)(*param_1 + 0x1c))(param_1,param_1[3] + param_1[4]);
  }
  *(undefined1 *)(param_1[9] + iVar1) = param_2;
  param_1[2] = param_1[2] + 1;
  return iVar1;
}

