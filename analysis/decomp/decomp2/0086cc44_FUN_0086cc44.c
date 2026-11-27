// 0086cc44 FUN_0086cc44 size=66

void FUN_0086cc44(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  if ((char)param_1[10] == '\0') {
    FUN_00804914("Assertion failure");
    param_3 = extraout_ECX;
    param_2 = extraout_EDX;
  }
  FUN_0085f9c4(param_1 + 6,param_2,param_3,param_4,param_5,param_6,param_7);
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  return;
}

