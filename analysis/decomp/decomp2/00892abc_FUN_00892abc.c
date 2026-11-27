// 00892abc FUN_00892abc size=51

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00892abc(int *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  if (_DAT_00892af0 < param_4) {
    param_1[0x17] = (int)param_4;
  }
  else {
    param_1[0x17] = 0x3f800000;
  }
  FUN_00803d80(param_1,param_1,param_3);
  return;
}

