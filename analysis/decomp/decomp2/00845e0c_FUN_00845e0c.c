// 00845e0c FUN_00845e0c size=40

void FUN_00845e0c(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x5c);
  if (param_2 != iVar1) {
    if (iVar1 != 0) {
      FUN_00846108(iVar1,param_1);
    }
    if (param_2 != 0) {
      FUN_008460e8(param_2,param_1);
    }
  }
  return;
}

