// 0081bea8 FUN_0081bea8 size=40

void FUN_0081bea8(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  BOOL BVar1;
  
  (**(code **)(*param_1 + 0x18))(param_1,0,*param_1,param_4,param_5);
  BVar1 = SetEndOfFile((HANDLE)param_1[1]);
  FUN_0080d9d8(BVar1);
  return;
}

