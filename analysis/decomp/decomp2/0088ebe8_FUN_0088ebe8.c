// 0088ebe8 FUN_0088ebe8 size=79

void FUN_0088ebe8(int *param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  int *extraout_EDX;
  int *extraout_EDX_00;
  int *piVar2;
  
  piVar1 = (int *)param_1[0x26];
  if (param_2 != piVar1) {
    piVar2 = param_2;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x40))(piVar1,param_1);
      param_3 = extraout_ECX;
      piVar2 = extraout_EDX;
    }
    param_1[0x26] = (int)param_2;
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 0x3c))(param_2,param_1);
      FUN_00821b5c(param_1[0x26],(int)param_1,extraout_ECX_00);
      param_3 = extraout_ECX_01;
      piVar2 = extraout_EDX_00;
    }
    FUN_00803d80(param_1,piVar2,param_3);
  }
  return;
}

