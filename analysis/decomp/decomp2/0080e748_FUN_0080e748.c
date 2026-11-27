// 0080e748 FUN_0080e748 size=109

void FUN_0080e748(void)

{
  undefined4 *in_FS_OFFSET;
  LPCWSTR in_stack_00000004;
  int in_stack_00000008;
  short *in_stack_00000010;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined *local_c;
  char local_5;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined *)0x0;
  puStack_18 = &LAB_0080e7b5;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if (in_stack_00000008 == 0x400) {
    FUN_00804bbc((int *)&local_c,in_stack_00000004);
    FUN_00808ea4(local_c,&local_5);
    *in_stack_00000010 = -(ushort)(local_5 != '\0');
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0080e7bc;
  puStack_18 = (undefined1 *)0x80e7b4;
  FUN_00804934((int *)&local_c);
  return;
}

