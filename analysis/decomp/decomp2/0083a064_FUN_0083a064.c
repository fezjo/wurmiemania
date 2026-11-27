// 0083a064 FUN_0083a064 size=34

void FUN_0083a064(int *param_1,int *param_2)

{
  undefined4 extraout_ECX;
  
  param_1[0x1f] = (int)param_2;
  if (param_2 != (int *)0x0) {
    FUN_0084da64(param_2,param_1);
    FUN_00821b5c((int)param_2,(int)param_1,extraout_ECX);
  }
  return;
}

