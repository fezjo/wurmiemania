// 008463f4 FUN_008463f4 size=172

void FUN_008463f4(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00845b1c);
  if ((char)uVar1 == '\0') {
    FUN_00819a40(param_1,param_2);
  }
  else {
    FUN_008464a0(param_2,(uint *)param_1[0x19]);
    FUN_00846500(param_2,CONCAT31((int3)((uint)extraout_EDX >> 8),
                                  *(undefined1 *)((int)param_1 + 0x69)));
    FUN_00846608(param_2,*(char *)((int)param_1 + 0x6a));
    (**(code **)(*param_2 + 0x48))(param_2,param_1[0x1d]);
    FUN_00846740(param_2,(uint *)param_1[0x1f]);
    FUN_008467a0(param_2,param_1[0x20]);
    FUN_008467fc(param_2,(short)param_1[0x21]);
    FUN_00846860(param_2,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),
                                  *(undefined1 *)((int)param_1 + 0x86)));
    (**(code **)(*param_2 + 0x34))();
    param_2[0x12] = param_1[0x12];
    param_2[0x13] = param_1[0x13];
    param_2[0xe] = param_1[0xe];
    param_2[0xf] = param_1[0xf];
  }
  return;
}

