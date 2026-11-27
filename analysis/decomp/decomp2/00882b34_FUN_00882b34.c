// 00882b34 FUN_00882b34 size=79

void FUN_00882b34(int *param_1,int *param_2)

{
  int *piVar1;
  
  piVar1 = (int *)param_1[0x4c];
  if (param_2 != piVar1) {
    if (piVar1 != (int *)0x0) {
      if (piVar1[0x17] != 0) {
        FUN_00880df0(piVar1[0x17],(int)param_1);
      }
      param_1[0x4c] = 0;
    }
    if ((param_2 != (int *)0x0) && (param_2[0x17] != 0)) {
      param_1[0x4c] = (int)param_2;
      FUN_0087e008(param_2);
    }
    (**(code **)(*param_1 + 0x10))(param_1,param_1);
  }
  return;
}

