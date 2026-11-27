// 008607f0 FUN_008607f0 size=263

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008607f0(float *param_1,float *param_2,undefined4 param_3,float param_4)

{
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  
  FUN_00861760(&local_c,&local_8,param_3,param_4);
  local_10 = _DAT_008608f8 - local_8;
  FUN_0086029c(param_1,&local_1c);
  *param_2 = local_10 * local_1c * local_1c + local_8;
  param_2[1] = local_10 * local_1c * local_18 - local_14 * local_c;
  param_2[2] = local_18 * local_c + local_10 * local_14 * local_1c;
  param_2[3] = 0.0;
  param_2[4] = local_14 * local_c + local_10 * local_1c * local_18;
  param_2[5] = local_10 * local_18 * local_18 + local_8;
  param_2[6] = local_10 * local_18 * local_14 - local_1c * local_c;
  param_2[7] = 0.0;
  param_2[8] = local_10 * local_14 * local_1c - local_18 * local_c;
  param_2[9] = local_1c * local_c + local_10 * local_18 * local_14;
  param_2[10] = local_10 * local_14 * local_14 + local_8;
  param_2[0xb] = 0.0;
  param_2[0xc] = 0.0;
  param_2[0xd] = 0.0;
  param_2[0xe] = 0.0;
  param_2[0xf] = 1.0;
  return;
}

