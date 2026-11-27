// 00880a2c FUN_00880a2c size=81

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00880a2c(int *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  if (((float)param_1[0x27] != param_4) &&
     (((_DAT_00880a80 <= param_4 && (param_4 <= _DAT_00880a84)) || (param_4 == _DAT_00880a88)))) {
    param_1[0x27] = (int)param_4;
    (**(code **)(*param_1 + 0x34))();
  }
  return;
}

