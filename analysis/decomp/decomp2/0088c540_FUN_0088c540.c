// 0088c540 FUN_0088c540 size=104

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088c540(uint param_1,float *param_2,undefined4 param_3,float param_4)

{
  uint uVar1;
  
  uVar1 = FUN_00870a74(param_1);
  *param_2 = (float)(_DAT_0088c5a8 * (float10)(uVar1 & 0xff));
  param_2[1] = (float)(_DAT_0088c5a8 * (float10)(uVar1 >> 8 & 0xff));
  param_2[2] = (float)(_DAT_0088c5a8 * (float10)(uVar1 >> 0x10 & 0xff));
  param_2[3] = param_4;
  return;
}

