// 0085fee8 FUN_0085fee8 size=54

void FUN_0085fee8(float *param_1,float *param_2,float *param_3,float param_4)

{
  float10 fVar1;
  
  fVar1 = (float10)param_4;
  *param_3 = (float)(((float10)*param_2 - (float10)*param_1) * fVar1 + (float10)*param_1);
  param_3[1] = (float)(((float10)param_2[1] - (float10)param_1[1]) * fVar1 + (float10)param_1[1]);
  param_3[2] = (float)(((float10)param_2[2] - (float10)param_1[2]) * fVar1 + (float10)param_1[2]);
  ffree(fVar1);
  return;
}

