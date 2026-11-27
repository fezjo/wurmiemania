// 00888d34 FUN_00888d34 size=89

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00888d34(int *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  if (param_4 != (float)param_1[0x29]) {
    if (_DAT_00888d90 <= param_4) {
      if (param_4 <= _DAT_00888d94) {
        param_1[0x29] = (int)param_4;
      }
      else {
        param_1[0x29] = 0x3f800000;
      }
    }
    else {
      param_1[0x29] = 0;
    }
    (**(code **)(*param_1 + 0x34))();
  }
  return;
}

