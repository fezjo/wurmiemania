// 0085fb00 FUN_0085fb00 size=69

void FUN_0085fb00(float *param_1,float *param_2)

{
  undefined8 uVar1;
  
  if ((DAT_008c33d0 & 1) == 0) {
    *param_1 = *param_1 + *param_2;
    param_1[1] = param_1[1] + param_2[1];
    param_1[2] = param_1[2] + param_2[2];
    param_1[3] = param_1[3] + param_2[3];
    return;
  }
  uVar1 = PackedFloatingADD(*(undefined8 *)param_1,*(undefined8 *)param_2);
  *(undefined8 *)param_1 = uVar1;
  uVar1 = PackedFloatingADD(*(undefined8 *)(param_1 + 2),*(undefined8 *)(param_2 + 2));
  *(undefined8 *)(param_1 + 2) = uVar1;
  FastExitMediaState();
  return;
}

