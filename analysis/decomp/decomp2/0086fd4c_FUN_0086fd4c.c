// 0086fd4c FUN_0086fd4c size=410

void FUN_0086fd4c(float *param_1,float *param_2)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14 [3];
  
  local_38 = *param_1;
  local_34 = param_1[1];
  local_30 = param_1[2];
  local_2c = param_1[3];
  local_28 = param_1[4];
  local_24 = param_1[5];
  FUN_00860e18(&local_38,param_2,&local_20);
  *param_1 = local_20;
  param_1[1] = local_1c;
  param_1[2] = local_18;
  param_1[3] = *param_1;
  param_1[4] = param_1[1];
  param_1[5] = param_1[2];
  FUN_0085f908(local_14,extraout_EDX,extraout_ECX,local_24,local_34,local_38);
  FUN_00860e18(local_14,param_2,&local_20);
  FUN_0086ff04(param_1,&local_20);
  FUN_0085f908(local_14,extraout_EDX_00,extraout_ECX_00,local_30,local_28,local_38);
  FUN_00860e18(local_14,param_2,&local_20);
  FUN_0086ff04(param_1,&local_20);
  FUN_0085f908(local_14,extraout_EDX_01,extraout_ECX_01,local_24,local_28,local_38);
  FUN_00860e18(local_14,param_2,&local_20);
  FUN_0086ff04(param_1,&local_20);
  FUN_0085f908(local_14,extraout_EDX_02,extraout_ECX_02,local_30,local_34,local_2c);
  FUN_00860e18(local_14,param_2,&local_20);
  FUN_0086ff04(param_1,&local_20);
  FUN_0085f908(local_14,extraout_EDX_03,extraout_ECX_03,local_24,local_34,local_2c);
  FUN_00860e18(local_14,param_2,&local_20);
  FUN_0086ff04(param_1,&local_20);
  FUN_0085f908(local_14,extraout_EDX_04,extraout_ECX_04,local_30,local_28,local_2c);
  FUN_00860e18(local_14,param_2,&local_20);
  FUN_0086ff04(param_1,&local_20);
  FUN_00860e18(&local_2c,param_2,&local_20);
  FUN_0086ff04(param_1,&local_20);
  return;
}

