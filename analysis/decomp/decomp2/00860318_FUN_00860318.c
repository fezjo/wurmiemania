// 00860318 FUN_00860318 size=147

void FUN_00860318(float *param_1,int param_2)

{
  float fVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  if (param_2 != 0) {
    if ((DAT_008c33d0 & 1) != 0) {
      do {
        uVar6 = *(undefined8 *)param_1;
        uVar3 = (ulonglong)(uint)param_1[2];
        uVar2 = PackedFloatingMUL(uVar6,uVar6);
        uVar4 = PackedFloatingMUL(uVar3,uVar3);
        uVar2 = PackedFloatingAccumulate(uVar2,uVar2);
        uVar2 = PackedFloatingADD(uVar2,uVar4);
        uVar4 = PackedFloatingReciprocalSQRAprox(uVar4,uVar2);
        uVar5 = PackedFloatingMUL(uVar4,uVar4);
        uVar2 = PackedFloatingReciprocalSQRIter1(uVar5,uVar2);
        uVar2 = PackedFloatingReciprocalIter2(uVar2,uVar4);
        uVar2 = CONCAT44((int)uVar2,(int)uVar2);
        uVar4 = PackedFloatingMUL(uVar3,uVar2);
        uVar6 = PackedFloatingMUL(uVar6,uVar2);
        param_1[2] = (float)uVar4;
        *(undefined8 *)param_1 = uVar6;
        FastExitMediaState();
        param_1 = param_1 + 3;
        param_2 = param_2 + -1;
      } while (param_2 != 0);
      return;
    }
    do {
      fVar1 = 1.0 / SQRT(param_1[2] * param_1[2] + param_1[1] * param_1[1] + *param_1 * *param_1);
      *param_1 = fVar1 * *param_1;
      param_1[1] = fVar1 * param_1[1];
      param_1[2] = fVar1 * param_1[2];
      param_1 = param_1 + 3;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

