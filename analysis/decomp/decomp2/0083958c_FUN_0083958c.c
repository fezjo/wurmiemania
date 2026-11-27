// 0083958c FUN_0083958c size=65

void FUN_0083958c(int *param_1,int param_2,char param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  FUN_00821da8((int)param_1,param_2,param_3);
  if (param_3 == '\x01') {
    if (param_2 == param_1[0x1f]) {
      FUN_0083a064(param_1,(int *)0x0);
    }
    else {
      iVar1 = (**(code **)(*param_1 + 0x3c))();
      if (param_2 == iVar1) {
        FUN_00839430(param_1,0,extraout_ECX);
      }
    }
  }
  return;
}

