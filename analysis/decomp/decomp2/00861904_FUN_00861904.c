// 00861904 FUN_00861904 size=262

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
FUN_00861904(float *param_1,float *param_2,undefined4 param_3,float *param_4,float *param_5,
            float param_6)

{
  float10 in_ST0;
  float10 in_ST1;
  float local_1c [4];
  float local_c;
  float local_8;
  
  FUN_0085fe28();
  local_8 = (float)in_ST0;
  FUN_0085fd68(param_1,param_2,local_1c,local_8);
  FUN_008606e8();
  local_c = (float)((float10)param_6 * (float10)param_6 - in_ST1);
  if (-1 < (int)local_c) {
    if (local_c == 0.0) {
      if (0 < (int)local_8) {
        FUN_0085fd68(param_1,param_2,param_5,local_8);
        return 1;
      }
    }
    else if (0 < (int)local_c) {
      local_c = SQRT(local_c);
      if (local_c <= local_8) {
        FUN_0085fd68(param_1,param_2,param_5,local_8 - local_c);
        FUN_0085fd68(param_1,param_2,param_4,local_8 + local_c);
        return 2;
      }
      if (_DAT_00861a0c <= local_8 + local_c) {
        FUN_0085fd68(param_1,param_2,param_5,local_8 + local_c);
        return 1;
      }
    }
  }
  return 0;
}

