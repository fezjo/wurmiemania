// 008207e4 FUN_008207e4 size=72

void FUN_008207e4(void)

{
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_10 = &LAB_0082082c;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  FUN_00804b98(&local_8,(byte *)(*(int *)(in_stack_00000004 + -8) + 0x1a));
  FUN_008215f4(*(int *)(in_stack_00000004 + -4),local_8);
  *in_FS_OFFSET = uStack_14;
  puStack_c = &LAB_00820833;
  puStack_10 = (undefined1 *)0x82082b;
  FUN_00804934(&local_8);
  return;
}

