// 008788e0 FUN_008788e0 size=50

void FUN_008788e0(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x6c);
  if (param_2 != iVar1) {
    if (iVar1 != 0) {
      FUN_00875b34(iVar1,param_1);
    }
    *(int *)(param_1 + 0x6c) = param_2;
    if (param_2 != 0) {
      FUN_00875b10(param_2,param_1);
    }
    FUN_008784f4(param_1);
  }
  return;
}

