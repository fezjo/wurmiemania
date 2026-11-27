// 0084c378 FUN_0084c378 size=81

void FUN_0084c378(int *param_1,int param_2,char param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  FUN_00821da8((int)param_1,param_2,param_3);
  if (param_3 == '\x01') {
    iVar1 = FUN_0084ba8c((int)param_1);
    if (param_2 == iVar1) {
      FUN_0084bf28(param_1,0,extraout_ECX);
    }
    else if (param_2 == param_1[0x1f]) {
      FUN_0084c3cc((int)param_1,0);
    }
    else if (param_2 == param_1[0x1a]) {
      FUN_00849e90(param_1,0,extraout_ECX);
    }
  }
  return;
}

