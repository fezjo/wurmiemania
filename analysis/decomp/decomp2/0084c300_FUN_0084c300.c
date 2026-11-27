// 0084c300 FUN_0084c300 size=120

void FUN_0084c300(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_EDX;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00845b1c);
  if ((char)uVar1 == '\0') {
    FUN_00819a40(param_1,param_2);
  }
  else {
    FUN_00846608(param_2,*(char *)((int)param_1 + 0x39));
    (**(code **)(*param_2 + 0x48))(param_2,param_1[0x15]);
    FUN_00846740(param_2,(uint *)param_1[0x16]);
    FUN_008467a0(param_2,param_1[0x10]);
    FUN_008464a0(param_2,(uint *)param_1[0xc]);
    FUN_00846860(param_2,CONCAT31((int3)((uint)extraout_EDX >> 8),
                                  *(undefined1 *)((int)param_1 + 0x3e)));
    (**(code **)(*param_2 + 0x34))();
  }
  return;
}

