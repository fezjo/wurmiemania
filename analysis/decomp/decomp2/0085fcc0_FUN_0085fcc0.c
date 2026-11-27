// 0085fcc0 FUN_0085fcc0 size=31

void FUN_0085fcc0(float *param_1,float *param_2,float *param_3)

{
  *param_1 = *param_2 * *param_3 + *param_1;
  param_1[1] = param_2[1] * *param_3 + param_1[1];
  param_1[2] = param_2[2] * *param_3 + param_1[2];
  return;
}

