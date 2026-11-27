// 0083ff9c FUN_0083ff9c size=18

void FUN_0083ff9c(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x30);
  if (iVar1 != 0) {
    (**(code **)(iVar1 + 0x38))(*(undefined4 *)(iVar1 + 0x3c));
  }
  return;
}

