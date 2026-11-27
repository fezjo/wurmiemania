// 0080e52c FUN_0080e52c size=90

void FUN_0080e52c(void)

{
  int extraout_ECX;
  undefined4 *in_FS_OFFSET;
  LPCWSTR in_stack_00000004;
  int in_stack_00000008;
  uint *in_stack_00000010;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (byte *)0x0;
  puStack_14 = &LAB_0080e586;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (in_stack_00000008 == 0x400) {
    FUN_00804bbc(&local_8,in_stack_00000004);
    FUN_00808d98(local_8,in_stack_00000010,extraout_ECX);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0080e58d;
  puStack_14 = (undefined1 *)0x80e585;
  FUN_00804934(&local_8);
  return;
}

