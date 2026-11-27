// 0080e8a8 FUN_0080e8a8 size=100

void FUN_0080e8a8(void)

{
  undefined4 *in_FS_OFFSET;
  short in_stack_00000004;
  int in_stack_00000008;
  BSTR in_stack_00000010;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (LPCSTR)0x0;
  if (in_stack_00000010 != (BSTR)0x0) {
    in_stack_00000010[0] = L'\0';
    in_stack_00000010[1] = L'\0';
  }
  puStack_14 = &LAB_0080e90c;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (in_stack_00000008 == 0x400) {
    FUN_00808f40(1 - (in_stack_00000004 == 0),'\0',&local_8);
    FUN_0080518c(in_stack_00000010,local_8);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0080e913;
  puStack_14 = (undefined1 *)0x80e90b;
  FUN_00804934(&local_8);
  return;
}

