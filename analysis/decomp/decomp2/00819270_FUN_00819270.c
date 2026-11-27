// 00819270 FUN_00819270 size=72

void FUN_00819270(undefined4 param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (byte *)0x0;
  puStack_18 = &LAB_008192b8;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00806798(param_2,&local_8);
  FUN_00819238(PTR_PTR_008169f4,local_8,param_3);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_008192bf;
  puStack_18 = (undefined1 *)0x8192b7;
  FUN_00804934(&local_8);
  return;
}

