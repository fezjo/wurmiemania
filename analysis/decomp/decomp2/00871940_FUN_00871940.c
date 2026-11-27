// 00871940 FUN_00871940 size=63

void FUN_00871940(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 != *(int *)(param_1 + 0xc)) {
    if (param_2 < 0) {
      FUN_00804914("Assertion failure");
    }
    *(int *)(param_1 + 0xc) = param_2;
    iVar1 = *(int *)(param_1 + 8) * param_2 * 4;
    *(int *)(param_1 + 0x10) = iVar1;
    FUN_0080277c((int *)(param_1 + 4),iVar1);
  }
  return;
}

