// 0080fff0 FUN_0080fff0 size=62

void FUN_0080fff0(VARIANTARG *param_1,short *param_2,int *param_3)

{
  VARIANTARG *extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  puStack_14 = &LAB_0081002e;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_00813c64(&local_8,param_2,param_3);
  FUN_00813fd4(param_1,local_8,extraout_ECX);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00810035;
  puStack_14 = (undefined1 *)0x81002d;
  FUN_008062d4(&local_8);
  return;
}

