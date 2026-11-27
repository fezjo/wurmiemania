// 0086fd0c FUN_0086fd0c size=61

void FUN_0086fd0c(float *param_1,float *param_2)

{
  param_1[3] = ABS(*param_2);
  param_1[4] = ABS(param_2[1]);
  param_1[5] = ABS(param_2[2]);
  *param_1 = -param_1[3];
  param_1[1] = -param_1[4];
  param_1[2] = -param_1[5];
  return;
}

