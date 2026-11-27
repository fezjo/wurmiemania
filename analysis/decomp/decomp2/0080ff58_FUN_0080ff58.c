// 0080ff58 FUN_0080ff58 size=62

void FUN_0080ff58(VARIANTARG *param_1,VARIANTARG *param_2)

{
  VARIANTARG *extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (BSTR)0x0;
  puStack_14 = &LAB_0080ff96;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_008135c0((BSTR *)&local_8,param_2);
  FUN_00813f70(param_1,(int)local_8,extraout_ECX);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0080ff9d;
  puStack_14 = (undefined1 *)0x80ff95;
  FUN_00805040(&local_8);
  return;
}

