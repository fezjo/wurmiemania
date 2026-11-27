// 0086052c FUN_0086052c size=84

void FUN_0086052c(float *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  if ((DAT_008c33d0 & 1) == 0) {
    *param_1 = *param_1 * param_4;
    param_1[1] = param_1[1] * param_4;
    param_1[2] = param_1[2] * param_4;
    param_1[3] = param_1[3] * param_4;
    return;
  }
  uVar1 = PackedFloatingMUL(*(undefined8 *)param_1,CONCAT44(param_4,param_4));
  uVar2 = PackedFloatingMUL(*(undefined8 *)(param_1 + 2),CONCAT44(param_4,param_4));
  *(undefined8 *)param_1 = uVar1;
  *(undefined8 *)(param_1 + 2) = uVar2;
  FastExitMediaState();
  return;
}

