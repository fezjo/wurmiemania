// 00861428 FUN_00861428 size=71

void FUN_00861428(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  
  fVar1 = *param_3;
  *param_2 = fVar1 * *param_1;
  param_2[4] = fVar1 * param_1[1];
  param_2[8] = fVar1 * param_1[2];
  fVar1 = *param_3;
  param_2[1] = fVar1 * param_1[4];
  param_2[5] = fVar1 * param_1[5];
  param_2[9] = fVar1 * param_1[6];
  fVar1 = *param_3;
  param_2[2] = fVar1 * param_1[8];
  param_2[6] = fVar1 * param_1[9];
  param_2[10] = fVar1 * param_1[10];
  return;
}

