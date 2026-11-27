// 0086a600 FUN_0086a600 size=63

int FUN_0086a600(int *param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1[2];
  if (iVar1 == param_1[3]) {
    (**(code **)(*param_1 + 0x1c))(param_1,param_1[3] + param_1[4]);
  }
  iVar2 = param_1[9];
  *(undefined4 *)(iVar2 + iVar1 * 0xc) = *param_2;
  *(undefined4 *)(iVar2 + 4 + iVar1 * 0xc) = param_2[1];
  *(undefined4 *)(iVar2 + 8 + iVar1 * 0xc) = param_2[2];
  param_1[2] = param_1[2] + 1;
  return iVar1;
}

