// 00861770 FUN_00861770 size=22

void FUN_00861770(float *param_1,float *param_2,undefined4 param_3,float param_4,float param_5)

{
  float10 fVar1;
  float10 fVar2;
  
  fVar1 = (float10)fcos((float10)param_5);
  fVar2 = (float10)fsin((float10)param_5);
  *param_2 = (float)(fVar1 * (float10)param_4);
  *param_1 = (float)(fVar2 * (float10)param_4);
  return;
}

