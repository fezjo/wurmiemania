// 008718a0 FUN_008718a0 size=79

void FUN_008718a0(int param_1,uint param_2)

{
  int iVar1;
  
  if ((param_2 & 3) != 0) {
    param_2 = (param_2 & 0xfffc) + 4;
  }
  if (param_2 != *(uint *)(param_1 + 8)) {
    if ((int)param_2 < 0) {
      FUN_00804914("Assertion failure");
    }
    *(uint *)(param_1 + 8) = param_2;
    iVar1 = param_2 * *(int *)(param_1 + 0xc) * 4;
    *(int *)(param_1 + 0x10) = iVar1;
    FUN_0080277c((int *)(param_1 + 4),iVar1);
  }
  return;
}

