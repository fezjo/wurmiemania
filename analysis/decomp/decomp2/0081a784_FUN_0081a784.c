// 0081a784 FUN_0081a784 size=72

void FUN_0081a784(undefined4 param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (byte *)0x0;
  puStack_1c = &LAB_0081a7cc;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_00806798(param_2,&local_8);
  FUN_0081a74c(param_1,local_8,param_3);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0081a7d3;
  puStack_1c = (undefined1 *)0x81a7cb;
  FUN_00804934(&local_8);
  return;
}

