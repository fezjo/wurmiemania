// 0081ccf8 FUN_0081ccf8 size=35

void FUN_0081ccf8(int param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  
  uVar1 = FUN_0081ebd0(param_1,param_2,param_3);
  if ((char)param_2 != (char)uVar1) {
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -1;
    FUN_0081ece0(param_1,extraout_EDX,extraout_ECX);
    FUN_0081cc6c();
  }
  return;
}

