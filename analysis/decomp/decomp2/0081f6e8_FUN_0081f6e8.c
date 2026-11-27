// 0081f6e8 FUN_0081f6e8 size=67

void FUN_0081f6e8(int param_1,undefined4 param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (uint *)0x0;
  puStack_18 = &LAB_0081f72b;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00804b1c(&local_8,param_2);
  FUN_00821738(param_1,local_8);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0081f732;
  puStack_18 = (undefined1 *)0x81f72a;
  FUN_00804934(&local_8);
  return;
}

