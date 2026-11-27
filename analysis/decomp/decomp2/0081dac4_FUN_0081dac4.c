// 0081dac4 FUN_0081dac4 size=67

void FUN_0081dac4(int param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 local_18 [5];
  
  uVar1 = FUN_0081ebd0(param_1,param_2,param_3);
  if ((char)uVar1 == '\x05') {
    FUN_0081d194(param_1,local_18,10);
  }
  else {
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -1;
    FUN_0081dd4c(param_1,extraout_EDX,extraout_ECX);
  }
  return;
}

