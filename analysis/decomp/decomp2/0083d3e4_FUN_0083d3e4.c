// 0083d3e4 FUN_0083d3e4 size=72

void FUN_0083d3e4(int param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_LAB_008364a4);
  if ((char)uVar1 == '\0') {
    FUN_008389d8((int *)(param_1 + 0x198),(int)param_2);
  }
  else {
    FUN_008389d8((int *)(param_1 + 0x194),(int)param_2);
    FUN_008389d8((int *)(param_1 + 0x19c),(int)param_2);
  }
  param_2[0xc] = 0;
  return;
}

