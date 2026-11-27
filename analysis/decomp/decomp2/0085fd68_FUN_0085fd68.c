// 0085fd68 FUN_0085fd68 size=104

void FUN_0085fd68(float *param_1,float *param_2,float *param_3,float param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  if ((DAT_008c33d0 & 1) == 0) {
    *param_3 = *param_2 * param_4 + *param_1;
    param_3[1] = param_2[1] * param_4 + param_1[1];
    param_3[2] = param_2[2] * param_4 + param_1[2];
    param_3[3] = param_2[3] * param_4 + param_1[3];
    return;
  }
  uVar1 = PackedFloatingMUL(*(undefined8 *)param_2,CONCAT44(param_4,param_4));
  uVar2 = PackedFloatingMUL(*(undefined8 *)(param_2 + 2),CONCAT44(param_4,param_4));
  uVar1 = PackedFloatingADD(uVar1,*(undefined8 *)param_1);
  uVar2 = PackedFloatingADD(uVar2,*(undefined8 *)(param_1 + 2));
  *(undefined8 *)param_3 = uVar1;
  *(undefined8 *)(param_3 + 2) = uVar2;
  FastExitMediaState();
  return;
}

