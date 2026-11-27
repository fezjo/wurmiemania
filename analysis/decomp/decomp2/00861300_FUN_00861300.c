// 00861300 FUN_00861300 size=94

void FUN_00861300(float *param_1)

{
  float *pfVar1;
  byte bVar2;
  float afStack_17f8 [1531];
  
  bVar2 = 0;
  param_1[3] = 0.0;
  FUN_008603ac(param_1);
  param_1[7] = 0.0;
  FUN_008603ac(param_1 + 4);
  FUN_0085fe7c(param_1,param_1 + 4,afStack_17f8 + 0x5f7);
  pfVar1 = param_1 + (uint)bVar2 * -2 + 9;
  param_1[8] = afStack_17f8[0x5f7];
  *pfVar1 = afStack_17f8[(uint)bVar2 * -2 + 0x5f8];
  pfVar1[(uint)bVar2 * -2 + 1] = afStack_17f8[(uint)bVar2 * -2 + (uint)bVar2 * -2 + 0x5f9];
  (pfVar1 + (uint)bVar2 * -2 + 1)[(uint)bVar2 * -2 + 1] =
       (afStack_17f8 + (uint)bVar2 * -2 + (uint)bVar2 * -2 + 0x5f9)[(uint)bVar2 * -2 + 1];
  FUN_0085fe7c(param_1 + 4,param_1 + 8,afStack_17f8 + 0x5f7);
  pfVar1 = param_1 + (uint)bVar2 * -2 + 1;
  *param_1 = afStack_17f8[0x5f7];
  *pfVar1 = afStack_17f8[(uint)bVar2 * -2 + 0x5f8];
  pfVar1[(uint)bVar2 * -2 + 1] = afStack_17f8[(uint)bVar2 * -2 + (uint)bVar2 * -2 + 0x5f9];
  (pfVar1 + (uint)bVar2 * -2 + 1)[(uint)bVar2 * -2 + 1] =
       (afStack_17f8 + (uint)bVar2 * -2 + (uint)bVar2 * -2 + 0x5f9)[(uint)bVar2 * -2 + 1];
  pfVar1 = param_1 + (uint)bVar2 * -2 + 0xd;
  param_1[0xc] = DAT_008c332c;
  *pfVar1 = (float)(&DAT_008c3330)[(uint)bVar2 * -2];
  pfVar1[(uint)bVar2 * -2 + 1] = (float)(&DAT_008c3334)[(uint)bVar2 * -2 + (uint)bVar2 * -2];
  (pfVar1 + (uint)bVar2 * -2 + 1)[(uint)bVar2 * -2 + 1] =
       (float)(&DAT_008c3334 + (uint)bVar2 * -2 + (uint)bVar2 * -2)[(uint)bVar2 * -2 + 1];
  return;
}

