// 008376dc FUN_008376dc size=41

void FUN_008376dc(int param_1,int *param_2)

{
  undefined4 uVar1;
  
  FUN_00837488(param_1,(int)param_2);
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00835044);
  if ((char)uVar1 != '\0') {
    *(int *)(param_1 + 0x38) = param_2[0xe];
  }
  return;
}

