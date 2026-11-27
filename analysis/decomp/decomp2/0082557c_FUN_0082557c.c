// 0082557c FUN_0082557c size=26

void FUN_0082557c(int param_1,undefined4 *param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x10);
  *param_2 = *(undefined4 *)(iVar1 + 0x10);
  param_2[1] = *(undefined4 *)(iVar1 + 0x14);
  param_2[2] = *(undefined4 *)(iVar1 + 0x18);
  param_2[3] = *(undefined4 *)(iVar1 + 0x1c);
  *param_2 = 0;
  param_2[2] = 0;
  return;
}

