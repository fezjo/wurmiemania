// 00840e04 FUN_00840e04 size=64

void FUN_00840e04(undefined4 param_1,int *param_2,int param_3)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_LAB_008364a4);
  if ((char)uVar1 != '\0') {
    FUN_00840530((int)param_2,param_3);
    return;
  }
  uVar1 = FUN_00803d10(param_2,(int)PTR_LAB_00835f54);
  if ((char)uVar1 != '\0') {
    FUN_0083a31c(param_2,param_3);
  }
  return;
}

