// 0081a2a0 FUN_0081a2a0 size=103

void FUN_0081a2a0(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_2,param_1[1]);
  if ((char)uVar1 == '\0') {
    FUN_00819270(PTR_PTR_008169f4,(undefined4 *)PTR_PTR_008c3e74,0);
  }
  FUN_00819188((int *)param_1[2],(int)param_2);
  param_2[1] = (int)param_1;
  param_2[2] = param_1[4];
  param_1[4] = param_1[4] + 1;
  (**(code **)(*param_1 + 0x18))(param_1,param_2);
  (**(code **)(*param_1 + 0x14))(param_1,param_2,0);
  FUN_00819fec(param_1);
  FUN_00819c50(param_1,param_2,0);
  return;
}

