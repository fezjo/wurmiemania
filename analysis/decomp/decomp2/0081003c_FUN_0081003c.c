// 0081003c FUN_0081003c size=62

void FUN_0081003c(VARIANTARG *param_1,VARIANTARG *param_2,int *param_3)

{
  VARIANTARG *extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  puStack_14 = &LAB_0081007a;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_00813b98(&local_8,param_2,param_3);
  FUN_00813fa8(param_1,local_8,extraout_ECX);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00810081;
  puStack_14 = (undefined1 *)0x810079;
  FUN_008062d4(&local_8);
  return;
}

