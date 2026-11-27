// 00853a24 FUN_00853a24 size=39

void FUN_00853a24(int *param_1,int param_2,undefined4 param_3)

{
  if (param_2 != param_1[0x96]) {
    param_1[0x96] = param_2;
    if (param_2 != 0) {
      FUN_00821b5c(param_2,(int)param_1,param_3);
    }
    FUN_00853984(param_1);
  }
  return;
}

