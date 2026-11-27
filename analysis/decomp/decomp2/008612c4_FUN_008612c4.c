// 008612c4 FUN_008612c4 size=58

void FUN_008612c4(float *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  int iVar1;
  
  iVar1 = 4;
  do {
    *param_1 = *param_1 * param_4;
    param_1[1] = param_1[1] * param_4;
    param_1[2] = param_1[2] * param_4;
    param_1[3] = param_1[3] * param_4;
    param_1 = param_1 + 4;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

