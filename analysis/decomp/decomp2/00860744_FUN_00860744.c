// 00860744 FUN_00860744 size=70

void FUN_00860744(float *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  float fVar1;
  float local_c;
  float local_8;
  
  FUN_00861760(&local_c,&local_8,param_3,param_4);
  fVar1 = *param_1;
  *param_1 = local_c * param_1[2] + local_8 * fVar1;
  param_1[2] = local_8 * param_1[2] - local_c * fVar1;
  return;
}

