// 00860704 FUN_00860704 size=64

void FUN_00860704(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float10 in_ST0;
  
  FUN_0085fdd0();
  fVar1 = (float)in_ST0;
  *param_3 = *param_1 - fVar1 * *param_2;
  param_3[1] = param_1[1] - fVar1 * param_2[1];
  param_3[2] = param_1[2] - fVar1 * param_2[2];
  return;
}

