// 00838c98 FUN_00838c98 size=24

void FUN_00838c98(int *param_1,int param_2)

{
  if (param_2 != param_1[0x16]) {
    FUN_00838c64(param_1);
    param_1[0x16] = param_2;
  }
  return;
}

