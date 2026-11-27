// 0080ffa4 FUN_0080ffa4 size=62

void FUN_0080ffa4(VARIANTARG *param_1,VARIANTARG *param_2)

{
  VARIANTARG *extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_14 = &LAB_0080ffe2;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_00812e98(&local_8,param_2);
  FUN_00813f44(param_1,local_8,extraout_ECX);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0080ffe9;
  puStack_14 = (undefined1 *)0x80ffe1;
  FUN_00804934(&local_8);
  return;
}

