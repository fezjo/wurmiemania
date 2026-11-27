// 0083d398 FUN_0083d398 size=74

void FUN_0083d398(int param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  if (param_2 != (int *)0x0) {
    uVar1 = FUN_00803d10(param_2,(int)PTR_LAB_008364a4);
    if ((char)uVar1 == '\0') {
      FUN_008389b0((int *)(param_1 + 0x198),(int)param_2,extraout_ECX);
    }
    else {
      FUN_008389b0((int *)(param_1 + 0x19c),(int)param_2,extraout_ECX);
      FUN_008389b0((int *)(param_1 + 0x194),(int)param_2,extraout_ECX_00);
    }
    param_2[0xc] = param_1;
  }
  return;
}

