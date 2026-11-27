// 008460a0 FUN_008460a0 size=71

void FUN_008460a0(int *param_1,int *param_2,char param_3)

{
  undefined4 uVar1;
  
  FUN_00821da8((int)param_1,(int)param_2,param_3);
  if (param_3 == '\x01') {
    if (param_2 == (int *)param_1[0xe]) {
      (**(code **)(*param_1 + 0x34))(param_1,0);
    }
    else {
      uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00845800);
      if ((char)uVar1 != '\0') {
        FUN_00846108((int)param_1,(int)param_2);
      }
    }
  }
  return;
}

