// 0080e604 FUN_0080e604 size=90

void FUN_0080e604(void)

{
  undefined4 *in_FS_OFFSET;
  LPCWSTR in_stack_00000004;
  int in_stack_00000008;
  double *in_stack_00000010;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined *)0x0;
  puStack_14 = &LAB_0080e65e;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (in_stack_00000008 == 0x400) {
    FUN_00804bbc(&local_8,in_stack_00000004);
    FUN_0080a188(local_8,in_stack_00000010);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0080e665;
  puStack_14 = (undefined1 *)0x80e65d;
  FUN_00804934(&local_8);
  return;
}

