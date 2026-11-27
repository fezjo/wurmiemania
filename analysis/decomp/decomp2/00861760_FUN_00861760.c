// 00861760 FUN_00861760 size=16

void FUN_00861760(float *param_1,float *param_2,undefined4 param_3,float param_4)

{
  float10 fVar1;
  float10 fVar2;
  
  fVar1 = (float10)fcos((float10)param_4);
  fVar2 = (float10)fsin((float10)param_4);
  *param_2 = (float)fVar1;
  *param_1 = (float)fVar2;
  return;
}

