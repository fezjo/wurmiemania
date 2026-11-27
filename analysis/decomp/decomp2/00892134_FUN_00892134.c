// 00892134 FUN_00892134 size=199

void FUN_00892134(int param_1,int param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  
  FUN_0081fef8(param_2,0,param_3);
  FUN_0081fef8(param_2,*(int *)(param_1 + 0x10),extraout_ECX);
  FUN_0081fda4(param_2,extraout_EDX,extraout_ECX_00,SUB104((float10)*(float *)(param_1 + 0x18),0));
  FUN_0081fda4(param_2,extraout_EDX_00,extraout_ECX_01,SUB104((float10)*(float *)(param_1 + 0x1c),0)
              );
  FUN_0081fda4(param_2,extraout_EDX_01,extraout_ECX_02,SUB104((float10)*(float *)(param_1 + 0x20),0)
              );
  FUN_0081fda4(param_2,extraout_EDX_02,extraout_ECX_03,SUB104((float10)*(float *)(param_1 + 0x24),0)
              );
  FUN_0081fda4(param_2,extraout_EDX_03,extraout_ECX_04,SUB104((float10)*(float *)(param_1 + 0x28),0)
              );
  FUN_0081fda4(param_2,extraout_EDX_04,extraout_ECX_05,SUB104((float10)*(float *)(param_1 + 0x2c),0)
              );
  if (*(int *)(param_1 + 0x34) == 0) {
    FUN_00821738(param_2,*(uint **)(param_1 + 0x30));
  }
  else {
    FUN_00821738(param_2,*(uint **)(*(int *)(param_1 + 0x34) + 8));
  }
  FUN_00821738(param_2,*(uint **)(param_1 + 0x38));
  FUN_0081f6d4(param_2,*(char *)(param_1 + 0x3c),extraout_ECX_06);
  FUN_0081f6d4(param_2,*(char *)(param_1 + 0x3d),extraout_ECX_07);
  FUN_0081fef8(param_2,*(int *)(param_1 + 0x40),extraout_ECX_08);
  return;
}

