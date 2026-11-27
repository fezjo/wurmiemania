// 00861a70 FUN_00861a70 size=293

void FUN_00861a70(float *param_1,float *param_2)

{
  *param_2 = param_1[3] + *param_1;
  param_2[1] = param_1[7] + param_1[4];
  param_2[2] = param_1[0xb] + param_1[8];
  param_2[3] = param_1[0xf] + param_1[0xc];
  FUN_00861578(param_2);
  param_2[4] = param_1[3] - param_1[1];
  param_2[5] = param_1[7] - param_1[5];
  param_2[6] = param_1[0xb] - param_1[9];
  param_2[7] = param_1[0xf] - param_1[0xd];
  FUN_00861578(param_2 + 4);
  param_2[8] = param_1[3] - *param_1;
  param_2[9] = param_1[7] - param_1[4];
  param_2[10] = param_1[0xb] - param_1[8];
  param_2[0xb] = param_1[0xf] - param_1[0xc];
  FUN_00861578(param_2 + 8);
  param_2[0xc] = param_1[3] + param_1[1];
  param_2[0xd] = param_1[7] + param_1[5];
  param_2[0xe] = param_1[0xb] + param_1[9];
  param_2[0xf] = param_1[0xf] + param_1[0xd];
  FUN_00861578(param_2 + 0xc);
  param_2[0x14] = param_1[3] - param_1[2];
  param_2[0x15] = param_1[7] - param_1[6];
  param_2[0x16] = param_1[0xb] - param_1[10];
  param_2[0x17] = param_1[0xf] - param_1[0xe];
  FUN_00861578(param_2 + 0x14);
  param_2[0x10] = param_1[3] + param_1[2];
  param_2[0x11] = param_1[7] + param_1[6];
  param_2[0x12] = param_1[0xb] + param_1[10];
  param_2[0x13] = param_1[0xf] + param_1[0xe];
  FUN_00861578(param_2 + 0x10);
  return;
}

