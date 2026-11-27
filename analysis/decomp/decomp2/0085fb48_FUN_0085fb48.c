// 0085fb48 FUN_0085fb48 size=103

void FUN_0085fb48(float *param_1,float *param_2,int param_3,float *param_4)

{
  undefined8 uVar1;
  float fVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  
  if (param_3 != 0) {
    if ((DAT_008c33d0 & 1) == 0) {
      do {
        *param_4 = *param_1 + *param_2;
        param_4[1] = param_1[1] + param_2[1];
        param_4[2] = param_1[2] + param_2[2];
        param_1 = param_1 + 3;
        param_4 = param_4 + 3;
        param_3 = param_3 + -1;
      } while (param_3 != 0);
    }
    else {
      uVar1 = *(undefined8 *)param_2;
      fVar2 = param_2[2];
      do {
        uVar3 = PackedFloatingADD(*(undefined8 *)param_1,uVar1);
        uVar4 = PackedFloatingADD((ulonglong)(uint)param_1[2],(ulonglong)(uint)fVar2);
        *(undefined8 *)param_4 = uVar3;
        param_4[2] = (float)uVar4;
        param_1 = param_1 + 3;
        param_4 = param_4 + 3;
        param_3 = param_3 + -1;
      } while (param_3 != 0);
      FastExitMediaState();
    }
  }
  return;
}

