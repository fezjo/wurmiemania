// 0085fc14 FUN_0085fc14 size=69

void FUN_0085fc14(float *param_1,float *param_2,float *param_3)

{
  undefined8 uVar1;
  
  if ((DAT_008c33d0 & 1) == 0) {
    *param_3 = *param_1 - *param_2;
    param_3[1] = param_1[1] - param_2[1];
    param_3[2] = param_1[2] - param_2[2];
    param_3[3] = param_1[3] - param_2[3];
    return;
  }
  uVar1 = PackedFloatingSUB(*(undefined8 *)param_1,*(undefined8 *)param_2);
  *(undefined8 *)param_3 = uVar1;
  uVar1 = PackedFloatingSUB(*(undefined8 *)(param_1 + 2),*(undefined8 *)(param_2 + 2));
  *(undefined8 *)(param_3 + 2) = uVar1;
  FastExitMediaState();
  return;
}

